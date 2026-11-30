//
//  GrSynthFilter.h
//  GrLib
//
//  Created by Roald Christesen on 22.08.16.
//

#ifndef __GrSynthFilter_h__
#define __GrSynthFilter_h__

#include "GrSynthModule.h"
#include "GrFilterLP.h"
#include "GrFilterLadder.h"
#include "GrFilterButterworth.h"
#include "GrFilterBandPass.h"
#include "GrFilterAllPass.h"



class GrFilter;



class GrSynthFilterTypeDescription {

public:
	const char *mName = nullptr;
	bool mHasResonance = false;
	bool mHasFreqRange = false;
	i32_t mIndex = 0;
};



class GrSynthFilter : public GrSynthModule {
	
	friend class GrSynthFilterEditor;

public:
	enum FilterType {
		LowPass_24 = 0,
		Ladder_24,
		BW_LowPass,
		BW_HighPass,
		BW_BandPass,
		BW_BandStop,
		BandPass_1,
		AllPass
	};

	enum {
		FILTER_TYPE_COUNT = 8
	};

	enum {
		CIN_AUDIO = 0,
		CIN_FREQ_MOD_1,
		CIN_FREQ_MOD_2,
		CIN_RESONANCE,
		COUT,

		CIN_COUNT = 4,
		CIN_FREQ_MOD_COUNT = 2
	};
	
	enum {
		PARAM_FILTER_TYPE = 0,
		PARAM_PITCH_A,
		PARAM_PITCH_B,
		PARAM_PITCH_RANGE,
		PARAM_KEY_TRACK_SWITCH,
		PARAM_KEY_TRACK,
		PARAM_RESONANCE_SWITCH,
		PARAM_RESONANCE,
		PARAM_AMOUNT,
		PARAM_VELOCITY,
		PARAM_VELOCITY_INVERT,
		PARAM_MOD_FREQ_1_SWITCH,
		PARAM_MOD_FREQ_1_AMOUNT,
		PARAM_MOD_FREQ_2_SWITCH,
		PARAM_MOD_FREQ_2_AMOUNT,
        PARAM_STAGES,
        PARAM_FEEDBACK_SWITCH,
        PARAM_FEEDBACK,
	};


protected:
	
	// Render values
	
	r32_t _rPitchA, _rPitchB, _rPitchRange;
	bool _rKeybTrackSwitch;
	r32_t _rKeybTrack;
	r32_t _rResonance;
	bool _rResoncanceSwitch;
	r32_t _rAmount;
	r32_t _rVelocity;
	bool _rVelocityInvert;
	r32_t _rModAmount[CIN_FREQ_MOD_COUNT];
	bool _rModSwitch[CIN_FREQ_MOD_COUNT];
	bool _rUseResonance;
	bool _rUseResonanceMod;
	bool _rUseRangeMod;
	bool _rHasRange;
	r32_t _rRangeValue;
	r32_t _rEffectiveResonance;
    bool _rUseFeedback;
    bool _rFeedbackSwitch;
    r32_t _rFeedback;
    i32_t _rStageCount;

	
	//

	bool mResetMode = true;
	r32_t mCurrentPitch = 1.0f;
	
	GrFilter *mFilter = nullptr;
	GrFilterLP _mFilterLP;
	GrFilterLadder _mFilterLadder;
	GrFilterButterworth _mFilterButterworth;
	GrFilterBandPass _mFilterBandPass;
	GrFilterAllPass _mFilterAllPass;
	

	//
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	
	static GrSynthFilterTypeDescription gFilterDescriptions[FILTER_TYPE_COUNT];

	

public:
	GrSynthFilter(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthFilter() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthFilter"; }
	virtual const char *typeName() const noexcept override { return "Filter"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }
	
	
	bool isModIndex(i32_t index) const noexcept { return index >= 0 && index < CIN_FREQ_MOD_COUNT; }

	// Parameter getters
	
	i32_t getFilterType() const noexcept { return paramInt(PARAM_FILTER_TYPE); }
	GrFix getPitchA() const noexcept { return paramFix(PARAM_PITCH_A); }
	GrFix getPitchB() const noexcept { return paramFix(PARAM_PITCH_B); }
	GrFix getPitchRange() const noexcept { return paramFix(PARAM_PITCH_RANGE); }
	bool getKeybTrackSwitch() const noexcept { return paramBool(PARAM_KEY_TRACK_SWITCH); }
	GrFix getKeybTrack() const noexcept { return paramFix(PARAM_KEY_TRACK); }
	bool getResonanceSwitch() const noexcept { return paramBool(PARAM_RESONANCE_SWITCH); }
	GrFix getResonance() const noexcept { return paramFix(PARAM_RESONANCE); }
	GrFix getAmount() const noexcept { return paramFix(PARAM_AMOUNT); }
	GrFix getVelocity() const noexcept { return paramFix(PARAM_VELOCITY); }
	bool getVelocityInvert() const noexcept { return paramBool(PARAM_VELOCITY_INVERT); }
	bool getMod1Switch() const noexcept { return paramBool(PARAM_MOD_FREQ_1_SWITCH); }
	GrFix getMod1Amount() const noexcept { return paramFix(PARAM_MOD_FREQ_1_AMOUNT); }
	bool getMod2Switch() const noexcept { return paramBool(PARAM_MOD_FREQ_2_SWITCH); }
	GrFix getMod2Amount() const noexcept { return paramFix(PARAM_MOD_FREQ_2_AMOUNT); }
    i32_t getStages() const noexcept { return paramInt(PARAM_STAGES); }
    bool getFeedbackSwitch() const noexcept { return paramBool(PARAM_FEEDBACK_SWITCH); }
    GrFix getFeedback() const noexcept { return paramFix(PARAM_FEEDBACK); }

		
	// Parameter setters
	
	bool setFilterType(i32_t value) noexcept { return setParam(PARAM_FILTER_TYPE, value); }
	bool setPitchA(GrFix &value) noexcept { return setParam(PARAM_PITCH_A, value); }
	bool setPitchB(GrFix &value) noexcept { return setParam(PARAM_PITCH_B, value); }
	bool setPitchRange(GrFix &value) noexcept { return setParam(PARAM_PITCH_RANGE, value); }
	bool setKeybTrackSwitch(bool value) noexcept { return setParam(PARAM_KEY_TRACK_SWITCH, value); }
	bool setKeybTrack(GrFix &value) noexcept { return setParam(PARAM_KEY_TRACK, value); }
	bool setResonanceSwitch(bool value) noexcept { return setParam(PARAM_RESONANCE_SWITCH, value); }
	bool setResonance(GrFix &value) noexcept { return setParam(PARAM_RESONANCE, value); }
	bool setAmount(GrFix &value) noexcept { return setParam(PARAM_AMOUNT, value); }
	bool setVelocity(GrFix &value) noexcept { return setParam(PARAM_VELOCITY, value); }
	bool setVelocityInvert(bool value) noexcept { return setParam(PARAM_VELOCITY_INVERT, value); }
	bool setMod1Switch(bool value) noexcept { return setParam(PARAM_MOD_FREQ_1_SWITCH, value); }
	bool setMod1Amount(GrFix &value) noexcept { return setParam(PARAM_MOD_FREQ_1_AMOUNT, value); }
	bool setMod2Switch(bool value) noexcept { return setParam(PARAM_MOD_FREQ_2_SWITCH, value); }
	bool setMod2Amount(GrFix &value) noexcept { return setParam(PARAM_MOD_FREQ_2_AMOUNT, value); }
    bool setStages(i32_t value) noexcept { return setParam(PARAM_STAGES, value); }
    bool setFeedbackSwitch(bool value) noexcept { return setParam(PARAM_FEEDBACK_SWITCH, value); }
    bool setFeedback(GrFix &value) noexcept { return setParam(PARAM_FEEDBACK, value); }

	
	//
	
	static GrSynthFilterTypeDescription *getFilterTypeDesciption(i32_t index) noexcept {
		if (index >= 0 && index < FILTER_TYPE_COUNT)
			return &gFilterDescriptions[index];
		return nullptr;
	}
	
	bool hasResonance() const noexcept {
		GrSynthFilterTypeDescription *ftd = getFilterTypeDesciption(getFilterType());
		return ftd ? ftd->mHasResonance : false;
	}
	
	bool hasFreqRange() const noexcept {
		GrSynthFilterTypeDescription *ftd = getFilterTypeDesciption(getFilterType());
		return ftd ? ftd->mHasFreqRange : false;
	}

	
	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;

	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	void _setFilterByLerp(r32_t t) noexcept;
};



#endif
