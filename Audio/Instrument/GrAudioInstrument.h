//
//  GrAudioInstrument.h
//  GrLib
//
//  Created by Roald Christesen on 26.03.14.
//

#ifndef __GrAudioInstrument_h__
#define __GrAudioInstrument_h__

#include "GrRefOb.h"
#include "GrScrollView.h"



class GrAudioTuning;
class GrAudioSpatSys;
class GrMusicNote;
class GrMusicRenderNote;
class GrSignal;
class GrPartials;



class GrAudioInstrument : public GrRefOb {

public:

	enum InstrumentType {
		Modular = 0
	};

	
	enum PolyMode {
		Full = 0,		// All notes have full length and release
		Piano,			// A new note of same pitch as a previous note will cut of the previous note
		MonoLast,		// A new note will cut of the previous note
		
		Count
	};
	
	
	enum {
		ERR_NO_NOTE = Gr::ERR_SPECIFIC,
		ERR_NO_RENDER_BUFFER,
		ERR_UNABLE_TO_GROW_RENDER_BUFFER,
		ERR_PITCH_BUFFER_IS_TO_SHORT
	};

	
protected:
	i32_t mUid = 0;
	i32_t mEditVersion = 0;

	GrMusicRenderNote *mRenderNote = nullptr;
	GrAudioSpatSys *mSpatSys = nullptr;
	GrSignal *mRenderBuffer = nullptr;
	i32_t mSampleRate = 44100;
	i64_t mNotePos = 0;
	i64_t mNoteDuration = 0;
	
	bool mCanUseVibrato = false;

	GrAudioTuning *mTuning = nullptr;
	bool mMustUpdateBeforeRender = true;
	
	GrScrollView *mEditorScrollView = nullptr;
    GrView *mEditorExtraView = nullptr;


private:
	PolyMode mPolyMode = PolyMode::Full;
	
	
	
public:
	GrAudioInstrument(i32_t sampleRate) noexcept;
	virtual ~GrAudioInstrument() noexcept;


	virtual const char *className() const noexcept { return "GrAudioInstrument"; }

	
	// Get

	i32_t getUid() const noexcept { return mUid; }
	i32_t getEditVersion() const noexcept { return mEditVersion; }
	
	GrAudioSpatSys *getSpatSys() noexcept { return mSpatSys; }

	i32_t getSampleRate() const noexcept { return mSampleRate; }

	PolyMode getPolyMode() const noexcept { return mPolyMode; }
	bool isPolyModeFull() const noexcept { return mPolyMode == PolyMode::Full; }
	bool isPolyModePiano() const noexcept { return mPolyMode == PolyMode::Piano; }
	bool isPolyModeMonoLast() const noexcept { return mPolyMode == PolyMode::MonoLast; }
	const char *getPolyModeName() const noexcept;

	GrAudioTuning *getTuning() const noexcept { return mTuning; }
	void tunePitch(r32_t &pitch) const noexcept;
	void tuneJustIntonationOctave() noexcept;
	
	GrScrollView *getEditorScrollView() const noexcept { return mEditorScrollView; }
	bool hasEditorScrollView() const noexcept { return mEditorScrollView != nullptr; }
    GrView *getEditorExtraView() const noexcept { return mEditorExtraView; }

	virtual i32_t getReleaseSampleCount() const noexcept { return 0; }
	virtual bool canUseVibrato() const noexcept { return mCanUseVibrato; }
	
	virtual r32_t getMaxReleaseTime() const noexcept { return 10.0f; }

	virtual size_t memorySize() const noexcept { return 0; }
	

	// Set

	void setUID(i32_t uid) noexcept { mUid = uid; }

	void setSpatSys(GrAudioSpatSys *spatSys) noexcept { mSpatSys = spatSys; }

	void setPolyMode(PolyMode mode) noexcept { mPolyMode = mode; }
	void setPolyModeFull() noexcept { mPolyMode = PolyMode::Full; }
	void setPolyModePiano() noexcept { mPolyMode = PolyMode::Piano; }
	void setPolyModeMonoLast() noexcept { mPolyMode = PolyMode::MonoLast; }

	void setEditorScrollView(GrScrollView *scrollView) noexcept { mEditorScrollView = scrollView; }
    void setEditorExtraView(GrView *view) noexcept { mEditorExtraView = view; }
	
	virtual void setAttackTime(r32_t time) noexcept {}
	virtual void setDecayTime(r32_t time) noexcept {}
	virtual void setReleaseTime(r32_t time) noexcept {}


	virtual gr_err_t updateBeforeRender(const GrMusicRenderNote *renderNote) noexcept { return Gr::SUCCESS; }
	virtual bool canRender() noexcept { return false; }
	virtual gr_err_t render(const GrMusicRenderNote *renderNote, i32_t &sampleCount) noexcept;
	
	virtual void startRenderStatistics() noexcept {}

	
	virtual gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite = false) noexcept { return Gr::SUCCESS; }
};



#endif  /* __GrAudioInstrument_h__ */
