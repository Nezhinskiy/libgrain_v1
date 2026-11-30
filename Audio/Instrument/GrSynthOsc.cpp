//
//  GrSynthOsc.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#include "GrSynthOsc.h"
#include "GrSynthOscEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"

#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthOsc::gConnectorSetupData[] = {
	{ "Pitch 1", GrSynthConnector::FLAG_INPUT_ALL, -30, -30, -90 },
	{ "Pitch 2", GrSynthConnector::FLAG_INPUT_ALL, -30, -20, -90 },
	{ "Phase", GrSynthConnector::FLAG_INPUT_ALL, -30, -10, -90 },
	{ "Wave Mod", GrSynthConnector::FLAG_INPUT_ALL, -30, 0, -90 },
	{ "Amplitude", GrSynthConnector::FLAG_INPUT_ALL, -30, 10, -90 },
	{ "Drive", GrSynthConnector::FLAG_INPUT_ALL, -30, 20, -90 },
    { "Feedback", GrSynthConnector::FLAG_INPUT_ALL, -30, 30, -90 },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0, 45, 180 },
	{ nullptr }
};


GrParamSetupData GrSynthOsc::gParamSetupData[] = {
	{ PARAM_WAVE, "Wave", 0, 0, WAVE_LAST },
	{ PARAM_PHASE_SWITCH, "PhaseSwitch" },
	{ PARAM_PHASE, "Phase", 0, 0, 360, 0, 2  },
	{ PARAM_PHASE_RANDOM, "PhaseRandom", 0, 0, 100, 0, 2 },
	{ PARAM_TRANSPOSE_SWITCH, "TransposeSwitch" },
	{ PARAM_TRANSPOSE, "Transpose", 0, -120, 120, 0, 0, 1, 12 },
	{ PARAM_TUNE_SWITCH, "TuneSwitch" },
	{ PARAM_TUNE, "Tune", 0, -50, 50, 0, 2 },
	{ PARAM_RANDOM_SWITCH, "RandomSwitch" },
	{ PARAM_RANDOM, "Random", 0, 0, 10, 0, 2 },
	{ PARAM_PITCH_SCALE_SWITCH, "PitchScaleSwitch" },
	{ PARAM_PITCH_SCALE, "PitchScale", 1, -10, 10 },
	{ PARAM_PITCH_SCALE_PIVOT, "PitchScalePivot", 60, 1, 140 },
	{ PARAM_MOD1_SWITCH, "Mod1Switch" },
	{ PARAM_MOD1_AMOUNT, "Mod1Amount", 0, -120, 120, 0, 2 },
	{ PARAM_MOD2_SWITCH, "Mod2Switch" },
	{ PARAM_MOD2_AMOUNT, "Mod2Amount", 0, -120, 120, 0, 2 },
	{ PARAM_WAVE_MOD_SWITCH, "WaveModSwitch" },
	{ PARAM_WAVE_MOD_AMOUNT, "WaveModAmount", 0, 0, 100, 0, 2 },
	{ PARAM_WAVE_MOD_SPAN, "WaveModSpan", 0, 0, 100, 0, 2 },
	{ PARAM_INVERT_WAVE, "InvertWave" },
	{ PARAM_INVERT_POLARITY, "InvertPolarity" },
	{ PARAM_TUNE_BEAT, "TuneBeat" },
	{ PARAM_HARD_ATTACK, "HardAttack" },
	{ PARAM_HARMONIC, "Harmonic", 1, 1, 512 },
	{ PARAM_DRIVE_MODE, "DriveMode", 0, 0, 2 },
	{ PARAM_DRIVE_AMOUNT, "DriveAmount", 0, 0, 100, 0, 2 },
	{ PARAM_BIT_DEPTH_SWITCH, "BitDepthSwitch" },
	{ PARAM_BIT_DEPTH, "BitDepth", 8, 1, 32, 1, 0 },
	{ PARAM_MULTI_SWITCH, "MultiSwitch" },
	{ PARAM_MULTI_COUNT, "MultiCount", 2, 2, 100, 1, 0 },
	{ PARAM_DISTRIBUTION, "MultiDistribution", 0, 0, 100, 1, 2 },
	{ PARAM_DISTRIBUTION_POW, "MultiDistributionPow", 1, 0.1, 10, 1, 3, 0.1, 1 },
    { PARAM_FEEDBACK_AMOUNT, "FeedbackAmount", 0, 0, 100, 0.1, 2, 1, 10 },
    { PARAM_FEEDBACK_DELAY, "FeebackDelay", 1, 0.1, 20, 0.1, 2, 0.1, 1 },
	{ -1 }
};


GrSynthEditor *GrSynthOsc::gEditor = nullptr;


bool GrSynthOsc::gWavesInitialized = false;
GrWave *GrSynthOsc::gWaves[WAVE_COUNT];



GrSynthOsc::GrSynthOsc(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthOscEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	setCategory(ModuleCategory::Oscillator);
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));
	mWidth = mHeight = 80;

	
	// Module specific initialization
	
	if (!gWavesInitialized) {
		
		Gr::clearPtr((void **)gWaves, WAVE_COUNT);

		GrWave *wave = gWaves[WAVE_SINE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH);

		wave = gWaves[WAVE_TRIANGLE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addTriangle(BASE_PITCH);
		
		wave = gWaves[WAVE_SAW] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSaw(BASE_PITCH);

		wave = gWaves[WAVE_SQUARE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(BASE_PITCH, 0.5f);
		
		wave = gWaves[WAVE_SAWSQUARE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		if (wave->checkWave(BASE_PITCH)) {
			i32_t n = wave->getResolution();
			for (i32_t i = 0; i < n; i++) {
				if (i < n / 2)
					wave->setSample(BASE_PITCH, i, (r32_t)i / (n / 2 - 1));
				else
					wave->setSample(BASE_PITCH, i, -1);
			}
		}

		wave = gWaves[WAVE_SOFT_SAW_12DB] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSineSeries(BASE_PITCH, 1, 1024, 1, 1, 12);

		wave = gWaves[WAVE_SOFT_SAW_24DB] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSineSeries(BASE_PITCH, 1, 1024, 1, 1, 24);

		wave = gWaves[WAVE_SOFT_SQUARE_12DB] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSineSeries(BASE_PITCH, 1, 1024, 2, 1, 12);
		
		wave = gWaves[WAVE_SOFT_SQUARE_24DB] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSineSeries(BASE_PITCH, 1, 1024, 2, 1, 24);

		wave = gWaves[WAVE_PULSE_2] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.02f);

		wave = gWaves[WAVE_PULSE_5] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.05f);

		wave = gWaves[WAVE_PULSE_10] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.1f);

		wave = gWaves[WAVE_PULSE_20] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.2f);

		wave = gWaves[WAVE_PULSE_30] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.3f);

		wave = gWaves[WAVE_PULSE_40] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSquare(10, 0.4f);
		
		wave = gWaves[WAVE_RECTIFIED_SINE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH);
		if (wave->checkWave(BASE_PITCH)) {
			i32_t n = wave->getResolution();
			for (i32_t i = n / 2; i < n; i++) {
				wave->setSample(BASE_PITCH, i, 0);
			}
		}
		
		wave = gWaves[WAVE_ABSOLUTE_SINE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH);
		wave->absolute(BASE_PITCH);

		wave = gWaves[WAVE_ALTERNATING_SINE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH, 2);
		if (wave->checkWave(BASE_PITCH)) {
			i32_t n = wave->getResolution();
			for (i32_t i = n / 2; i < n; i++) {
				wave->setSample(BASE_PITCH, i, 0);
			}
		}
		
		wave = gWaves[WAVE_CAMEL_SINE] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH, 2);
		if (wave->checkWave(BASE_PITCH)) {
			i32_t n = wave->getResolution();
			for (i32_t i = n / 2; i < n; i++) {
				wave->setSample(BASE_PITCH, i, 0);
			}
		}
		wave->absolute(BASE_PITCH);

		
		wave = gWaves[WAVE_NUCLEUS] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH, 2, 0, 1);
		wave->addSine(BASE_PITCH, 8, 0, 1);
		wave->addSine(BASE_PITCH, 20, 0, 1);
		wave->addSine(BASE_PITCH, 28, 0, 1);
		wave->addSine(BASE_PITCH, 50, 0, 1);
		wave->addSine(BASE_PITCH, 82, 0, 1);
		wave->addSine(BASE_PITCH, 126, 0, 1);

		wave = gWaves[WAVE_FIBONACCI] = new GrWave(WAVE_RESOLUTION, mSampleRate);
		wave->addSine(BASE_PITCH, 1, 0, 1);
		wave->addSine(BASE_PITCH, 2, 0, 1);
		wave->addSine(BASE_PITCH, 3, 0, 1);
		wave->addSine(BASE_PITCH, 5, 0, 1);
		wave->addSine(BASE_PITCH, 8, 0, 1);
		wave->addSine(BASE_PITCH, 13, 0, 1);
		wave->addSine(BASE_PITCH, 21, 0, 1);
		wave->addSine(BASE_PITCH, 34, 0, 1);
		wave->addSine(BASE_PITCH, 55, 0, 1);
		wave->addSine(BASE_PITCH, 89, 0, 1);
		wave->addSine(BASE_PITCH, 144, 0, 1);
		
		
		// Finishing

		for (i32_t i = WAVE_FIRST; i < WAVE_COUNT; i++) {
			wave = gWaves[i];
			if (wave) {
				wave->normalize(BASE_PITCH);
				wave->highVersions(BASE_PITCH, HIGHEST_PITCH, PITCH_STEP);
				wave->finalize();
			}
		}

		gWavesInitialized = true;
	}
}



GrSynthOsc::~GrSynthOsc() noexcept {
}



void GrSynthOsc::loadWaveformFromFile(const GrString &filePath) noexcept {

	if (!mCustomWave) {
		mCustomWave = new GrWave(4096, mSampleRate);
	}
	
	if (mCustomWave) {
		mCustomWave->clear(BASE_PITCH);
		mCustomWave->addFromFile(BASE_PITCH, filePath);
		mCustomWave->normalize(BASE_PITCH);
		mCustomWave->highVersions(BASE_PITCH, HIGHEST_PITCH, PITCH_STEP);
		mCustomWave->finalize();
	}
	
	instrumentChanged();
}



gr_err_t GrSynthOsc::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



bool GrSynthOsc::inputShouldTrim(i32_t inputIndex) noexcept {
	
	if (inputExists(inputIndex)) {

		switch (inputIndex) {

			case CIN_PITCH_1:
				return getMod1Switch() && getMod1Amount().isNotZero();

			case CIN_PITCH_2:
				return getMod2Switch() && getMod2Amount().isNotZero();
		
			case CIN_WAVE_SHAPE:
				return getWaveModSwitch() && getWaveModAmount().isPositive();
				
			default:
				return true;
		}
	}
	
	return false;
}



bool GrSynthOsc::inputShouldRead(i32_t inputIndex) noexcept {
	
	if (!inputExists(inputIndex))
		return false;

	switch (inputIndex) {

		case CIN_PITCH_1:
			return getMod1Switch() && getMod1Amount().isNotZero();

		case CIN_PITCH_2:
			return getMod2Switch() && getMod2Amount().isNotZero();

		case CIN_WAVE_SHAPE:
			return getWaveModSwitch() && getWaveModAmount().isPositive();
	}

	return true;
}



void GrSynthOsc::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthOsc::checkConnections() noexcept {
	
	if (!isConnected()) {

		for (i32_t i = 0; i < mInputCount; i++)
			mInputModules[i] = connect(i);

		setConnected();
		setUsedInNetwork();
	}

	return true;	// Is an oscillator
}



void GrSynthOsc::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
}



bool GrSynthOsc::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;
	
	if (shouldRender(renderNote)) {

		try {

			i32_t _rWaveIndex = getWaveIndex();
			bool _rTransposeSwitch = getTransposeSwitch();
			i32_t _rTranspose = getTranspose();
			bool _rTuneSwitch = getTuneSwitch();
			r32_t _rTune = getTune().real32() / 100;
			bool _rRandomSwitch = getRandomSwitch();
			r32_t _rRandom = getRandom().real32() / 10;
			bool _rPitchScaleSwitch = getPitchScaleSwitch();
			r32_t _rPitchScale = getPitchScale().real32();
			r32_t _rPitchScalePivot = getPitchScalePivot().real32();
			bool _rPhaseSwitch = getPhaseSwitch();
			r32_t _rPhase = getPhase().real32();
			r32_t _rPhaseRandom = getPhaseRandom().real32();

			bool _rModSwitch[2];
			_rModSwitch[0] = getMod1Switch();
			_rModSwitch[1] = getMod2Switch();
			
			r32_t _rModAmount[2];
			_rModAmount[0] = getMod1Amount().real32();
			_rModAmount[1] = getMod2Amount().real32();

			bool _rWaveModSwitch = getWaveModSwitch();
			r32_t _rWaveModAmount = getWaveModAmount().real32() / 100;
			r32_t _rWaveModSpan = getWaveModSpan().real32() / 100;
			bool _rWaveModUsed = _rWaveModSwitch && _rWaveModAmount > GR_AUDIO_MIN_PARAM_VALUE;

			bool _rInvertWave = getInvertWave();
			bool _rInvertPolarity = getInvertPolarity();
			bool _rTuneBeat = getTuneBeat();
			bool _rHardAttack = getHardAttack();


			i32_t _rDriveMode = getDriveMode();
			r32_t _rDriveAmount = getDriveAmount().real32() / 100;
			i32_t _rDriveUsed = _rDriveMode != DRIVE_OFF && _rDriveAmount > GR_AUDIO_MIN_PARAM_VALUE;

			bool _rBitDepthSwitch = getBitDepthSwitch();
			i32_t _rBitDepth = getBitDepth();
			r32_t _rBitDepthF = std::pow(2, getBitDepth()) * 0.5f;
			r32_t _rBitDepthFInv = 1.0f / _rBitDepthF;
			bool _rBitDepthUsed = _rBitDepthSwitch && _rBitDepth < 32;
			
			i32_t _rMultiCount = getMultiSwitch() ? getMultiCount() : 1;
			bool firstOscFlag = true;

			
			r32_t _rDistribution = getDistribution().real32() / 100 * 12;
			r32_t _rDistributionPow = Gr::clampReal32(getDistributionPow().real32(), 0.001f, 10.0f);
            
            
            r32_t _rFeedbackAmount = getFeedbackAmount().real32() / 10.0f;
            bool _rUseFeedback = _rFeedbackAmount > 0.01f;
            r32_t _rFeedbackDelay = getFeedbackDelay().real32();

            
			GrWave *wave = _rWaveIndex == GrSynthOsc::WAVE_CUSTOM ? mCustomWave : gWaves[_rWaveIndex];

			if (mRenderLength > 1 && wave != nullptr) {

				checkRenderRequirements(renderNote, mRenderLength, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);

				//

				bool perfectSineMode = !_rWaveModUsed && _rWaveIndex == WAVE_SINE;
				r64_t periodWidth = M_TAU / mSampleRate;		// Angle step per sample at 1 Hz

				
				for (i32_t oscIndex = 0; oscIndex < _rMultiCount; oscIndex++) {

					r32_t *d = mBuffer->dataPtrReal32();

					initInputReaders(renderNote);

					i32_t modulationMode = 0x0;
					if (inputExists(CIN_PITCH_1) && _rModSwitch[0]) {
						modulationMode |= (mInputReaders[CIN_PITCH_1].mReadsAudio ? 0x1 : 0x2);
					}
					if (inputExists(CIN_PITCH_2) && _rModSwitch[1]) {
						modulationMode |= (mInputReaders[CIN_PITCH_2].mReadsAudio ? 0x1 : 0x2) << 2;
					}


					r64_t t = 0.0;
					if (_rPhaseSwitch) {
						t = Gr::clampReal64(_rPhase / 360 * M_TAU, 0, M_TAU) * (oscIndex + 1);
						if (_rPhaseRandom > GR_AUDIO_MIN_PARAM_VALUE)
							t += _rPhaseRandom * Gr::random() * M_TAU;
						t = Gr::wrappedReal64(t, 0, M_TAU);
					}

					r32_t signalValue = 0;
				
					bool fadeInFlag = !_rHardAttack;
					r64_t fadeInPhase = 0.0;
					r32_t pitchOffset = 0.0f;
					r32_t syncedTune = _rTune * 10.0f;
					r32_t harmonic = getHarmonic().real32();

					if (_rTransposeSwitch)
						pitchOffset += _rTranspose;

					if (_rTuneSwitch && !_rTuneBeat)
						pitchOffset += _rTune;
					
					if (_rRandomSwitch)
						pitchOffset += _rRandom * Gr::randomBipolar();

					if (_rMultiCount > 1 && _rDistribution > GR_AUDIO_MIN_PARAM_VALUE) {
						r32_t a = Gr::lerpf(-1.0f, 1.0f, (r32_t)oscIndex / (_rMultiCount - 1));
						if (a < 0.0)
							pitchOffset -= std::pow(-a, _rDistributionPow) * _rDistribution;
						else
							pitchOffset += std::pow(a, _rDistributionPow) * _rDistribution;
					}

					
					r32_t modPitch[PITCH_MOD_COUNT];
					r32_t modAmount[PITCH_MOD_COUNT];
					for (i32_t i = 0; i < PITCH_MOD_COUNT; i++) {
						modPitch[i] = _rModAmount[i];
						modAmount[i] = _rModAmount[i] / 10;
					}
					

					GrWaveLookUpInfo waveLookUpInfo(mSampleRate);
					waveLookUpInfo.setInvertWave(_rInvertWave);
					waveLookUpInfo.setInvertPolarity(_rInvertPolarity);


					GrSynthModuleReader *inWaveShapeReader = &mInputReaders[CIN_WAVE_SHAPE];
					GrSynthModuleReader *inPhaseReader = &mInputReaders[CIN_PHASE];
					GrSynthModuleReader *inAmpReader = &mInputReaders[CIN_AMP];
					GrSynthModuleReader *inDriveReader = &mInputReaders[CIN_DRIVE];
                    GrSynthModuleReader *inFeedbackReader = &mInputReaders[CIN_FEEDBACK];

					r32_t driveMix = 1.0f;
					
					for (i32_t sampleIndex = 0; sampleIndex < mRenderLength; sampleIndex++) {

						readInputs();
						
						r32_t pitch = mRenderPitchLUT->getValueAtIndex(sampleIndex);
						if (_rPitchScaleSwitch)
							pitch = (pitch - _rPitchScalePivot) * _rPitchScale + _rPitchScalePivot;
						pitch += pitchOffset;

						r64_t la = t;

						switch (modulationMode) {

							case 0x1:	// Mod 1 FM
								la += std::sin(inputValueFast(CIN_PITCH_1) * modAmount[0]);
								break;
							
							case 0x2:	// Mod 1 Pitch
								pitch += inputValueFast(CIN_PITCH_1) * modPitch[0];
								break;

							case 0x4:	// Mod 2 FM
								la += std::sin(inputValueFast(CIN_PITCH_2) * modAmount[1]);
								break;

							case 0x8:	// Mod 2 Pitch
								pitch += inputValueFast(CIN_PITCH_2) * modPitch[1];
								break;

							case 0x5:	// Mod 1 FM, Mod 2 FM
								la += std::sin(inputValueFast(CIN_PITCH_1) * modAmount[0] + inputValueFast(CIN_PITCH_2) * modAmount[1]);
								break;

							case 0xA:	// Mod 1 Pitch, Mod 2 Pitch
								pitch += inputValueFast(CIN_PITCH_1) * modPitch[0] + inputValueFast(CIN_PITCH_2) * modPitch[1];
								break;
							
							case 0x9:	// Mod 1 FM, Mod 2 Pitch
								la += std::sin(inputValueFast(CIN_PITCH_1) * modAmount[0]);
								pitch += inputValueFast(CIN_PITCH_2) * modPitch[1];
								break;

							case 0x6:	// Mod 1 Pitch, Mod 2 FM
								pitch += inputValueFast(CIN_PITCH_1) * modPitch[0];
								la += std::sin(inputValueFast(CIN_PITCH_2) * modAmount[1]);
								break;
						}

						
                        // Phase modulation
						if (_rPhaseSwitch && inPhaseReader->mUsed) {
							la += inPhaseReader->_mValue * M_TAU;
						}

                        // FM Feedback
                        if (_rUseFeedback) {
                            if (inFeedbackReader->mUsed)
                                la += _mFeedbackSample * _rFeedbackAmount * inFeedbackReader->_mValue;
                            else
                                la += _mFeedbackSample * _rFeedbackAmount;
                        }

                        //
                        r32_t freq = GrAudio::freqFromPitch(pitch);
						if (_rTuneSwitch && _rTuneBeat)
							freq += syncedTune;

						freq *= harmonic;
						r64_t tStep = periodWidth * freq;

						if (perfectSineMode) {
							signalValue = std::sin(la);
						}
						else {
							r32_t pos = la / M_TAU;
							
							waveLookUpInfo.setPos(pos);
							waveLookUpInfo.setFreq(freq);
							signalValue = wave->lookUp(waveLookUpInfo);

							if (_rWaveModUsed) {
								if (inWaveShapeReader->mUsed) {
									waveLookUpInfo.setPos(pos + inWaveShapeReader->_mValue * _rWaveModSpan);
								}
								else {
									waveLookUpInfo.setPos(pos + _rWaveModSpan);
								}

								signalValue += signalValue * wave->lookUp(waveLookUpInfo) * _rWaveModAmount;

								// TODO: Alternative wave mod mode
								// signalValue = signalValue * (1.0f - _rWaveModAmount) + wave->lookUp(waveLookUpInfo) * _rWaveModAmount;
							}
						}

						if (inAmpReader->mUsed) {
							signalValue *= inAmpReader->_mValue;
						}

						if (fadeInFlag) {
							fadeInPhase += tStep;
							if (fadeInPhase < M_PI)
								signalValue *= fadeInPhase / M_PI;
							else
								fadeInFlag = false;
						}
						

						// Drive

						if (_rDriveUsed) {

							if (inDriveReader->mUsed)
								driveMix = inDriveReader->_mValue;

							r32_t driveValue = 0;
							if (_rDriveMode == 1)
								driveValue = GrSignal::drive1(signalValue, 5, _rDriveAmount);
							else if (_rDriveMode == 2)
								driveValue = GrSignal::drive2(signalValue, _rDriveAmount);

							signalValue = driveMix * driveValue + (1.0f - driveMix) * signalValue;
						}


						// Bit Depth
						
						if (_rBitDepthUsed) {
							if (signalValue >= 0)
								signalValue = (i32_t)(signalValue * _rBitDepthF + 0.5f) * _rBitDepthFInv;
							else
								signalValue = (i32_t)(signalValue * _rBitDepthF - 0.5f) * _rBitDepthFInv;
						}

                        _mFeedbackSample = signalValue;
                        
						if (firstOscFlag)
							*d++ = signalValue;
						else
							*d++ += signalValue;
/*						else {
							if (oscIndex & 0x1)			// TODO: Flip polarities?
								*d++ -= signalValue;
							else
								*d++ += signalValue;
						}
*/
						t += tStep;
						if (t > M_TAU)
							t -= M_TAU;
						else if (t < 0)
							t += M_TAU;
					}

					firstOscFlag = false;
				}
			}

			if (_rMultiCount > 1) {
				mBuffer->scale(1.0f / _rMultiCount);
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



void GrSynthOsc::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {

	r32_t alpha = drawAlpha(highlightMode);

	GrRectd waveRect(mViewRect.mX + 20, mViewRect.centerY() - 24, mViewRect.mWidth - 30, 20);
	GrRectd textRect1(mViewRect.mX, mViewRect.centerY() - 4, mViewRect.mWidth, 16);
	GrRectd textRect2(mViewRect.mX, mViewRect.centerY() + 12, mViewRect.mWidth, 16);

    
	char buffer[20];
	snprintf(buffer, 20, "%d", getTransposeSwitch() ? getTranspose() : 0);

    gc.save();
    gc.scale(textRect1, 1.6);
    gc.drawTextInRect(buffer, textRect1, GrAlignment::Center, view->font(), mColor, alpha);
    gc.restore();

    getHarmonic().toStr(buffer, 20, GR_FIX_DECIMAL_PRECISION);
    if (getMultiSwitch())
		snprintf(&buffer[strlen(buffer)], 20 - strlen(buffer), "/%d", getMultiCount());

    gc.drawTextInRect(buffer, textRect2, GrAlignment::Center, view->font(), mColor, alpha);
	
	GrWave *wave = getWave();
	if (wave) {

        gc.setStrokeColor(mColor, alpha);
        gc.setStrokeWidth(1.5f);
        gc.setStrokeJoinStyle(GrStrokeJoinStyle::Round);
        gc.setStrokeCapStyle(GrStrokeCapStyle::Round);
		wave->draw((GrView *)view, gc, waveRect, 100);
	}
}



void GrSynthOsc::saveSpecificData(GrFile *file) {
/*
 GrFile::checkBeforeWriting(file);

    i32_t i = 0;
    while (gParamSetupData[i].mId >= 0) {
        gParamSetupData[i].writeLineToDataFile(file, mParam[i]);
        i++;
    }
 */
}


/*
void GrSynthOsc::readData(GrFile *file) noexcept {

    if (file) {

        i32_t propertyIndex = 0;
        bool run = true;
        while (run) {
        
 GrFile::ReadResultType type = file->readNext();
            switch (type) {

                case GrFile::ReadResultType::Class:
                    // TODO: This is an error
                    break;

                case GrFile::ReadResultType::ClassEnd:
                    run = false;
                    break;

                case GrFile::ReadResultType::Property:
                    switch (propertyIndex) {
                        case 0: mUid = file->getInt32(); break;
                        case 1: mPos.mX = file->getReal64(); break;
                        case 2: mPos.mY = file->getReal64(); break;
                    }
                    propertyIndex++;
                    break;
                    
                case GrFile::ReadResultType::NamedProperty:
                    {
                        if (!setParam(file->getNameUTF8(), file->getValueUTF8())) {
                            printf("Error at position %lld\n", file->getPos());
                            // TODO: Check for errors!
                        }
                    }
                    break;
                    

                default:
                    break;
            }
        }
    }
}
*/



gr_err_t GrSynthOsc::fileReaderSetValue(GrFileReader *reader) noexcept {

    return GrSynthModule::fileReaderSetValue(reader);
}
