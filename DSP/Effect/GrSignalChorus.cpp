//
//  GrSignalChorus.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.09.15.
//

#include "GrSignalChorus.h"
#include "GrSignal.h"
#include "GrLUT1.h"



void GrSignalChorus::setPitchCenter(r32_t center) noexcept {
	
	mPitchCenter = Gr::clampReal32(center, -10, 10);
}



void GrSignalChorus::setPitchRange(r32_t range) noexcept {
	
	mPitchRange = Gr::clampReal32(range, 0, 10);
}



void GrSignalChorus::setModulationRate(r32_t value) noexcept {

	mModulationRate = Gr::clampReal32(value, 0.01f, 40);
}



void GrSignalChorus::applyToChannel(GrSignal *signal, i32_t channel, i32_t startIndex, i32_t endIndex) noexcept {

	if (!signal)
		return;

	if (!signal->dataTypeIsReal32() || !signal->hasChannelAndData(channel))
		return;

	i32_t n = signal->clampStartEndIndex(startIndex, endIndex);
	if (n < 1)
		return;

	if (mMix < FLT_MIN)
		return;


	i32_t sampleRate = signal->sampleRate();

	r32_t originalAmount = Gr::clampReal32(1.0f - mMix);

	r32_t highStep = (mPitchCenter + (100.0f + mPitchRange)) / 100 - 1;
	r32_t lowStep = 1.0 / ((mPitchCenter + (100.0f + mPitchRange)) / 100) - 1;
	
	i32_t phaseLength = (i32_t)((r32_t)sampleRate / mModulationRate / 2);
	i32_t blendLength = phaseLength / 3;
	i32_t bufferLength = highStep * phaseLength;
	i32_t singlePhaseLength = phaseLength - 2 * blendLength;
	
	i32_t machineState = MACHINE_STATE_LOW_IN;
	i32_t blendIndex = 0;
	i32_t phaseIndex = 0;
	r32_t lowPos = -bufferLength;
	r32_t highPos = -bufferLength;


	i32_t ringBufferSize = sampleRate + bufferLength + 100;
	i32_t ringWriteIndex = 0;
	i32_t ringReadIndex = 0;
	i32_t writeCount = 0;
	i32_t readCount = 0;
	bool read = false;

	r32_t ringBuffer[ringBufferSize];
	Gr::clear(ringBuffer, ringBufferSize);


	r32_t *d = signal->dataPtrReal32(channel, startIndex);
	i32_t step = signal->sampleStep();


	GrPos readPos;

	for (i32_t sampleIndex = startIndex; sampleIndex <= endIndex; sampleIndex++) {

		r32_t v = 0;
		
		if (machineState == MACHINE_STATE_LOW_IN) {

			r32_t f = (r32_t)blendIndex / blendLength;

			readPos.setPos(sampleIndex, lowPos);
			v += signal->sampleInterpolated(0, readPos) * f;

			readPos.setPos(sampleIndex, highPos);
			v += signal->sampleInterpolated(0, readPos) * (1.0f - f);

			lowPos += lowStep;
			highPos += highStep;

			blendIndex++;
			if (blendIndex >= blendLength) {
				machineState = MACHINE_STATE_LOW;
				phaseIndex = 0;
			}
		}
		else if (machineState == MACHINE_STATE_HIGH_IN) {

			r32_t f = (r32_t)blendIndex / blendLength;

			readPos.setPos(sampleIndex, highPos);
			v += signal->sampleInterpolated(channel, readPos) * f;

			readPos.setPos(sampleIndex, lowPos);
			v += signal->sampleInterpolated(channel, readPos) * (1.0f - f);
			
			lowPos += lowStep;
			highPos += highStep;

			blendIndex++;
			if (blendIndex >= blendLength) {
				machineState = MACHINE_STATE_HIGH;
				phaseIndex = 0;
			}
		}
		else if (machineState == MACHINE_STATE_LOW) {

			readPos.setPos(sampleIndex, lowPos);
			v += signal->sampleInterpolated(channel, readPos);
			
			lowPos += lowStep;

			phaseIndex++;
			if (phaseIndex >= singlePhaseLength) {
				machineState = MACHINE_STATE_HIGH_IN;
				highPos = -bufferLength;
				blendIndex = 0;
			}
		}
		else if (machineState == MACHINE_STATE_HIGH) {

			readPos.setPos(sampleIndex, highPos);
			v += signal->sampleInterpolated(channel, readPos);
			
			highPos += highStep;

			phaseIndex++;
			if (phaseIndex >= singlePhaseLength) {
				machineState = MACHINE_STATE_LOW_IN;
				lowPos = -bufferLength;
				blendIndex = 0;
			}
		}


		ringBuffer[ringWriteIndex] = v;
		writeCount++;

		ringWriteIndex++;
		if (ringWriteIndex >= ringBufferSize) {
			ringWriteIndex = 0;
			read = true;
		}
		
		if (read) {
			*d = mMix * ringBuffer[ringReadIndex] + originalAmount * *d;
			d += step;

			readCount++;
			ringReadIndex++;
			if (ringReadIndex >= ringBufferSize)
				ringReadIndex = 0;
		}
	}
	
	
	while (readCount < writeCount) {

		*d = mMix * ringBuffer[ringReadIndex] + originalAmount * *d;
		d += step;
		
		readCount++;
		ringReadIndex++;
		if (ringReadIndex >= ringBufferSize)
			ringReadIndex = 0;
	}
}


