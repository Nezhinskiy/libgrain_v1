//
//  GrSynthFFTFilter.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.09.16.
//

#include "GrSynthFFTFilter.h"
#include "GrSynthFFTFilterEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"

#include <Accelerate/Accelerate.h>



GrSynthConnectorSetupData GrSynthFFTFilter::gConnectorSetupData[] = {
	{ "Audio Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -39.0f, 0.0f },
	{ "Pitch Shift", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22.0f, 0.0f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthFFTFilter::gParamSetupData[] = {
	{ PARAM_BASE_PITCH, "BasePitch", 48, 0, 140, 0, 2 },
	{ PARAM_TRACKING, "Tracking", 0, -200, 200, 0, 2 },
	{ PARAM_SHIFT_MOD, "ShiftMod", 0, -200, 200, 0, 2 },
	{ -1 }
};

GrSynthEditor *GrSynthFFTFilter::gEditor = nullptr;



GrSynthFFTFilter::GrSynthFFTFilter(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthFFTFilterEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	setCategory(ModuleCategory::Filter);
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_NORMALIZE_BEFORE_RENDER | FLAG_BIPOLAR);
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::FILTER_COLOR_INDEX));

	mPartials = new GrPartials(1024);
}



GrSynthFFTFilter::~GrSynthFFTFilter() noexcept {
	
	delete mPartials;
	delete mBezierValueCurve;
}



void GrSynthFFTFilter::resetSpecialParams() noexcept {
	
	if (!mBezierValueCurve)
		mBezierValueCurve = new GrBezierValueCurve();
	
	if (mBezierValueCurve) {

		mBezierValueCurve->deselectAllPoints();
		mBezierValueCurve->setMode(GrBezierValueCurve::Mode::Filter);

		mBezierValueCurve->addPoint(0, 1, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
		mBezierValueCurve->addPoint(1, 1, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
		
		mBezierValueCurve->setLimits(0, 1, 0, 10);
	}
	
	mValueCurveViewportRange.set(-0.07, 1.15, -0.15, 1.07);
}



void GrSynthFFTFilter::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthFFTFilter::checkConnections() noexcept {

	if (!isConnected()) {
		
		connect(CIN_AUDIO, true);
	
		if (hasOscillator())
			setUsedInNetwork();
		
		connect(CIN_SHIFT_MOD);

		setConnected();
	}
	
	return hasOscillator();
}



void GrSynthFFTFilter::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (triggerInput(CIN_AUDIO, renderNote, length)) {
		adjustReqLength(inputReqLength(CIN_AUDIO));
	}
	
	triggerInput(CIN_SHIFT_MOD, renderNote, length);
}



i32_t GrSynthFFTFilter::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AUDIO))
		length = trimInput(CIN_AUDIO, length);
//	length = mInputModules[CIN_AUDIO]->trim(length);	// TODO: raus?
	
	adjustRenderLength(length);
	
	return length;
}



bool GrSynthFFTFilter::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;

	
	if (shouldRender(renderNote)) {
		
		i32_t border = 4096;
		
		try {
			
            Gr::exc(!inputExists(CIN_AUDIO), Gr::SUCCESS);
				
			initInputReaders(renderNote);

			i32_t renderLength = mRenderLength;
            Gr::exc(renderLength == 0, Gr::SUCCESS);

			if (renderLength < 0)
				renderLength = inputSampleCount(CIN_AUDIO);

            Gr::exc(renderLength == 0, Gr::SUCCESS);


			i32_t bufferLength = renderLength + border * 2;
			
			checkRenderRequirements(renderNote, bufferLength, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);


			bool shiftMod = inputExists(CIN_SHIFT_MOD);
			
			r32_t basePitch = getBasePitch().real32();
			r32_t tracking = getTracking().real32() / 100.0f;
			r32_t shift = (basePitch - renderNote->getPitch()) * tracking;
			if (shiftMod) {
				shift -= inputControlValue(CIN_SHIFT_MOD) * getShiftMod().real32();
			}

			mBuffer->clear(bufferLength);

			setWritePosition(border);

			r32_t *d = mBuffer->dataPtrReal32();
			for (i32_t i = 0; i < border; i++) {
				*d++ = 0;
			}
			r32_t *s = inputBufferPtr(CIN_AUDIO);
			for (i32_t i = 0; i < renderLength; i++) {
				*d++ = *s++;
			}

            Gr::exc(!mBezierValueCurve, Gr::ERR_FATAL);

            mPartials->setByBezierValueCurve(mBezierValueCurve, mSampleRate, 1.0f, shift);
			
			
			r32_t scale = inputBufferScale(CIN_AUDIO);
			if (scale > 1.0f)
				mBuffer->scale(0, bufferLength, 1.0f / scale);
			mBuffer->applyFilterFFT(mPartials, bufferLength);
			if (scale > 1.0f)
				mBuffer->scale(0, bufferLength, scale);

            Gr::exc(renderLength + border > mBuffer->length(), Gr::ERR_FATAL);
            Gr::exc(!mBuffer->canAccessReal32Mono(), Gr::ERR_FATAL);


			s = mBuffer->dataPtrReal32(0, border);
			d = mBuffer->dataPtrReal32();
			for (i32_t i = 0; i < renderLength; i++) {
	//			mBuffer->setSample(0, i, mBuffer->getSample(0, i + border));	// TODO:
				*d++ = *s++;
			}
			mSampleCount = renderLength;

			fadeIn(0.0005f);
			fadeOut(0.0005f);

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthFFTFilter::saveSpecificData(GrFile *file) {
	
    file->writeLineRangeRectHex("ViewRange", mValueCurveViewportRange);
    mBezierValueCurve->saveData(file);
}



/*
gr_err_t GrSynthFFTFilter::fileReaderSetValue(GrFileReader *reader) noexcept {
   
    if (auto part = reader->lastPartFromStack()) {
        
        if (part->type() == GrFileReaderPart::VALUE) {
            
            // The first 3 values must be standard values for uid, position x and position y in viewport
            
            if (part->paramCount() < 1) {
                switch (part->valueCountOfObject()) {
                    case 1:
                        this->mUid = part->value().int32();
                        break;
                    case 2: {
                        switch (part->valueCountOfArray()) {
                            case 1:
                                this->mPos.mX = part->value().real64();
                                break;
                            case 2:
                                this->mPos.mY = part->value().real64();
                                break;
                        }
                        break;
                    }
                }
            }
            else {
                i32_t i = 0;
                while (_mParamSetupData[i].mId >= 0) {
                    if (!strcmp(_mParamSetupData[i].mName, part->param().utf8())) {
                        mParam[i] = part->value().fix();
                        return Gr::SUCCESS;
                    }
                    i++;
                }
            }
        }
    }

    return Gr::SUCCESS;
}
*/


gr_err_t GrSynthFFTFilter::fileReaderNewObject(GrFileReader *reader) noexcept {
    
    if (auto part = reader->lastPartFromStack()) {
        if (part->value() == "BezierValueCurve") {
            mBezierValueCurve->removeAllPoints();
            reader->pushReceiver(mBezierValueCurve);
            return Gr::SUCCESS;
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;
}
