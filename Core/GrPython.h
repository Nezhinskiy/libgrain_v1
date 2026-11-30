//
//  GrPython.h
//  GrLib
//
//  Created by Roald Christesen on 03.10.17.
//
//

#ifndef __GrPython_h__
#define __GrPython_h__

#include "Gr.h"
#include "GrKeyData.h"
#include "GrRefArray.h"
#include "GrMusicNote.h"
#include "GrMusicSegment.h"

#include <Python/Python.h>



class GrPythonContext;
class GrSignal;



class GrPython {

public:
	enum {
		ERR_NO_DIR_PATH = Gr::ERR_SPECIFIC,
		ERR_NO_FILE_NAME,
		ERR_NO_CONTEXT,
		ERR_RUN_EXCEPTION,
		ERR_MISSING_ARGS,
		ERR_UNKNOWN_COMMAND
	};

protected:
	GrPythonContext *mPythonContext = nullptr;
	bool mMustInit = true;

	
public:
	GrPython() noexcept;
	~GrPython() noexcept;
	
	gr_err_t run(const char *dirPath, const char *fileName) noexcept;
	gr_err_t run(const char *filePath) noexcept;
	
	GrPythonContext *getContext() noexcept { return mPythonContext; }
	static GrPythonContext *_getContextFromScript() noexcept { return (GrPythonContext *)PyCapsule_Import("grain.context", 0); }
	static i32_t getArgCount(PyObject *args) noexcept { return (i32_t)PyTuple_Size(args); }

	static bool getArgInt32(PyObject *args, i32_t index, i32_t &outValue, i32_t min = INT_MIN, i32_t max = INT_MAX) noexcept;
	static bool getArgInt64(PyObject *args, i32_t index, i64_t &outValue, i64_t min = LONG_MIN, i64_t max = LONG_MAX) noexcept;
};



class GrPythonContext {

public:
	enum {
		MUSIC_NOTE_COUNT = 20,
		AUDIO_BUFFER_COUNT = 10,
	};
	
	enum {
		FUNCTION_MUSIC_SEGMENT_CLEAR_ALL = 0,
		FUNCTION_MUSIC_SEGMENT_DESELECT_ALL_NOTES
	};
	
protected:

	GrMessageList *mMessageList = nullptr;
	GrKeyDataList mPtrs;
	GrMusicNote mMusicNotes[MUSIC_NOTE_COUNT];
	GrRefArray *mSignalPtrArray = nullptr;
	bool mConnectNotesFlag = false;
	GrMusicNote *mLastNote = nullptr;

	
public:
	GrPythonContext() noexcept;
	~GrPythonContext() noexcept;

	void clearMessages() noexcept;
	void addInfoMessage(const char *message) noexcept;
	void addErrorMessage(const char *message) noexcept;
	void printMessages() noexcept;
	
	gr_err_t setPtr(const char *name, void *ptr) noexcept;
	void *getPtr(const char *name) const noexcept;
	bool hasPtr(const char *name) const noexcept;
	
	bool isMusicNoteIndex(i32_t index) const noexcept { return index >= 0 && index < MUSIC_NOTE_COUNT; }
	void resetMusicNote(i32_t index) noexcept;
	GrMusicNote *getMusicNote(i32_t index) noexcept;
	bool getMusicNoteIndexFromArg(PyObject *args, i32_t index, i32_t &outNoteIndex) const noexcept;

	i32_t addSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode = false) noexcept;
	GrSignal *getSignal(i32_t index) const noexcept;
		
	void setConnectNotesFlag(bool flag) noexcept {
		mConnectNotesFlag = flag;
	}
	bool shouldConnectNotes() noexcept { return mConnectNotesFlag; }
		
	void setLastMusicSegmentNote(GrMusicNote *note) noexcept {
		if (note) {
			if (mLastNote && mConnectNotesFlag) {
				if (mLastNote->getLayer() == note->getLayer()) {
					if (!mLastNote->mFollowing) {
						if (note->mFollowing != mLastNote) {
							mLastNote->mFollowing = note;
							note->mConnectionCount++;
						}
					}
				}
			}
			mLastNote = note;
		}
	}
};
		
		
		
class GrPythonArguments {

protected:
	PyObject *mArgs = nullptr;
	i32_t mCount = 0;
	i32_t mNextIndex = 0;

	
public:
	GrPythonArguments(PyObject *args) noexcept {
		mArgs = args;
		mCount = GrPython::getArgCount(mArgs);
		mNextIndex = 0;
	}


	i32_t getArgCount() { return mCount; }
	i32_t getRestCount() { return mCount - mNextIndex; }
	
	PyObject *nextArg() {
		PyObject *arg = PyTuple_GetItem(mArgs, mNextIndex);
		if (!arg)
			GR_THROW(Gr::ERR_SPECIFIC);
		mNextIndex++;
		return arg;
	}
	
	char *nextStr() {
		PyObject *arg = nextArg();
		return (char *)PyString_AsString(arg);
	}

	bool nextBool() { return (bool)nextInt64(); }
	i32_t nextInt32() { return (i32_t)nextInt64(); }

	i64_t nextInt64() {
		PyObject *arg = nextArg();
		return (i64_t)PyLong_AsLong(arg);
	}

	r32_t nextReal32() { return (r32_t)nextReal64(); }

	r64_t nextReal64() {
		PyObject *arg = nextArg();
		return (r64_t)PyFloat_AsDouble(arg);
	}
};



#endif
