//
//  GrSynthTrackingCurve.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#include "GrSynthTrackingCurve.h"
#include "GrSynthTrackingCurveEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"



GrSynthConnectorSetupData GrSynthTrackingCurve::gConnectorSetupData[] = {
	{ "Scale", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -16.0f, 0.0f, -90.0f },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_CONTROL_VALUE, 31.0f, 0.0f, 90.0f },
	{ nullptr }
};

GrParamSetupData GrSynthTrackingCurve::gParamSetupData[] = {
	{ -1 }
};

GrSynthEditor *GrSynthTrackingCurve::gEditor = nullptr;



GrSynthTrackingCurve::GrSynthTrackingCurve(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthTrackingCurveEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Utility;
	setFlags(FLAG_OUTPUT_IS_CONTROL_VALUE | FLAG_FORCED_TRIGGER);
	
	mWidth = mHeight = 48.0f;
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MOD_COLOR_INDEX));

	mBezierValueCurve = new GrBezierValueCurve();
	mBezierValueCurve->setLimits(-10, 10, -1000, 1000);
	mBezierValueCurve->addPoint(0, 1, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
	mBezierValueCurve->addPoint(1, 0, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
}



GrSynthTrackingCurve::~GrSynthTrackingCurve() noexcept {
	
	delete mBezierValueCurve;
}



void GrSynthTrackingCurve::resetSpecialParams() noexcept {
	
	if (mBezierValueCurve) {

		mBezierValueCurve->clear();
		mBezierValueCurve->setMode(GrBezierValueCurve::Mode::Standard);
		
		mBezierValueCurve->addPoint(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
		mBezierValueCurve->addPoint(1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
		
		mBezierValueCurve->setLimits(0.0f, 1.0f, 0.0f, 10.0f);
	}

	mValueCurveViewportRange.set(-0.07, 1.15, -0.15, 1.07);
}



gr_err_t GrSynthTrackingCurve::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthTrackingCurve::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthTrackingCurve::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		connect(CIN_SCALE);
		
		setConnected();
		setUsedInNetwork();
	}
	
	return false;
}



void GrSynthTrackingCurve::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	r32_t scale = 1.0f;
	if (triggerInput(CIN_SCALE, renderNote, mReqLength)) {
        if (auto connector = connectorPtrAtIndex(CIN_SCALE)) {
            scale = connector->readControlValue(renderNote);
        }
	}

	
	r32_t notePitch = renderNote->getPitch();
	r32_t rootPitch = GrAudio::pitchFromFreq(20);      // TODO
	r32_t topPitch = GrAudio::pitchFromFreq((1024 - 1) * 20);      // TODO

    r32_t t = Gr::clampReal32((notePitch - rootPitch) / (topPitch - rootPitch));
	mControlValue = mBezierValueCurve->lookUp(t, 128) * scale;
}



i32_t GrSynthTrackingCurve::trim(i32_t length) noexcept {
	
	adjustRenderLength(1);
	
	if (mInputModules[CIN_SCALE])
		length = mInputModules[CIN_SCALE]->trim(length);

	return 1;
}



bool GrSynthTrackingCurve::render(const GrMusicRenderNote *renderNote) noexcept {
	
/*	if (_inScale)	TODO: raus?
		_inScale->render(renderNote);
*/
	return true;
}



void GrSynthTrackingCurve::saveSpecificData(GrFile *file) {
	
    file->writeLineRangeRectHex("ViewRange", mValueCurveViewportRange);
	mBezierValueCurve->saveData(file);
}



gr_err_t GrSynthTrackingCurve::fileReaderSetValue(GrFileReader *reader) noexcept {
   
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
                while (_mParamSetupData[i].mUid >= 0) {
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



gr_err_t GrSynthTrackingCurve::fileReaderNewObject(GrFileReader *reader) noexcept {
    
    if (auto part = reader->lastPartFromStack()) {
        if (part->value() == "BezierValueCurve") {
            mBezierValueCurve->removeAllPoints();
            reader->pushReceiver(mBezierValueCurve);
            return Gr::SUCCESS;
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;
}

