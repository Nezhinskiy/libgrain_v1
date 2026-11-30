//
//  GrSynthFormantFilter.cpp
//  GrLib
//
//  Created by Roald Christesen on 21.04.17.
//

#include "GrSynthFormantFilter.h"
#include "GrSynthFormantFilterEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrFFT.h"



GrSynthConnectorSetupData GrSynthFormantFilter::gConnectorSetupData[] = {
	{ "Audio Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -39.0f, 0.0f },
	{ "Formant", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22.0f, -15.0f, -90.0f },
	{ "Shift Frequency", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22.0f, 0.0f, -90.0f },
	{ "Scale Bandwidth", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22.0f, 15.0f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthFormantFilter::gParamSetupData[] = {
	{ -1 }
};

GrSynthEditor *GrSynthFormantFilter::gEditor = nullptr;



void GrSynthFormantFilterPart::set(i32_t groupIndex, i32_t soundIndex) noexcept {

	static const r32_t data[GrSynthFormantFilter::PRESET_COUNT][GrSynthFormantFilter::FREQ_BAND_COUNT][3] = {
	
		// Soprano a, e, i, o, u
		{ { 800, 0, 80 }, { 1150,  -6,  90 }, { 2900, -32, 120 }, { 3900, -20, 130 }, { 4950, -50, 140 } },
		{ { 350, 0, 60 }, { 2000, -20, 100 }, { 2800, -15, 120 }, { 3600, -40, 150 }, { 4950, -56, 200 } },
		{ { 270, 0, 60 }, { 2140, -12,  90 }, { 2950, -26, 100 }, { 3900, -26, 120 }, { 4950, -44, 120 } },
		{ { 450, 0, 70 }, {  800, -11,  80 }, { 2830, -22, 100 }, { 3800, -22, 130 }, { 4950, -50, 135 } },
		{ { 325, 0, 50 }, {  700, -16,  60 }, { 2700, -35, 170 }, { 3800, -40, 180 }, { 4950, -60, 200 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	
		// Alto a, e, i, o, u
		{ { 800, 0, 80 }, { 1150,  -4,  90 }, { 2800, -20, 120 }, { 3500, -36, 130 }, { 4950, -60, 140 } },
		{ { 400, 0, 60 }, { 1600, -24,  80 }, { 2700, -30, 120 }, { 3300, -35, 150 }, { 4950, -60, 200 } },
		{ { 350, 0, 50 }, { 1700, -20, 100 }, { 2700, -30, 120 }, { 3700, -36, 150 }, { 4950, -60, 200 } },
		{ { 450, 0, 70 }, {  800,  -9,  80 }, { 2830, -16, 100 }, { 3500, -28, 130 }, { 4950, -55, 135 } },
		{ { 325, 0, 50 }, {  700, -12,  60 }, { 2530, -30, 170 }, { 3500, -40, 180 }, { 4950, -64, 200 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	
		// Countertenor a, e, i, o, u
		{ { 660, 0, 80 }, { 1120,  -6,  90 }, { 2750, -23, 120 }, { 3000, -24, 130 }, { 3350, -38, 140 } },
		{ { 440, 0, 70 }, { 1800, -14,  80 }, { 2700, -18, 100 }, { 3000, -20, 120 }, { 3300, -20, 120 } },
		{ { 270, 0, 40 }, { 1850, -24,  90 }, { 2900, -24, 100 }, { 3350, -36, 120 }, { 3590, -36, 120 } },
		{ { 430, 0, 40 }, {  820, -10,  80 }, { 2700, -26, 100 }, { 3000, -22, 120 }, { 3300, -34, 120 } },
		{ { 370, 0, 40 }, {  630, -20,  60 }, { 2750, -23, 100 }, { 3000, -30, 120 }, { 3400, -34, 120 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	
		// Tenor a, e, i, o, u
		{ { 650, 0, 80 }, { 1080,  -6,  90 }, { 2650,  -7, 120 }, { 2900,  -8, 130 }, { 3250, -22, 140 } },
		{ { 400, 0, 70 }, { 1700, -14,  80 }, { 2600, -12, 100 }, { 3200, -14, 120 }, { 3580, -20, 120 } },
		{ {	290, 0, 40 }, { 1870, -15,  90 }, { 2800, -18, 100 }, { 3250, -20, 120 }, { 3540, -30, 120 } },
		{ { 400, 0, 40 }, {  800, -10,  80 }, { 2600, -12, 100 }, { 2800, -12, 120 }, { 3000, -26, 120 } },
		{ { 350, 0, 40 }, {  600, -20,  60 }, { 2700, -17, 100 }, { 2900, -14, 120 }, { 3300, -26, 120 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	
		// Bass a, e, i, o, u
		{ { 600, 0, 60 }, { 1040,  -7,  70 }, { 2250,  -9, 110 }, { 2450,  -9, 120 }, { 2750, -20, 130 } },
		{ { 400, 0, 40 }, { 1620, -12,  80 }, { 2400,  -9, 100 }, { 2800, -12, 120 }, { 3100, -18, 120 } },
		{ { 250, 0, 60 }, { 1750, -30,  90 }, { 2600, -16, 100 }, { 3050, -22, 120 }, { 3340, -28, 120 } },
		{ { 400, 0, 40 }, {  750, -11,  80 }, { 2400, -21, 100 }, { 2600, -20, 120 }, { 2900, -40, 120 } },
		{ { 350, 0, 40 }, {  600, -20,  80 }, { 2400, -32, 100 }, { 2675, -28, 120 }, { 2950, -36, 120 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 0, 0, 0 }, {  0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },

		{ { 280, 0, 100 }, {  2620, 0, 100 }, { 3380, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 360, 0, 100 }, {  2220, 0, 100 }, { 2960, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 600, 0, 100 }, {  2060, 0, 100 }, { 2840, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 800, 0, 100 }, {  1760, 0, 100 }, { 2500, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 760, 0, 100 }, {  1320, 0, 100 }, { 2500, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 740, 0, 100 }, {  1180, 0, 100 }, { 2640, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 560, 0, 100 }, {   920, 0, 100 }, { 2560, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 480, 0, 100 }, {   760, 0, 100 }, { 2620, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
		{ { 380, 0, 100 }, {   940, 0, 100 }, { 2300, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
//		{ { 320, 0, 100 }, {   920, 0, 100 }, { 2200, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
//		{ { 560, 0, 100 }, {  1480, 0, 100 }, { 2520, 0, 100 }, { 0, 0, 0 }, { 0, 0, 0 } },
	};
	
	
//	printf("groupIndex: %d, soundIndex: %d\n", groupIndex, soundIndex);
	
	i32_t presetIndex = groupIndex * GrSynthFormantFilter::PRESET_SOUND_COUNT + soundIndex;
//	printf("presetIndex: %d\n", presetIndex);

	if (presetIndex >= 0 && presetIndex < GrSynthFormantFilter::PRESET_COUNT) {
		
		for (i32_t bandIndex = 0; bandIndex < GrSynthFormantFilter::FREQ_BAND_COUNT; bandIndex++) {
//			printf("bandIndex: %d\n", bandIndex);
			mFrequency[bandIndex].setReal32(data[presetIndex][bandIndex][0]);
			mLevel[bandIndex].setReal32(data[presetIndex][bandIndex][1]);
			mBandwidth[bandIndex].setReal32(data[presetIndex][bandIndex][2]);
		}
	}
}



GrSynthFormantFilter::GrSynthFormantFilter(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthFormantFilterEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Oscillator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_RENDER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::FILTER_COLOR_INDEX));

	for (i32_t i = 0; i < FREQ_BAND_COUNT; i++) {
		_mFilters[i] = new GrFilterButterworth(mSampleRate);
		_mFilters[i]->setFilterType(GrFilterButterworth::FilterType::BandPass);
	}
}



GrSynthFormantFilter::~GrSynthFormantFilter() noexcept {
}



const char *GrSynthFormantFilter::getPresetGroupName(i32_t index) noexcept {
	
	const char *names[PRESET_GROUP_COUNT] = {
		"Soprano", "Alto", "Countertenor", "Tenor", "Bass", "Robot"
	};
	
	return index >= 0 && index < PRESET_GROUP_COUNT ? names[index] : "Undefined";
}



const char *GrSynthFormantFilter::getPresetSoundName(i32_t index) noexcept {
	
	const char *names[PRESET_SOUND_COUNT] = {
		"a", "e", "i", "o", "u", "ä", "ö", "ü", "å"
	};
	
	return index >= 0 && index < PRESET_SOUND_COUNT ? names[index] : "Undefined";
}



gr_err_t GrSynthFormantFilter::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthFormantFilter::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthFormantFilter::checkConnections() noexcept {
	
	if (!isConnected()) {

		connect(CIN_AUDIO, true);
		removeInput(CIN_FORMANT);
		// TODO: Check other connections!

		if (hasOscillator()) {
			
			connect(CIN_FORMANT);
			setUsedInNetwork();
		}
		
		setConnected();
	}
		
	return hasOscillator();
}



void GrSynthFormantFilter::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (triggerInput(CIN_AUDIO, renderNote, length)) {	// TODO:XXXX
		adjustReqLength(inputReqLength(CIN_AUDIO));
	}
	
	triggerInput(CIN_FORMANT, renderNote, mReqLength);	// TODO:XXXX
}



i32_t GrSynthFormantFilter::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AUDIO))
		length = trimInput(CIN_AUDIO, length);

	adjustRenderLength(length);

	if (inputExists(CIN_FORMANT))
		trimInput(CIN_FORMANT, length);

	return length;

}



bool GrSynthFormantFilter::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;
	
	
	if (shouldRender(renderNote)) {
		
		try {
            Gr::exc(!inputExists(CIN_AUDIO), Gr::SUCCESS);

			initInputReaders(renderNote);

			i32_t length = mRenderLength;
            Gr::exc(length < 1, Gr::SUCCESS);
			
			bool useFormant = true;

			checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER);


			for (i32_t partIndex = 0; partIndex < PART_COUNT; partIndex++) {
				for (i32_t bandIndex = 0; bandIndex < FREQ_BAND_COUNT; bandIndex++) {

					GrSynthFormantFilterPart *part = getPart(partIndex);

					r32_t freq = part->getFrequency(bandIndex).real32();
					r32_t db = GrAudio::amplitudeFromDezibel(part->getLevel(bandIndex).real32());
					r32_t bandwidth = part->getBandwidth(bandIndex).real32();

					_mLevel[partIndex][bandIndex] = GrAudio::levelFromAmplitude(db);
					r32_t minFreq = _mMinFreq[partIndex][bandIndex] = freq - bandwidth;
					r32_t maxFreq = _mMaxFreq[partIndex][bandIndex] = freq + bandwidth;
				
					if (partIndex == 0) {
						_mFilters[bandIndex]->setFreqRange(minFreq, maxFreq);
						_mFilters[bandIndex]->reset();
					}
				}
			}
			

			r32_t value;
			for (i32_t i = 0; i < length; i++) {

				readInputs();

				r32_t fff = mInputReaders[CIN_FORMANT]._mValue;	// TODO:!

				value = 0.0f;
				for (i32_t bandIndex = 0; bandIndex < FREQ_BAND_COUNT; bandIndex++) {

					r32_t level;

					if (useFormant) {
						if (fff <= 0.0f) {
							_mFilters[bandIndex]->setFreqRange(_mMinFreq[0][bandIndex], _mMaxFreq[0][bandIndex]);
							level = _mLevel[0][bandIndex];
						}
						else if (fff >= 1.0f) {
							_mFilters[bandIndex]->setFreqRange(_mMinFreq[3][bandIndex], _mMaxFreq[3][bandIndex]);
							level = _mLevel[3][bandIndex];
						}
						else if (fff <= 0.33f) {
							r32_t f = fff / 0.33f;
							r32_t minFreq = GR_LERP(_mMinFreq[0][bandIndex], _mMinFreq[1][bandIndex], f);
							r32_t maxFreq = GR_LERP(_mMaxFreq[0][bandIndex], _mMaxFreq[1][bandIndex], f);
							level = GR_LERP(_mLevel[0][bandIndex], _mLevel[1][bandIndex], f);
							_mFilters[bandIndex]->setFreqRange(minFreq, maxFreq);
						}
						else if (fff <= 0.67f) {
							r32_t f = (fff - 0.33f) / 0.34f;
							r32_t minFreq = GR_LERP(_mMinFreq[1][bandIndex], _mMinFreq[2][bandIndex], f);
							r32_t maxFreq = GR_LERP(_mMaxFreq[1][bandIndex], _mMaxFreq[2][bandIndex], f);
							level = GR_LERP(_mLevel[1][bandIndex], _mLevel[2][bandIndex], f);
							_mFilters[bandIndex]->setFreqRange(minFreq, maxFreq);
						}
						else {
							r32_t f = (fff - 0.67f) / 0.33f;
							r32_t minFreq = GR_LERP(_mMinFreq[2][bandIndex], _mMinFreq[3][bandIndex], f);
							r32_t maxFreq = GR_LERP(_mMaxFreq[2][bandIndex], _mMaxFreq[3][bandIndex], f);
							level = GR_LERP(_mLevel[2][bandIndex], _mLevel[3][bandIndex], f);
							_mFilters[bandIndex]->setFreqRange(minFreq, maxFreq);
						}
					}
					else
						level = _mLevel[0][bandIndex];
					
					value += _mFilters[bandIndex]->process(mInputReaders[CIN_AUDIO]._mValue) * level;
				}

				writeToBuffer(value);
			}

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthFormantFilter::saveSpecificData(GrFile *file) {
	
	file->writeLineInt32("BandCount", mBandCount);
	file->writeLineInt32("PartIndex", mPartIndex);

    for (i32_t partIndex = 0; partIndex < PART_COUNT; partIndex++) {
		
		GrSynthFormantFilterPart *p = &mParts[partIndex];
		
        char buffer[10];
        snprintf(buffer, 10, "%c", 'A' + partIndex);
        file->writeKey(buffer);
        file->setOpenLineSkip(5 * 3);

		for (i32_t i = 0; i < 5; i++) {
            file->writeChar('[');
            file->writeTextFix(p->mFrequency[i]); file->writeSpace();
            file->writeTextFix(p->mLevel[i]); file->writeSpace();
            file->writeTextFix(p->mBandwidth[i]);
            file->writeChar(']');
            file->writeSpace();
		}

        file->writeNewLine();
	}
}
