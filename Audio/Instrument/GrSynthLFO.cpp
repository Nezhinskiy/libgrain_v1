//
//  GrSynthLFO.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.12.16.
//

#include "GrSynthLFO.h"
#include "GrSynthLFOEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrFilterButterworth.h"

#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthLFO::gConnectorSetupData[] = {
	{ "Frequency", GrSynthConnector::FLAG_INPUT_ALL, -14.0f, -8.0f, -90.0f },
	{ "Amplitude", GrSynthConnector::FLAG_INPUT_ALL, -14.0f, 8.0f, -90.0f },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_MODULATION, 31.0f, 0.0f, 90.0f },
	{ nullptr }
};

GrParamSetupData GrSynthLFO::gParamSetupData[] = {
	{ PARAM_WAVE, (char *)"Wave", 0, 0, WAVE_COUNT - 1 },
	{ PARAM_RESTART, (char *)"Restart" },
	{ PARAM_BIPOLAR, (char *)"Bipolar" },
	{ PARAM_FREQ, (char *)"Freq", 1, 0.001, 100, 0, 2 },
	{ PARAM_RANDOM_SWITCH, (char *)"RandomSwitch" },
	{ PARAM_RANDOM_FREQ, (char *)"RandomFreq", 1, 0.001, 100, 0, 2 },
	{ PARAM_MOD_FREQ_SWITCH, (char *)"Mot1Switch" },
	{ PARAM_MOD_FREQ_AMOUNT, (char *)"Mod1Amount", 0, 0, 100, 0, 2 },
	{ PARAM_MOD_AMP_SWITCH, (char *)"Mot2Switch" },
	{ PARAM_MOD_AMP_AMOUNT, (char *)"Mod2Amount", 0, 0, 100, 0, 2 },
	{ PARAM_DELAY_SWITCH, (char *)"DelaySwitch" },
	{ PARAM_DELAY_TIME, (char *)"DelayTime", 0, 0, 100, 0, 2 },
	{ PARAM_FADE_IN, (char *)"DelayFadeIn", 0, 0, 100, 0, 2 },
	{ PARAM_MODIFY, (char *)"Modify", 0, -10, 10, 0, 2 },
	{ PARAM_LPF_FREQ, (char *)"LowPassFreq", 100, 1, 100, 0, 2 },
	{ -1 },
};

GrSynthEditor *GrSynthLFO::gEditor = nullptr;



bool GrSynthLFO::gWavesInitialized = false;
GrWave *GrSynthLFO::gWaves[WAVE_COUNT];



GrSynthLFO::GrSynthLFO(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthLFOEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	
	if (!gWavesInitialized) {
		
		i32_t resolution = 4096;
		
		GrWave *wave = gWaves[WAVE_SINE] = new GrWave(resolution, mSampleRate);
		wave->addSine(1);

		wave = gWaves[WAVE_TRIANGLE] = new GrWave(resolution, mSampleRate);
		wave->addTriangle(10);
		
		wave = gWaves[WAVE_SAW] = new GrWave(resolution, mSampleRate);
		wave->addSaw(10);

		wave = gWaves[WAVE_SAW_UP] = new GrWave(resolution, mSampleRate);
		wave->addSaw(10);

		wave = gWaves[WAVE_SQUARE] = new GrWave(resolution, mSampleRate);
		wave->addSquare(10, 0.065f);

		gWavesInitialized = true;
		
		for (i32_t i = 0; i < WAVE_COUNT; i++) {
			if (i != WAVE_SINE && i != WAVE_SH) {
				wave = gWaves[i];
				wave->highVersions(10, 127, 1);
				wave->normalizeAll();
				wave->finalize();
			}
		}
	}
	

	
	mCategory = ModuleCategory::Modulator;
	setFlags(FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);

	mWidth = mHeight = 48;
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MOD_COLOR_INDEX));

	
	// Lowpass filter
	
	mLowPassFilter = new GrFilterButterworth(mSampleRate);
	mLowPassFilter->setFilterType(GrFilterButterworth::FilterType::LowPass);
}



GrSynthLFO::~GrSynthLFO() noexcept {
	
	delete mLowPassFilter;
}



gr_err_t GrSynthLFO::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthLFO::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthLFO::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		connect(CIN_FREQ);
		connect(CIN_AMP);

		setUsedInNetwork();
		setConnected();
	}

	return false;	// Is never an oscillator
}



void GrSynthLFO::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	i32_t readerIndex[2] = { CIN_FREQ, CIN_AMP };

	for (i32_t i = 0; i < 2; i++) {
		i32_t inputIndex = readerIndex[i];
		if (triggerInput(inputIndex, renderNote, length)) {
			if (mInputModules[inputIndex]->isEnvelope()) {
				i32_t envLength = mInputModules[inputIndex]->envLength();
				if (mEnvLength < 0)
					mEnvLength = envLength;
				else if (envLength < mEnvLength)
					mEnvLength = envLength;
			}
		}
	}
	
	if (length < 0)
		length = renderNote->getSamplesNeeded();


	adjustReqLength(length);


	if (isFirstTimeTrigger()) {
		
		// Compute the control value
	
		_rSampleAndHoldValue = Gr::random();
		mControlValue = computeValue(_rFreq * renderNote->getStartSampleIndex() / mSampleRate);
	}
}



void GrSynthLFO::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rWaveform = getWaveform();
	_rRestartFlag = getRestartSwitch();
	_rBipolarFlag = getBipolarSwitch();
	_rFreq = getFreq().real32();
	_rRandomSwitch = getRandomSwitch();
	_rRandomFreq = getRandomFreq().real32();
	
	_rDelayFlag = getDelaySwitch();
	_rDelay = getDelay().real32();
	_rFadeIn = getFadeIn().real32();

	r32_t v = getModify().real32();
	_rUseModify = std::fabs(v) > GR_AUDIO_MIN_PARAM_VALUE;
	_rModifyExponent = v > 0.0f ? (v + 1) : (1.0f / (-v + 1));

	_rLPFFreq = getLPFFreq().real32();

	_rModFreqSwitch = getModFreqSwitch();
	_rModFreqAmount = getModFreqAmount().real32() / 100.0f;
	_rModAmountSwitch = getModAmountSwitch();
	_rModAmountAmount = getModAmountAmount().real32() / 100.0f;
}



i32_t GrSynthLFO::trim(i32_t length) noexcept {

	adjustRenderLength(length);
	
	if (getModFreqSwitch() && inputExists(CIN_FREQ))
		mInputModules[CIN_FREQ]->trim(length);

	if (getModAmountSwitch() && inputExists(CIN_AMP))
		mInputModules[CIN_AMP]->trim(length);

	return length;
}



inline r32_t GrSynthLFO::computeValue(r64_t t) noexcept {

	if (t > 1.0)
		t = t - (i64_t)t;
	
	r32_t value = 0.0;

	switch (_rWaveform) {
			
		case WAVE_SINE:
			value = std::sin(t * M_TAU);
			if (!_rBipolarFlag)
				value = value / 2 + 0.5f;
			break;

		case WAVE_TRIANGLE:
			if (t < 0.5)
				value = t + t;
			else
				value = 1.0 - (t - 0.5) * 2.0;
			if (_rBipolarFlag)
				value = value + value - 1.0f;
			break;

		case WAVE_SAW:
			value = 1.0 - t;
			if (_rBipolarFlag)
				value = value + value - 1.0f;
			break;
			
		case WAVE_SAW_UP:
			value = t;
			if (_rBipolarFlag)
				value = value + value - 1.0f;
			break;

		case WAVE_SQUARE:
			value = t < 0.5 ? 1.0f : 0.0f;
			if (_rBipolarFlag)
				value = value + value - 1.0f;
			break;

		case WAVE_SH:
			if (_rBipolarFlag)
				value = _rSampleAndHoldValue + _rSampleAndHoldValue - 1.0f;
			else
				value = _rSampleAndHoldValue;
			break;
	}

	if (_rUseModify) {
		if (value >= 0.0f)
			value = powf(value, _rModifyExponent);
		else
			value = powf(-value, _rModifyExponent);
	}
	
	return value;
}



bool GrSynthLFO::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {

		try {
			i32_t length = mRenderLength;

			checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER);
			
			initInputReaders(renderNote);

			r32_t freq = _rFreq;
			if (_rRandomSwitch) {
				freq += Gr::random(_rRandomFreq);
				GR_CLAMP(freq, 0.01f, 200.0f);
			}
			

			r64_t t = 0.0;
			if (!_rRestartFlag)
				t = freq * renderNote->getStartSampleIndex() / mSampleRate;

			r64_t tStep = 1.0 / mSampleRate * freq;
			r32_t value = 0.0f;
			_rSampleAndHoldValue = Gr::random();

			i32_t delayCountDown = _rDelayFlag ? (i32_t)(_rDelay * mSampleRate) : 0;
			i32_t fadeInLength = _rDelayFlag ? (i32_t)(_rFadeIn * mSampleRate) : 0;
			
			bool useModFreq = _rModFreqSwitch & mInputReaders[CIN_FREQ].mUsed;
			bool useModAmp = _rModAmountSwitch & mInputReaders[CIN_AMP].mUsed;
			bool useDelay = delayCountDown > 0;
			bool useFadeIn = fadeInLength > 0;
			
			r64_t fadeInAmount = 0.0;
			r64_t fadeInStep = useFadeIn ? 1.0 / fadeInLength : 0.0;
				
			
			mLowPassFilter->setFreq(_rLPFFreq);
			mLowPassFilter->reset();
			
			for (i32_t sampleIndex = 0; sampleIndex < length; sampleIndex++) {

				readInputs();

				if (useDelay) {
					writeToBuffer(0.0f);
					delayCountDown--;
					if (delayCountDown < 0)
						useDelay = false;
				}
				else {

					if (t > 1.0)
						t = t - (i64_t)t;
					
					value = computeValue(t);

					if (useModAmp) {	// Amplitude modulation
						value *= mInputReaders[CIN_AMP]._mValue * _rModAmountAmount;
					}

					if (useFadeIn) {
						value *= fadeInAmount;
						fadeInAmount += fadeInStep;
						if (fadeInAmount >= 1.0)
							useFadeIn = false;
					}

					
					if (sampleIndex == 0) {
						i32_t n = (r32_t)mSampleRate / _rLPFFreq;
						for (i32_t i = 0; i < n; i++)
						mLowPassFilter->process(value);
					}
					else {
						value = mLowPassFilter->process(value);
					}
					
					writeToBuffer(value);
				}

				if (useModFreq) {	// Frequency modulation
					t += tStep * mInputReaders[CIN_FREQ]._mValue * _rModFreqAmount;
				}
				else
					t += tStep;

				if (t > 1.0 || t < 0.0) {
					_rSampleAndHoldValue = Gr::random();
				}
			}

			mSampleCount = mRenderLength;
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}

	}
	
	return result;
}



void GrSynthLFO::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
	GrRGB textColor(1.0f);
	
	GrRectd textRect = mViewRect;
	
    gc.save();
    gc.scale(textRect, view->getScale() * 1.4);
	
    gc.restore();
}



void GrSynthLFO::saveSpecificData(GrFile *file) {
	
}


/*
void GrSynthLFO::readData(GrFile *file) noexcept {

	while (file->readNext()) {
		
		switch (file->getReadType()) {
			case GrFile::ReadType::Class:
				break;

			case  GrFile::ReadType::ClassEnd:
				return;

			case  GrFile::ReadType::Value:
				setParam(file->getNameUTF8(), file->getValueUTF8());
				break;

			default:
				break;
		}
	}
}
*/



