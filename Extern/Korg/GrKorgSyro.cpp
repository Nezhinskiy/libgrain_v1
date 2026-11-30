//
//  GrKorgSyro.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.12.17.
//  Copyright (c) 2017 Roald Christesen. All rights reserved.
//

#include "GrKorgSyro.h"
#include "GrSignal.h"
#include "volcasample_pattern.h"



GrKorgSyro::GrKorgSyro() noexcept {
	
	ivSyroDataArray = new GrRefArray(10);
}



GrKorgSyro::~GrKorgSyro() noexcept {
	
}



gr_err_t GrKorgSyro::addSample(i32_t index, GrSignal *buffer, i32_t channel) noexcept {
	return addSample(index, buffer, channel, 0, INT32_MAX);
}



gr_err_t GrKorgSyro::addSample(i32_t index, GrSignal *buffer, i32_t channel, i32_t offset, i32_t length) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;

	i32_t syroDataIndex;
	SyroData *syroData = nullptr;
	i32_t dataSize = 0;
	u8_t *data = nullptr;
	

	try {
		if (index < 0 || index >= VOLCA_SAMPLE_MAX_SAMPLE_COUNT)
			GR_THROW(Gr::ERR_SPECIFIC);

		if (!buffer)
			GR_THROW(Gr::ERR_SPECIFIC);

		if (!buffer->hasChannel(channel))
			GR_THROW(Gr::ERR_SPECIFIC);

		i32_t sampleCount = buffer->getSampleCount();
		if (sampleCount < 1)
			GR_THROW(Gr::ERR_SPECIFIC);

		buffer->clampOffsetAndLength(offset, length);
		if (length < 1)
			GR_THROW(Gr::ERR_SPECIFIC);

		dataSize = length * 2;		// 2 bytes (16 bits) per sample
		data = (u8_t *)malloc(dataSize);
		if (!data)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);

		syroData = newSyroData(&syroDataIndex);
		if (!syroData)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);

	
		syroData->DataType = SyroDataType::DataType_Sample_Liner;
		syroData->pData = (uint8_t *)data;
		syroData->Number = index;
		syroData->Size = dataSize;
		syroData->Quality = 16;
		syroData->Fs = buffer->getSampleRate();
		syroData->SampleEndian = Endian::LittleEndian;
			
		// Copy/convert sample data to 16 bit

		buffer->readSamples(channel, offset, length, GrDataType::Int16, (i16_t *)data);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
		free(data);
	}
	
	return errCode;
}



gr_err_t GrKorgSyro::addPattern(i32_t index) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	i32_t syroDataIndex;
	SyroData *syroData = nullptr;
	VolcaSample_Pattern_Data *data = nullptr;
	
	try {
		if (index < 0 || index >= VOLCA_SAMPLE_MAX_PATTERN_COUNT)
			GR_THROW(Gr::ERR_SPECIFIC);
			
		syroData = newSyroData(&syroDataIndex);
		if (!syroData)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
		
		data = (VolcaSample_Pattern_Data *)malloc(sizeof(VolcaSample_Pattern_Data));
		if (!data)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
		VolcaSample_Pattern_Init(data);

		syroData->DataType = SyroDataType::DataType_Pattern;
		syroData->pData = (uint8_t *)data;
		syroData->Number = index;
		syroData->Size = sizeof(VolcaSample_Pattern_Data);
		syroData->Quality = 0;		// Not used
		syroData->Fs = 0;		// Not used
		syroData->SampleEndian = Endian::LittleEndian;
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
		free(data);
	}
	
	return errCode;
}



gr_err_t GrKorgSyro::setPattern(i32_t index) noexcept {

	_ivVolcaSamplePatternIndex = -1;

	GrRefArrayIterator iterator(ivSyroDataArray);
	while (SyroData *sd = (SyroData *)iterator.next()) {
		if (sd->DataType == SyroDataType::DataType_Pattern && sd->Number == index) {
			
			if (!_ivVolcaSamplePattern) {
				_ivVolcaSamplePattern = new GrKorgVolcaSamplePattern();
				if (!_ivVolcaSamplePattern)
					return Gr::ERR_MEM_CANT_ALLOCATE;
			}
			
			_ivVolcaSamplePattern->_ivPatternPtr = (VolcaSample_Pattern_Data *)sd->pData;
			for (i32_t i = 0; i < GrKorgVolcaSamplePattern::MAX_PART_COUNT; i++) {
				_ivVolcaSamplePattern->_ivPartPtr[i] = &_ivVolcaSamplePattern->_ivPatternPtr->Part[i];
			}
			
			_ivVolcaSamplePatternIndex = index;
			return Gr::SUCCESS;
		}
	}
	
	return Gr::ERR_BAD_ARGS;
}



GrKorgVolcaSamplePattern *GrKorgSyro::getVolcaSamplePattern(i32_t index) noexcept {

	setPattern(index);
	return _ivVolcaSamplePattern;
}



SyroData *GrKorgSyro::newSyroData(i32_t *outIndex) noexcept {

	SyroData *syroData = (SyroData *)malloc(sizeof(SyroData));
	if (!syroData)
		return nullptr;
		
	if (ivSyroDataArray->addRef(syroData) != Gr::SUCCESS) {
		free(syroData);
		return nullptr;
	}

	if (outIndex) {
		*outIndex = ivSyroDataArray->getLength() - 1;
	}
	
	return syroData;
}



GrSignal *GrKorgSyro::getSyroStreamBuffer() noexcept {

	SyroData *syroData = nullptr;
	SyroStatus syroStatus;
	SyroHandle syroHandle = nullptr;
	u32_t syroFrameCount;
	GrSignal *syroStreamBuffer = nullptr;

	try {

		i32_t syroNumOfData = ivSyroDataArray->getLength();
		if (syroNumOfData < 1)
			GR_THROW(Gr::ERR_SPECIFIC);
		
		syroData = (SyroData *)malloc(sizeof(SyroData) * syroNumOfData);
		if (!syroData)
			GR_THROW(Gr::ERR_SPECIFIC);
			
		i32_t index = 0;
		GrRefArrayIterator iterator(ivSyroDataArray);
		while (SyroData *sd = (SyroData *)iterator.next()) {
			syroData[index] = *sd;
			index++;
		}

		syroStatus = SyroVolcaSample_Start(&syroHandle, syroData, syroNumOfData, 0, &syroFrameCount);
		if (syroStatus != Status_Success)
			GR_THROW(Gr::ERR_SPECIFIC);
			
		syroStreamBuffer = new GrSignal(2, 44100, GrDataType::Real32, syroFrameCount);
			
		i32_t frameIndex = 0;
		while (frameIndex < syroFrameCount) {
			int16_t left, right;
			SyroVolcaSample_GetSample(syroHandle, &left, &right);
			syroStreamBuffer->setSample(0, frameIndex, left / 32768.0f);
			syroStreamBuffer->setSample(1, frameIndex, right / 32768.0f);
			frameIndex++;
		}
		
	}
	catch (gr_err_t excValue) {
		
		free(syroData);
	}

	if (syroHandle)
		SyroVolcaSample_End(syroHandle);

	return syroStreamBuffer;
}



/*
 *	GrKorgVolcaSamplePattern
 *
 ********************************************************************************/


VolcaSample_Part_Data *GrKorgVolcaSamplePattern::getPartPtr(i32_t partIndex) noexcept {

	return partIndex >= 0 && partIndex < GrKorgVolcaSamplePattern::MAX_PART_COUNT ? _ivPartPtr[partIndex] : nullptr;
}



void GrKorgVolcaSamplePattern::setActiveStep(i32_t activeStep) noexcept {
	
	if (_ivPatternPtr) {
		_ivPatternPtr->ActiveStep = activeStep;
	}
}



void GrKorgVolcaSamplePattern::setSampleNumber(i32_t partIndex, i32_t sampleNumber) noexcept {
	
	if (VolcaSample_Part_Data *part = getPartPtr(partIndex)) {
		part->SampleNum = GR_IN_RANGE(sampleNumber, 0, GrKorgSyro::VOLCA_SAMPLE_MAX_SAMPLE_COUNT);
	}
}



void GrKorgVolcaSamplePattern::setSteps(i32_t partIndex, u16_t steps) noexcept {
	
	if (VolcaSample_Part_Data *part = getPartPtr(partIndex)) {
		part->StepOn = steps;
	}
}



void GrKorgVolcaSamplePattern::setParam(i32_t partIndex, i32_t paramIndex, u8_t value) noexcept {

	if (VolcaSample_Part_Data *part = getPartPtr(partIndex)) {
		if (paramIndex >= 0 && paramIndex < VOLCASAMPLE_NUM_OF_PARAM)
			part->Param[paramIndex] = value;
	}
}



void GrKorgVolcaSamplePattern::setFunc(i32_t partIndex, i32_t func, bool value) noexcept {
	
	if (VolcaSample_Part_Data *part = getPartPtr(partIndex)) {
		if (func >= 0 && func <= VOLCASAMPLE_FUNC_BIT_MUTE) {
			if (value)
				part->FuncMemoryPart |= (0x1 << func);
			else
				part->FuncMemoryPart &= ~(0x1 << func);
		}
	}
}



void GrKorgVolcaSamplePattern::setMotion(i32_t partIndex, i32_t paramIndex, i32_t step, u8_t value) noexcept {

	if (VolcaSample_Part_Data *part = getPartPtr(partIndex)) {
		if (paramIndex >= 0 && paramIndex < VOLCASAMPLE_NUM_OF_MOTION && step >= 0 && step < 16) {
			part->Motion[paramIndex][step] = value;
		}
	}
}

