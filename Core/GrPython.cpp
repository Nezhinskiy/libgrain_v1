//
//  GrPython.mm
//  GrLib
//
//  Created by Roald Christesen on 03.10.17.
//
//

#include "Gr.h"
#include "GrApp.h"
#include "GrMessage.h"
#include "GrPython.h"
#include "GrMusicSegment.h"
#include "GrAudio.h"
#include "GrSignal.h"

#include <stdio.h>
#include <iostream>
#include <streambuf>
#include <stdlib.h>
#include <string>
#include <sstream>
#include <fstream>



/********************************************************************************
 *
 *	Gr Python script functions
 *
 ********************************************************************************/



static PyObject *_py_gr_version(PyObject *self, PyObject *args) {
	
	return PyLong_FromLong(GrApp::getInstance()->getVersion());
}



static PyObject *_py_gr_checkContext(PyObject *self, PyObject *args) {
	
	return GrPython::_getContextFromScript() ? PyLong_FromLong(1) : PyLong_FromLong(0);
}



static PyObject *_py_gr_message(PyObject *self, PyObject *args) {
	
	if (GrPythonContext *context = GrPython::_getContextFromScript()) {
		GrPythonArguments arguments(args);
		if (arguments.getArgCount() > 0)
			context->addInfoMessage(arguments.nextStr());
	}
	
	return PyLong_FromLong(0);
}



static PyObject *_py_gr_error(PyObject *self, PyObject *args) {
	
	if (GrPythonContext *context = GrPython::_getContextFromScript()) {
		GrPythonArguments arguments(args);
		if (arguments.getArgCount() > 0)
			context->addErrorMessage(arguments.nextStr());
	}

	return PyLong_FromLong(0);
}



static PyObject *_py_gr_random(PyObject *self, PyObject *args) {
	
	r32_t result = 0.0f;
	r32_t min = 0.0f, max = FLT_MAX;

	GrPythonArguments arguments(args);
	switch (arguments.getArgCount()) {

		case 0:
			result = Gr::random();
			break;

		case 1:
			max = arguments.nextReal32();
			result = Gr::random(max);
			break;
			
		case 2:
			min = arguments.nextReal32();
			max = arguments.nextReal32();
			result = Gr::random(min, max);
			break;
	}

	return PyFloat_FromDouble(result);
}



static PyObject *_py_gr_randomInt(PyObject *self, PyObject *args) {

	i32_t min = 0.0f, max = INT_MAX;

	GrPythonArguments arguments(args);
	switch (arguments.getArgCount()) {

		case 1:
			max = arguments.nextReal32();
			break;

		case 2:
			min = arguments.nextReal32();
			max = arguments.nextReal32();
			break;
	}
	
	return PyLong_FromLong(Gr::randomInt32(min, max));
}



static PyObject *_py_gr_random_dist(PyObject *self, PyObject *args) {
	
	r32_t center = 0.0f, width = 1.0f;

	GrPythonArguments arguments(args);
	switch (arguments.getArgCount()) {
			
		case 1:
			width = arguments.nextReal32();
			break;
			
		case 2:
			center = arguments.nextReal32();
			width = arguments.nextReal32();
			break;
	}

	return PyFloat_FromDouble(center + Gr::random(-width, width));
}



static PyObject *_py_gr_shuffle(PyObject *self, PyObject *args) {
	
	PyObject *result = NULL;

	GrPythonArguments arguments(args);
	if (arguments.getArgCount() > 0) {
		PyObject *list = arguments.nextArg();
		if (PyList_CheckExact(list)) {
			i32_t n = (i32_t)PyList_Size(list);
			if (n > 0) {
				i32_t index = Gr::randomInt32(n - 1);
				result = PyList_GetItem(list, index);
				Py_INCREF(result);
			}
		}
	}
	
	return result;
}



static PyObject *_py_gr_chance(PyObject *self, PyObject *args) {
	
	r32_t threshold = 0.5f;

	GrPythonArguments arguments(args);
	if (arguments.getArgCount())
		threshold = arguments.nextReal32();
	
	return PyBool_FromLong(Gr::random() > threshold);
}



static PyObject *_py_music_segmentFunction(PyObject *self, PyObject *args, i32_t function) {

	i32_t result = 0;
	
	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);
		
		GrMusicSegment *musicSegment = (GrMusicSegment *)context->getPtr("MusicSegment");
		if (!musicSegment)
			GR_THROW(Gr::ERR_SPECIFIC);

		switch (function) {
			case GrPythonContext::FUNCTION_MUSIC_SEGMENT_CLEAR_ALL:
				musicSegment->clearAll();
				break;

			case GrPythonContext::FUNCTION_MUSIC_SEGMENT_DESELECT_ALL_NOTES:
				musicSegment->deselectAllNotes();
				break;
		}
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	
	return PyLong_FromLong(result);
}



static PyObject *_py_music_segmentClear(PyObject *self, PyObject *args) {
	
	return _py_music_segmentFunction(self, args, GrPythonContext::FUNCTION_MUSIC_SEGMENT_CLEAR_ALL);
}



static PyObject *_py_music_deselectAllNotes(PyObject *self, PyObject *args) {
	
	return _py_music_segmentFunction(self, args, GrPythonContext::FUNCTION_MUSIC_SEGMENT_DESELECT_ALL_NOTES);
}



static PyObject *_py_music_resetNote(PyObject *self, PyObject *args) {
	
	i32_t result = 0;
	
	try {
		GrPythonArguments arguments(args);

		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);

		i32_t noteIndex = arguments.nextInt32();
		if (!context->isMusicNoteIndex(noteIndex))
			GR_THROW(Gr::ERR_SPECIFIC);
		
		
		context->resetMusicNote(noteIndex);
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}


	return PyLong_FromLong(result);
}



static PyObject *_py_music_noteLength(PyObject *self, PyObject *args) {
	
	i64_t length = GR_NOTE_LENGTH_WHOLE;

	try {
		GrPythonArguments arguments(args);
		
		i32_t argc = arguments.getArgCount();
		switch (argc) {
			case 1:
				length *= arguments.nextReal64();
				break;
			
			case 2:
				{
					r64_t a = arguments.nextReal64();
					r64_t b = arguments.nextReal64();
					length = a * length / b;
				}
				break;
		}
	}
	catch (gr_err_t excValue) {
	}
	
	
	return PyLong_FromLong(length);
}



static PyObject *_py_music_setNote(PyObject *self, PyObject *args) {

	i32_t result = 0;
	
	try {
		GrPythonArguments arguments(args);
		
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);

		i32_t argc = arguments.getArgCount();
		if (argc < 2)		// Must have at least 2 arguments
			GR_THROW(Gr::ERR_SPECIFIC);


		i32_t noteIndex = arguments.nextInt32();
		if (!context->isMusicNoteIndex(noteIndex))
			GR_THROW(Gr::ERR_SPECIFIC);

		GrMusicNote *note = context->getMusicNote(noteIndex);
		if (!note)
			GR_THROW(Gr::ERR_SPECIFIC);

		while (arguments.getRestCount() > 0) {
			
			char *paramName = arguments.nextStr();
			if (!paramName)
				GR_THROW(Gr::ERR_SPECIFIC);
			
			if (!strcmp(paramName, "layer")) {
				note->setLayer(arguments.nextInt32());
			}
			else if (!strcmp(paramName, "pos")) {
				note->setPos(arguments.nextInt64());
			}
			else if (!strcmp(paramName, "pos+")) {
				note->stepPos(arguments.nextInt64());
			}
			else if (!strcmp(paramName, "len")) {
				note->setLength(arguments.nextInt64());
			}
			else if (!strcmp(paramName, "len+")) {
				note->setLength(note->getLength() + arguments.nextInt64());
			}
			else if (!strcmp(paramName, "pitch")) {
				note->setPitch(arguments.nextReal32());
			}
			else if (!strcmp(paramName, "pitch+")) {
				note->setPitch(note->getPitch() + arguments.nextReal32());
			}
			else if (!strcmp(paramName, "freq")) {
				note->setFreq(arguments.nextReal32());
			}
			else if (!strcmp(paramName, "freq+")) {
				note->setFreq(note->getFreq() + arguments.nextReal32());
			}
			else if (!strcmp(paramName, "vel")) {
				note->setVelocity(arguments.nextReal32());
			}
			else if (!strcmp(paramName, "vel+")) {
				note->setVelocity(note->getVelocity() + arguments.nextReal32());
			}
			else if (!strcmp(paramName, "vel*")) {
				note->setVelocity(note->getVelocity() * arguments.nextReal32());
			}
			else if (!strcmp(paramName, "rvel+")) {
				note->setReleaseVelocity(note->getVelocity() + arguments.nextReal32());
			}
			else if (!strcmp(paramName, "rvel*")) {
				note->setReleaseVelocity(note->getVelocity() * arguments.nextReal32());
			}
			else if (!strcmp(paramName, "spat")) {
				r32_t angle = arguments.nextReal64();
				r32_t distance = arguments.nextReal64();
				r32_t elevation = arguments.nextReal64();
				note->setLocation(angle, distance, elevation);
			}
			else if (!strcmp(paramName, "angle")) {
				note->setAngle(arguments.nextReal64());
			}
			else if (!strcmp(paramName, "angle+")) {
				note->rotateAngle(arguments.nextInt64());
			}
			else if (!strcmp(paramName, "dist")) {
				note->setDistance(arguments.nextReal64());
			}
			else if (!strcmp(paramName, "elev")) {
				note->setElevation(arguments.nextReal64());
			}
			else if (!strcmp(paramName, "a")) {
				note->setVariable(GrMusicNote::VARIABLE_A, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "b")) {
				note->setVariable(GrMusicNote::VARIABLE_B, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "c")) {
				note->setVariable(GrMusicNote::VARIABLE_C, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "d")) {
				note->setVariable(GrMusicNote::VARIABLE_D, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "randVel")) {
				note->setVariable(GrMusicNote::VARIABLE_RANDOM_VELOCITY, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "randPitch")) {
				note->setVariable(GrMusicNote::VARIABLE_RANDOM_PITCH, arguments.nextReal32());
			}
			else if (!strcmp(paramName, "randOcc")) {
				note->setVariable(GrMusicNote::VARIABLE_RANDOM_OCCURRENCE, arguments.nextReal32());
			}
			else
				GR_THROW(Gr::ERR_SPECIFIC);
			
			/*
			 TODO:!!!!!
			 r32_t mVibratoDelay = 0.0f;				// Vibrato delay time in seconds
			 r32_t mVibratoFadeIn = 0.2f;				// Vibrato fade in time in seconds
			 r32_t mVibratoLevel = 0.0f;				// Vibrato intensity [0 - 1]
			 r32_t mVibratoFreq = 5.0f;					// Vibrator frequency in Hz
			 */
		}
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}


	return PyLong_FromLong(result);
}



static PyObject *_py_music_addNote(PyObject *self, PyObject *args) {

	i32_t result = 0;

	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);

		GrMusicSegment *musicSegment = (GrMusicSegment *)context->getPtr("MusicSegment");
		if (!musicSegment)
			GR_THROW(Gr::ERR_SPECIFIC);

		GrPythonArguments arguments(args);
		i32_t argc = arguments.getArgCount();
			
		i32_t noteIndex = argc > 0 ? arguments.nextInt32() : 0;
		
		GrMusicNote *note = context->getMusicNote(noteIndex);
		if (!note)
			GR_THROW(Gr::ERR_SPECIFIC);

		context->setLastMusicSegmentNote(musicSegment->addNote(note));
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	return PyLong_FromLong(result);
}



static PyObject *_py_music_connectNotes(PyObject *self, PyObject *args) {
	
	i32_t result = 0;
	
	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);
		
		GrMusicSegment *musicSegment = (GrMusicSegment *)context->getPtr("MusicSegment");
		if (!musicSegment)
			GR_THROW(Gr::ERR_SPECIFIC);
		
		GrPythonArguments arguments(args);
		i32_t argc = arguments.getArgCount();
		
		if (argc > 0)
			context->setConnectNotesFlag(arguments.nextBool());
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	return PyLong_FromLong(result);
}



static PyObject *_py_signal_new(PyObject *self, PyObject *args) {
	
	i32_t result = -1;
	
	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context)
			GR_THROW(Gr::ERR_SPECIFIC);

		GrPythonArguments arguments(args);
		i32_t argc = arguments.getArgCount();

		if (argc < 4)
			GR_THROW(Gr::ERR_SPECIFIC);

		i32_t channelCount = arguments.nextInt32();
		i32_t sampleRate = arguments.nextInt32();
		GrDataType dataType = Gr::dataTypeByName(arguments.nextStr());
		i32_t sampleCount = arguments.nextInt32();
		bool weightsMode = argc > 4 ? arguments.nextBool() : false;
		
		result = context->addSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	return PyLong_FromLong(result);
}



static PyObject *_py_signal_command(PyObject *self, PyObject *args) {
	
	i32_t result = 0;	// Failure, will be set to 1 if command succeeds
	
	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context) {
			PyErr_SetString(PyExc_TypeError, "signalCommand error: No context");
			GR_THROW(GrPython::ERR_NO_CONTEXT);
		}
		
		GrPythonArguments arguments(args);
		i32_t argc = arguments.getArgCount();
		if (argc < 2) {
			PyErr_SetString(PyExc_TypeError, "signalCommand error: Must have at least 2 arguments");
			GR_THROW(GrPython::ERR_MISSING_ARGS);
		}

		i32_t signalIndex = arguments.nextInt32();
		GrSignal *signal = context->getSignal(signalIndex);
		if (signal) {

			char *commandStr = arguments.nextStr();
			if (!commandStr) {
				PyErr_SetString(PyExc_TypeError, "signalCommand error: Command error");
				GR_THROW(GrPython::ERR_MISSING_ARGS);
			}

			if (!strcmp("clear", commandStr)) {
				if (argc == 2) {
					signal->clear();
					result = 1;
				}
				else if (argc == 3) {
					i32_t length = arguments.nextInt32();
					signal->clear(length);
					result = 1;
				}
				else if (argc == 4) {
					i32_t offset = arguments.nextInt32();
					i32_t length = arguments.nextInt32();
					signal->clear(offset, length);
					result = 1;
				}
			}
			else if (!strcmp("clearChannel", commandStr)) {
				if (argc < 3) {
					PyErr_SetString(PyExc_TypeError, "signalCommand error: 3rd argument must be a channel number");
					GR_THROW(GrPython::ERR_MISSING_ARGS);
				}
				
				i16_t channel = arguments.nextInt32();
				if (signal->hasChannel(channel)) {
					if (argc == 3) {
						signal->clearChannel(channel);
						result = 1;
					}
					else if (argc == 5) {
						i32_t offset = arguments.nextInt32();
						i32_t length = arguments.nextInt32();
						signal->clearChannel(channel, offset, length);
						result = 1;
					}
					else if (argc == 6) {
						i32_t offset = arguments.nextInt32();
						i32_t length = arguments.nextInt32();
						r32_t value = arguments.nextReal32();
						signal->clearChannel(channel, offset, length, value);
						printf("........... offset: %d, length: %d, value: %f\n", offset, length, value);
						result = 1;
					}
				}
			}
			else if (!strcmp("setSample", commandStr)) {
				
				if (argc == 5) {
					i16_t channel = arguments.nextInt32();
					if (signal->hasChannel(channel)) {
						i32_t index = arguments.nextInt32();
						if (index >= 0 && index < signal->getSampleCount()) {
							r32_t value = arguments.nextReal32();
							signal->setSample(channel, index, value);
							result = 1;
						}
					}
				}
			}
			else if (!strcmp("envelope", commandStr)) {
				
				if (argc > 3) {
					i16_t channel = arguments.nextInt32();
					if (signal->hasChannel(channel)) {

						if (argc == 7) {
							i32_t offset = arguments.nextInt32();
							i32_t length = arguments.nextInt32();
							r32_t startAmplitude = arguments.nextReal32();
							r32_t endAmplitude = arguments.nextReal32();
							signal->envelope(channel, offset, length, startAmplitude, endAmplitude);
							result = 1;
						}
					}
				}
			}
			else if (!strcmp("writeFile", commandStr)) {
				
				if (argc == 3) {
					char *filaPath = arguments.nextStr();
					gr_err_t errCode = signal->writeFile(filaPath);
					result = errCode != Gr::SUCCESS;
				}
			}

			else {
				PyErr_SetString(PyExc_TypeError, "signalCommand error: Unknown command");
				GR_THROW(GrPython::ERR_UNKNOWN_COMMAND);
			}
		}
		
//		result = context->addSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);  Todo
	}
	catch (gr_err_t excValue) {
		if (excValue != Gr::SUCCESS) {
			return NULL;
		}
	}
	
	return PyLong_FromLong(result);
}



static PyObject *_py_signal_getSample(PyObject *self, PyObject *args) {
	
	r32_t result = 0.0f;
	
	try {
		GrPythonContext *context = GrPython::_getContextFromScript();
		if (!context) {
			PyErr_SetString(PyExc_TypeError, "signalGetSample error: No context");
			GR_THROW(GrPython::ERR_NO_CONTEXT);
		}
		
		GrPythonArguments arguments(args);
		i32_t argc = arguments.getArgCount();
		if (argc != 3) {
			PyErr_SetString(PyExc_TypeError, "signalGetSample error: Must have 3 arguments");
			GR_THROW(GrPython::ERR_NO_CONTEXT);
		}
		
		i32_t signalIndex = arguments.nextInt32();
		GrSignal *signal = context->getSignal(signalIndex);
		if (signal) {
			
			i16_t channel = arguments.nextInt32();
			if (signal->hasChannel(channel)) {
				i32_t index = arguments.nextInt32();
				if (index >= 0 && index < signal->getSampleCount()) {
					result = signal->getReal32(channel, index);
				}
			}
		}
		
		//		result = context->addSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode); Todo
	}
	catch (gr_err_t excValue) {
		if (excValue != Gr::SUCCESS) {
			return NULL;
		}
	}
	
	return PyFloat_FromDouble(result);
}



static PyMethodDef _Py_GrMethods[] = {
	{ "appVersion", _py_gr_version, METH_VARARGS, NULL },
	{ "checkContext", _py_gr_checkContext, METH_VARARGS, NULL },
	{ "message", _py_gr_message, METH_VARARGS, NULL },
	{ "error", _py_gr_error, METH_VARARGS, NULL },
	{ "random", _py_gr_random, METH_VARARGS, NULL },
	{ "randomInt", _py_gr_randomInt, METH_VARARGS, NULL },
	{ "randomDist", _py_gr_random_dist, METH_VARARGS, NULL },
	{ "shuffle", _py_gr_shuffle, METH_VARARGS, NULL },
	{ "chance", _py_gr_chance, METH_VARARGS, NULL },
	{ NULL, NULL, 0, NULL }
};


static PyMethodDef _Py_MusicMethods[] = {
	{ "segmentClear", _py_music_segmentClear, METH_NOARGS, NULL },
	{ "deselectAllNotes", _py_music_deselectAllNotes, METH_NOARGS, NULL },
	{ "resetNote", _py_music_resetNote, METH_VARARGS, NULL },
	{ "noteLength", _py_music_noteLength, METH_VARARGS, NULL },
	{ "setNote", _py_music_setNote, METH_VARARGS, NULL },
	{ "addNote", _py_music_addNote, METH_VARARGS, NULL },
	{ "connectNotes", _py_music_connectNotes, METH_VARARGS, NULL },
	{ NULL, NULL, 0, NULL }
};


static PyMethodDef _Py_SignalMethods[] = {
	{ "new", _py_signal_new, METH_VARARGS, NULL },
	{ "command", _py_signal_command, METH_VARARGS, NULL },
	{ "getSample", _py_signal_getSample, METH_VARARGS, NULL },
	{ NULL, NULL, 0, NULL }
};



/********************************************************************************
 *
 *	GrPython
 *
 ********************************************************************************/



GrPython::GrPython() noexcept {

	mPythonContext = new GrPythonContext();
	Py_Initialize();
}



GrPython::~GrPython() noexcept {

	Py_Finalize();

	delete mPythonContext;
}



gr_err_t GrPython::run(const char *dirPath, const char *fileName) noexcept {
	
	gr_err_t result = Gr::SUCCESS;

	try {

		if (!dirPath)
			GR_THROW(ERR_NO_DIR_PATH);

		if (!fileName)
			GR_THROW(ERR_NO_FILE_NAME);

		size_t filePathLength = strlen(dirPath) + strlen(fileName) + 10;	// 2 extra chars, slash and EOF, 10 chars are secure
		char filePath[filePathLength];
		sprintf(filePath, "%s/%s", dirPath, fileName);

		result = run(filePath);
	}
	catch (gr_err_t excValue) {
		
		result = excValue;
	}
	
	return result;
}



gr_err_t GrPython::run(const char *filePath) noexcept {
	
	gr_err_t result = Gr::SUCCESS;
	FILE *file = nullptr;

	try {
		
		if (!mPythonContext)
			GR_THROW(ERR_NO_CONTEXT);

		if (!filePath)
			GR_THROW(ERR_NO_DIR_PATH);
		
		mPythonContext->clearMessages();
			
			
		if (mMustInit) {

			printf("Python initialization");
		
			PyObject *c_api_object = PyCapsule_New((void *)mPythonContext, "grain.context", NULL);
            

            static struct PyModuleDef cModPyDem =
            {
                PyModuleDef_HEAD_INIT,
                "cModPyDem", /* name of module */
                "",          /* module documentation, may be NULL */
                -1,          /* size of per-interpreter state of the module, or -1 if the module keeps state in global variables. */
                module_methods
            };
            
            PyModule_Create(&cModPyDem);
            
			PyObject *grainModule = Py_InitModule("grain", _Py_GrMethods, "Module documentation here ...");
			PyModule_AddObject(grainModule, "context", c_api_object);
							
			grainModule = Py_InitModule("music", _Py_MusicMethods, "Module documentation here ...");
			PyModule_AddObject(grainModule, "context", c_api_object);
							
			grainModule = Py_InitModule("signal", _Py_SignalMethods, "Module documentation here ...");
			PyModule_AddObject(grainModule, "context", c_api_object);
							
			mMustInit = false;
		}
		
		printf("Python version: %s\n", Py_GetVersion());
		PyRun_SimpleString("name = 'Hello World'\nprint name\n");
		
		
		int argc = 1;
		char *argv[1];
		argv[0] = (char *)filePath;
		Py_SetProgramName(argv[0]);
		PySys_SetArgv(argc, argv);
		
		file = fopen(filePath, "r");
		if (!file)
			GR_THROW(Gr::ERR_FILE_CANT_OPEN);
			
			
		// Initialize
			
		PyRun_SimpleString(
			"import grain\n"
			"import music\n"
			"import signal\n"
			"import math\n"
			"import sys\n"
			"class StdoutCatcher:\n"
			"\tdef write(self, str):\n"
			"\t\tgrain.message(str)\n"
			"class StderrCatcher:\n"
			"\tdef write(self, str):\n"
			"\t\tgrain.error(str)\n"
			"sys.stdout = StdoutCatcher()\n"
			"sys.stderr = StderrCatcher()\n"
		);
			
		PyRun_SimpleFile(file, filePath);
			
		mPythonContext->printMessages();
	}
	catch (gr_err_t excValue) {
		
		result = excValue;
	}
	
	if (file)
		fclose(file);
		
	return result;
}



bool GrPython::getArgInt32(PyObject *args, i32_t index, i32_t &outValue, i32_t min, i32_t max) noexcept {

	i64_t value;
	if (getArgInt64(args, index, value, min, max)) {
		outValue = (i32_t)value;
		return true;
	}

	return false;
}



bool GrPython::getArgInt64(PyObject *args, i32_t index, i64_t &outValue, i64_t min, i64_t max) noexcept {
	
	bool result = false;
	
	i32_t argc = getArgCount(args);
	if (index >= 0 && index < argc) {
		PyObject *pyValue = PyTuple_GetItem(args, index);
		i64_t value = (i64_t)PyLong_AsLong(pyValue);
		if (value >= min && value <= max) {
			outValue = value;
			result = true;
		}
	}
	
	return result;
}





/********************************************************************************
 *
 *	GrPythonContext
 *
 ********************************************************************************/



GrPythonContext::GrPythonContext() noexcept {
	
	mMessageList = new GrMessageList();
	
	for (i32_t i = 0; i < MUSIC_NOTE_COUNT; i++)
		mMusicNotes[i].reset();

	mSignalPtrArray = new GrRefArray(10);
}



GrPythonContext::~GrPythonContext() noexcept {
	
	delete mMessageList;
	
	GrRefArrayIterator iterator(mSignalPtrArray);
	while (GrSignal *signal = (GrSignal *)iterator.next()) {
		GR_RELEASE(signal);
	}
}



void GrPythonContext::clearMessages() noexcept {

	mMessageList->clear();
}



void GrPythonContext::addInfoMessage(const char *message) noexcept {
	
	mMessageList->addMessage(GrMessage::Level::Info, 0, message);
}



void GrPythonContext::addErrorMessage(const char *message) noexcept {
	
	mMessageList->addMessage(GrMessage::Level::Error, 0, message);
}



void GrPythonContext::printMessages() noexcept {

	if (mMessageList->getMessageCount() > 0) {
		for (i32_t i = 0; i < mMessageList->getMessageCount(); i++) {
			if (GrMessage *message = mMessageList->getMessage(i)) {
				printf("%04d: %s\n", i, message->getText());
			}
		}
	}
}



gr_err_t GrPythonContext::setPtr(const char *name, void *ptr) noexcept {

	gr_err_t result = Gr::SUCCESS;

	try {
		if (!name)
			GR_THROW(Gr::ERR_SPECIFIC);

		mPtrs.setPtr(name, ptr);
			
		if (!mPtrs.addPtr(name, ptr))
			GR_THROW(Gr::ERR_SPECIFIC);
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	
	return result;
}



void *GrPythonContext::getPtr(const char *name) const noexcept {
	
	return mPtrs.getPtr(name);
}



bool GrPythonContext::hasPtr(const char *name) const noexcept {
	
	return getPtr(name) != nullptr;
}



void GrPythonContext::resetMusicNote(i32_t index) noexcept {
	
	if (isMusicNoteIndex(index))
		mMusicNotes[index].reset();
}



GrMusicNote *GrPythonContext::getMusicNote(i32_t index) noexcept {

	return isMusicNoteIndex(index) ? &mMusicNotes[index] : nullptr;
}



bool GrPythonContext::getMusicNoteIndexFromArg(PyObject *args, i32_t index, i32_t &outNoteIndex) const noexcept {
	
	return GrPython::getArgInt32(args, index, outNoteIndex, 0, MUSIC_NOTE_COUNT - 1);
}



i32_t GrPythonContext::addSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept {
	
	i32_t result = -1;
	GrSignal *signal = nullptr;
	
	try {
		signal = new GrSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);
		if (!signal)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
		
		if (mSignalPtrArray->addRef(signal) != Gr::SUCCESS)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
		result = mSignalPtrArray->getLength() - 1;
	}
	catch (gr_err_t excValue) {
		delete signal;
	}
	
	return result;
}



GrSignal *GrPythonContext::getSignal(i32_t index) const noexcept {

	return (GrSignal *)mSignalPtrArray->getRef(index);
}
