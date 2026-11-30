//
//  GrSynthWire.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.08.16.
//

#include "GrSynthWire.h"
#include "GrSynthWireEditor.h"
#include "GrAudio.h"
#include "GrSignal.h"
#include "GrSynthModule.h"
#include "GrLine.h"
#include "GrRect.h"
#include "GrBezier.h"



GrSynthEditor *GrSynthWire::gEditor = nullptr;



GrSynthWire::GrSynthWire() noexcept : GrRefOb() {
	
	_init();
}



GrSynthWire::GrSynthWire(GrSynthModule *source, GrSynthModule *destination, i32_t sourceConnectorIndex, i32_t destinationConnectorIndex) noexcept {
	
	_init();

	mSource = source;
	mDestination = destination;
	mSourceConnectorIndex = sourceConnectorIndex;
	mDestinationConnectorIndex = destinationConnectorIndex;
}



GrSynthWire::GrSynthWire(const GrSynthWire *wireDescription) noexcept {

	_init();

	if (wireDescription)
		*this = *wireDescription;
}



GrSynthWire::~GrSynthWire() noexcept {
	
}



void GrSynthWire::_init() noexcept {
    
}


/* TODO: 
void GrSynthWire::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrRefOb::writeLog(name ? name : "GrSynthWire", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.startLabel("mSource");
	if (mSource) {
		log.putStr(mSource->className());
		log.putComma();
		log.putStr(mSource->getName());
	}
	else
		log.putStr("NULL");
	log.newLine();


	log.startLabel("mDestination");
	if (mDestination) {
		log.putStr(mDestination->className());
		log.putComma();
		log.putStr(mDestination->getName());
	}
	else
		log.putStr("NULL");
	log.newLine();
	
	log.int32("mSourceConnectorIndex", mSourceConnectorIndex);
	log.int32("mDestinationConnectorIndex", mDestinationConnectorIndex);
}
*/


bool GrSynthWire::getLine(GrLined &outLine) const noexcept {

	if (isPlugable()) {

		GrVec2d outputPos = mSource->connectorPos(mSourceConnectorIndex);
		GrVec2d inputPos = mDestination->connectorPos(mDestinationConnectorIndex);
		outLine.set(outputPos, inputPos);
		return true;
	}

	return false;
}



bool GrSynthWire::getBezier(GrBezier &outBezier) const noexcept {
	
	GrSynthModule *source = getSource();
	GrSynthModule *destination = getDestination();
		
	if (source && destination) {
			
		outBezier.mPoints[0] = source->connectorPos(getSourceConnectorIndex());
		GrVec2d outputDirection = source->connectorDirection(getSourceConnectorIndex());
		GrVec2d inputDirection = destination->connectorDirection(getDestinationConnectorIndex());
		outBezier.mPoints[3] = destination->connectorPos(getDestinationConnectorIndex());
			
		r32_t d = outBezier.mPoints[0].distance(outBezier.mPoints[3]);
			
			
		r32_t a = outputDirection.mX * GR_MAX(d / 4, 30);
		outBezier.mPoints[1].mX = outBezier.mPoints[0].mX + a;
			
		a = outputDirection.mY * GR_MAX(d / 4, 30);
		outBezier.mPoints[1].mY = outBezier.mPoints[0].mY + a;
			
		a = inputDirection.mX * GR_MAX(d / 4, 30);
		outBezier.mPoints[2].mX = outBezier.mPoints[3].mX + a;
			
		a = inputDirection.mY * GR_MAX(d / 4, 30);
		outBezier.mPoints[2].mY = outBezier.mPoints[3].mY + a;
			
		return true;
	}
	
	return false;
}



GrRGB GrSynthWire::getColor() const noexcept {
	
	return mSource ? mSource->color() : GrRGB(0.5f);
}



bool GrSynthWire::hasBothModules() const noexcept {

	return mSource != nullptr & mDestination != nullptr;
}



bool GrSynthWire::isOscillatorSource() const noexcept {
	
	return mSource ? mSource->isOscillator() : false;
}



void GrSynthWire::instrumentChanged() noexcept {

	if (mSource)
		mSource->instrumentChanged();
}



bool GrSynthWire::isPlugable() const noexcept {

	bool result = false;
	
	if (mSource && mDestination && mSource != mDestination) {

		GrSynthConnector *sourceConnector = mSource->connectorPtrAtIndex(mSourceConnectorIndex);
		if (sourceConnector) {

			GrSynthConnector *destinationConnector = mDestination->connectorPtrAtIndex(mDestinationConnectorIndex);
			if (destinationConnector) {
			
				result = destinationConnector->canConnectWithSource(sourceConnector);
			
			}
		}
	}
	
	return result;
}



bool GrSynthWire::same(const GrSynthWire *wireDescription) const noexcept {
	
	if (!wireDescription)
		return false;

	return wireDescription->mSource == mSource &&
		   wireDescription->mDestination == mDestination &&
		   wireDescription->mSourceConnectorIndex == mSourceConnectorIndex &&
		   wireDescription->mDestinationConnectorIndex == mDestinationConnectorIndex;
}



bool GrSynthWire::same(GrSynthModule *source, GrSynthModule *destination, i32_t sourceConnectorIndex, i32_t destinationConnectorIndex) const noexcept {
	
	return source == mSource &&
		destination == mDestination &&
		sourceConnectorIndex == mSourceConnectorIndex &&
		destinationConnectorIndex == mDestinationConnectorIndex;
}



bool GrSynthWire::sameDestination(GrSynthModule *destination, i32_t destinationConnectorIndex) const noexcept {
	
	return destination == mDestination && destinationConnectorIndex == mDestinationConnectorIndex;
}



bool GrSynthWire::sourceHasOutput(i32_t outputID) const noexcept {
	return mSource ? mSource->hasConnector(outputID) : false;
}



bool GrSynthWire::destinationHasInput(i32_t inputID) const noexcept {
	return mDestination ? mDestination->hasConnector(inputID) : false;
}




bool GrSynthWire::isPlugable(const GrSynthWire *wireDescription) noexcept {
	return wireDescription ? wireDescription->isPlugable() : false;
}



GrSynthWire *GrSynthWire::plug(const GrSynthWire *wireDescription) noexcept {
	
	GrSynthWire *wire = nullptr;
	
	if (isPlugable(wireDescription)) {
		wire = new GrSynthWire(wireDescription);
	}
	
	return wire;
}



void GrSynthWire::moduleConnect() noexcept {

	if (mSource && mDestination && mSource != mDestination) {
		mDestination->connect(mDestinationConnectorIndex, mSource, this);
	}
}



bool GrSynthWire::hit(const GrVec2d &pos, r32_t tolerance, r32_t *outDistance) const noexcept {

	GrBezier bezier;
	if (getBezier(bezier)) {
		r32_t distance = bezier.hit(pos);
		if (distance < tolerance) {
			if (outDistance)
				*outDistance = distance;
			return true;
		}
	}
	
	return false;
}



bool GrSynthWire::hit(const GrRectd &rect) const noexcept {
	
	// TODO:!!!!!
	
	GrLined line;
	if (getLine(line)) {
		return line.hit(rect);
	}
	
	return false;
}



bool GrSynthWire::hitCenter(const GrVec2d &pos, r32_t radius) const noexcept {
	
	GrBezier bezier;
	if (getBezier(bezier)) {
		GrVec2d center = bezier.sample(0.5f);
		if (center.distance(pos) <= radius) {
			return true;
		}
	}
	
	return false;
}



GrView *GrSynthWire::getEditorView() noexcept {

    if (!gEditor) {
        gEditor = new GrSynthWireEditor();
    }

	if (gEditor)
		gEditor->setWire(this);
	
	return gEditor;
}



void GrSynthWire::saveData(GrFile *file) {
    
    GrFile::checkBeforeWriting(file);
    
    file->beginOpenLineMode();
    file->writeClass("Wire");
    file->writeTextInt32(mSource ? mSource->uid() : -1);
    file->writeTextInt32(mSourceConnectorIndex);
    file->writeTextInt32(mDestination ? mDestination->uid() : -1);
    file->writeTextInt32(mDestinationConnectorIndex);
    file->writeTextFlags(mFlags);
    file->writeClassEnd();
}



gr_err_t GrSynthWire::fileReaderSetValue(GrFileReader *reader) noexcept {
   
    auto part = reader->lastPartFromStack();

    // printf("Wire... %s setValue: param: %s, value: %s ... type: %s, %d, part->paramCount(): %d, part->valueCount(): %d\n", className(), part->param().utf8(), part->value().utf8(), part->typeName(), part->type(), part->paramCount(), part->valueCountOfObject());


    // Wire has 5 standard parameters

    if (part->type() == GrFileReaderPart::VALUE) {
        
        // The first 5 values must be standard values

        if (part->paramCount() < 1) {
            i32_t valueCount = part->valueCountOfObject();
            switch (valueCount) {
                case 1:
                case 2:
                case 3:
                case 4:
                    mTempData[valueCount - 1] = part->value().int32();
                    break;
                case 5:
                    mFlags = part->value().int32();
                    break;
            }
            
            if (valueCount == 5) {

                if (GrModularSynth *modularSynth = (GrModularSynth *)reader->rootReceiver()) {
                    

                    // Set wire properties

                    mSource = modularSynth->findModuleByUid(mTempData[0]);
                    mSourceConnectorIndex = mTempData[1];
                    mDestination = modularSynth->findModuleByUid(mTempData[2]);
                    mDestinationConnectorIndex = mTempData[3];

                    if (!mSource || !mDestination) {
                        // TODO: Generate a descriptive error message here ...
                        printf("Error Wire mTempData 1: %d, %d, %d, %d\n", mTempData[0], mTempData[1], mTempData[2], mTempData[3]);
                        return Gr::ERR_FILE_BAD_CONTENT;
                    }

                    auto sourceConnector = mSource->connectorPtrAtIndex(mSourceConnectorIndex);
                    auto destinationConnector = mDestination->connectorPtrAtIndex(mDestinationConnectorIndex);
                    
                    if (sourceConnector && destinationConnector) {
                        if (!destinationConnector->canConnectWithSource(sourceConnector)) {
                            // TODO: Generate a descriptive error message here ...
                            printf("Error Wire mTempData 2: %d, %d, %d, %d\n", mTempData[0], mTempData[1], mTempData[2], mTempData[3]);
                            return Gr::ERR_FILE_BAD_CONTENT;
                        }
                    }
                    else {
                        printf("Error Wire mTempData 3: %d, %d, %d, %d\n", mTempData[0], mTempData[1], mTempData[2], mTempData[3]);
                        return Gr::ERR_FILE_BAD_CONTENT;
                    }
                }

                return Gr::ERR_FATAL;   // TODO: Generate a descriptive error message here ...
            }
        }
    }
        
    return Gr::SUCCESS;
}
