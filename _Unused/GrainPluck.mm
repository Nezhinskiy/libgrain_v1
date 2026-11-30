//
//  GrainPluck.mm
//	GrainLib
//
//  Created by Roald Christesen on 13.03.16.
//
//

#include "GrainPluck.h"
#include "GrainLog.h"
#include "GrainAudioBuffer.h"
#include "GrainFilterButterworth.h"
#include "GrainFilterAllPass.h"


GrainPluckDelayLine::GrainPluckDelayLine(int32_t sampleRate, int32_t maxLength) {
	
	ivSampleRate = sampleRate;
	ivMaxLength = MAX(maxLength, 100);

	ivData= (real32_t *)malloc(sizeof(real32_t) * ivMaxLength);

	setLength(GrainPluckDelayLine::lengthForFreq(ivSampleRate, 440.0f));
}



void GrainPluckDelayLine::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainLog log(stream, indent);
	
	log.startLabelRight(name, "GrainPluckDelayLine");
	
	log.int32("ivSampleRate", ivSampleRate);
	log.int32("ivMaxLength", ivMaxLength);
	log.int32("ivLength", ivLength);
	log.int32("ivIndex", ivIndex);
	log.int32("ivLastIndex", ivLastIndex);
	log.int32("ivSampleRate", ivSampleRate);
	log.booleanYesNo("has ivData", ivData);
}



void GrainPluckDelayLine::setLength(int32_t length) {

	ivLength = Grain::clampedInt32(length, 2, ivMaxLength);
	ivIndex = 0;
	ivLastIndex = ivLength - 1;
}



void GrainPluckDelayLine::set(real32_t *values, real32_t scale) {

	for (int32_t i = 0; i < ivLength; i++)
		ivData[i] = values[i] * scale;

	ivIndex = 0;
}



real32_t GrainPluckDelayLine::access(int32_t relativeIndex) {

	int32_t index = ivIndex + relativeIndex;
	while (index < 0)
		index += ivLength;
	while (index > ivLastIndex)
		index -= ivLength;
	
	return ivData[index];
}


/* rg_dl_update(dl, insamp);
 * Decrements current upper delay-line pointer position (i.e.
 * the wave travels one sample to the right), moving it to the
 * "effective" x = 0 position for the next iteration. The
 * "bridge-reflected" sample from lower delay-line is then placed
 * into this position.
 */

void GrainPluckDelayLine::updateRight(real32_t v) {

	ivIndex--;
	if (ivIndex < 0)
		ivIndex = ivLastIndex;
	ivData[ivIndex] = v;
}



/* lg_dl_update(dl, insamp);
 * Places "nut-reflected" sample from upper delay-line into
 * current lower delay-line pointer location (which represents
 * x = 0 position). The pointer is then incremented (i.e. the
 * wave travels one sample to the left), turning the previous
 * position into an "effective" x = L position for the next
 * iteration.
 */

void GrainPluckDelayLine::updateLeft(real32_t v) {
	
	ivData[ivIndex] = v;
	ivIndex++;
	if (ivIndex > ivLastIndex)
		ivIndex = 0;
}



GrainPluck::GrainPluck(int32_t sampleRate, real32_t lowestFreq) {
	
	ivSampleRate = sampleRate;
	ivAmplitude = 0.9f;
	ivFreq = 220.0f;
	ivLowestFreq = MAX(lowestFreq, 0.01f);
	ivPickPos = 0.2f;
	ivPickupPos = 0.8f;
	ivDuration = 4.0f;
	
	ivSampleCount = ivDuration * ivSampleRate;
	ivMaxDelayLineLength = GrainPluckDelayLine::lengthForFreq(sampleRate, ivLowestFreq);
	
	ivRenderBuffer = new GrainAudioBuffer(1, ivSampleRate, GrainDataType::Real32, ivSampleCount);
	
	ivBridgeFilter = new GrainFilterButterworth(sampleRate, GrainFilterButterworth::FilterType::LowPass, 1000.0f);

	ivNutFilter = new GrainFilterButterworth(sampleRate, GrainFilterButterworth::FilterType::LowPass, 200.0f);
	
	ivBridgeAllPassFilter = new GrainFilterAllPass(sampleRate);
	ivBridgeAllPassFilter->setFreq(400.0);

	ivRightDelayLine = new GrainPluckDelayLine(ivSampleRate, ivMaxDelayLineLength);
	ivLeftDelayLine = new GrainPluckDelayLine(ivSampleRate, ivMaxDelayLineLength);
}



void GrainPluck::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainLog log(stream, indent);
	
	log.startLabelRight(name, "GrainPluck");
	
	log.int32("ivSampleRate", ivSampleRate);
	log.real32("ivAmplitude", ivAmplitude);
	log.real32("ivFreq", ivFreq);
	log.real32("ivPickPos", ivPickPos);
	log.real32("ivPickupPos", ivPickupPos);
	log.int32("ivSampleCount", ivSampleCount);
	log.int32("ivPickSampleIndex", ivPickSampleIndex);

	if (ivRightDelayLine)
		ivRightDelayLine->writeLog();
	if (ivLeftDelayLine)
		ivLeftDelayLine->writeLog();
}



void GrainPluck::setFilterFreq(real32_t bridgeLP, real32_t bridgeAP, real32_t nutHP) {
	ivBridgeFilter->setFreq(bridgeLP);
	ivBridgeAllPassFilter->setFreq(bridgeAP);
	ivNutFilter->setFreq(nutHP);
}



void GrainPluck::setDelayLineLength(int32_t delayLineLength) {

	ivDelayLineLength = Grain::clampedInt32(delayLineLength, 2, ivMaxDelayLineLength);
	ivRightDelayLine->setLength(delayLineLength);
	ivLeftDelayLine->setLength(delayLineLength);
}



void GrainPluck::initString() {

	setDelayLineLength(GrainPluckDelayLine::lengthForFreq(ivSampleRate, ivFreq));
	
	// Round pick position to nearest spatial sample.
	// A pick position at x = 0 is not allowed.
	
	ivPickSampleIndex = MAX(ivDelayLineLength * ivPickPos, 1);
	real32_t upSlope = ivAmplitude / ivPickSampleIndex;
	
	
	real32_t downSlope = ivAmplitude / (ivDelayLineLength - ivPickSampleIndex - 1);
	real32_t initialShape[ivDelayLineLength];
	

	for (int32_t i = 0; i < ivPickSampleIndex; i++)
		initialShape[i] = upSlope * i + Grain::randomAudio();
	for (int32_t i = ivPickSampleIndex; i < ivDelayLineLength; i++)
		initialShape[i] = downSlope * (ivDelayLineLength - 1 - i);
	
	ivLeftDelayLine->set(initialShape, 0.5);
	ivRightDelayLine->set(initialShape, 0.5);
	
	ivPickupSampleIndex = ivPickupPos * ivDelayLineLength;
}



real32_t GrainPluck::nextSample() {
	
	// Value at pickup location

	real32_t uv = ivRightDelayLine->access(ivPickupSampleIndex);
	real32_t lv = ivLeftDelayLine->access(ivPickupSampleIndex);

	real32_t ym0 = ivLeftDelayLine->access(1);									// Sample traveling into bridge
	real32_t ypM = ivRightDelayLine->access(ivRightDelayLine->ivLastIndex - 1);	// Sample to nut
	real32_t ymM = -nutReflection(ypM);											// Inverting reflection at rigid nut
	real32_t yp0 = -bridgeReflection(ym0);										// Reflection at yielding bridge

	
	// String state update
	
	ivRightDelayLine->updateRight(yp0 * 0.999);		// Decrement and then update
	ivLeftDelayLine->updateLeft(ymM * 0.997);		// Update and then increment

	return uv + lv;
}



void GrainPluck::resetBridge() {

	ivBridgeFilter->reset();
	ivBridgeAllPassFilter->reset();
}



void GrainPluck::resetNut() {
	
	ivNutFilter->reset();
}



real32_t GrainPluck::bridgeReflection(real32_t v) {
	return ivBridgeFilter->processSample(v);
}



real32_t GrainPluck::nutReflection(real32_t v) {
	return ivNutFilter->processSample(v);
}



void GrainPluck::pluck(int32_t maxSampleCount, GrainAudioBuffer *outAudioBuffer) {
	
	if (!outAudioBuffer)
		return;
	
	ivRenderBuffer->clear();

	resetBridge();
	resetNut();

	initString();
	

	bool started = false;
	int32_t outIndex = 0;
	
	real32_t prevSample = nextSample();
	for (int32_t i = 1; i < ivSampleCount; i++) {

		real32_t v = nextSample();

		if (!started) {
			if (i > ivDelayLineLength && ((v < 0.0f && prevSample > 0.0f) || (v > 0.0f && prevSample < 0.0f)))
				started = true;
		}
		else {
			ivRenderBuffer->setSample(0, outIndex, v);
			outIndex++;
		}
		
		if (outIndex >= maxSampleCount)
			break;
	}

	outAudioBuffer->copySamples(ivRenderBuffer, ivRenderBuffer->getSampleCount(), 0, 0, 0, 0);
}
