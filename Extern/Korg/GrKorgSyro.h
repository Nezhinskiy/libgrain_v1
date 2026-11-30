//
//  GrKorgSyro.h
//  GrLib
//
//  Created by Roald Christesen on 17.12.17.
//  Copyright (c) 2017 Roald Christesen. All rights reserved.
//

#ifndef __GrKorgSyro_h__
#define __GrKorgSyro_h__

#include "Gr.h"
#include "GrRefList.h"
#include "korg_syro_volcasample.h"
#include "volcasample_pattern.h"



class GrSignal;



/*
 *	GrKorgVolcaSamplePattern
 *
 ********************************************************************************/


class GrKorgVolcaSamplePattern {

friend class GrKorgSyro;
	
public:
	enum {
		MAX_PART_COUNT = 10
	};
	
private:
	VolcaSample_Pattern_Data *_ivPatternPtr = nullptr;
	VolcaSample_Part_Data *_ivPartPtr[MAX_PART_COUNT];
	
public:
	VolcaSample_Part_Data *getPartPtr(i32_t partIndex) noexcept;
	void setActiveStep(i32_t activeStep) noexcept;
	void setSampleNumber(i32_t partIndex, i32_t sampleNumber) noexcept;
	void setSteps(i32_t partIndex, u16_t steps) noexcept;
	void setParam(i32_t partIndex, i32_t paramIndex, u8_t value) noexcept;
	void setLevel(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_LEVEL, value); }
	void setPan(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_PAN, value); }
	void setSpeed(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_SPEED, value); }
	void setAttack(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_AMPEG_ATTACK, value); }
	void setDecay(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_AMPEG_DECAY, value); }
	void setPitchIntensity(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_PITCHEG_INT, value); }
	void setPitchAttack(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_PITCHEG_ATTACK, value); }
	void setPitchDecay(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_PITCHEG_DECAY, value); }
	void setStartPoint(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_START_POINT, value); }
	void setLength(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_LENGTH, value); }
	void setHiCut(i32_t partIndex, u8_t value) noexcept { setParam(partIndex, VOLCASAMPLE_PARAM_HICUT, value); }
	
	void setFunc(i32_t partIndex, i32_t func, bool value) noexcept;
	void setFuncMotion(i32_t partIndex, bool value) noexcept { setFunc(partIndex, VOLCASAMPLE_FUNC_BIT_NOTION, value); }
	void setFuncLoop(i32_t partIndex, bool value) noexcept { setFunc(partIndex, VOLCASAMPLE_FUNC_BIT_LOOP, value); }
	void setFuncReverb(i32_t partIndex, bool value) noexcept { setFunc(partIndex, VOLCASAMPLE_FUNC_BIT_REVERB, value); }
	void setFuncReverse(i32_t partIndex, bool value) noexcept { setFunc(partIndex, VOLCASAMPLE_FUNC_BIT_REVERSE, value); }
	void setFuncMute(i32_t partIndex, bool value) noexcept { setFunc(partIndex, VOLCASAMPLE_FUNC_BIT_MUTE, !value); }

	
	u8_t _motionValueFromReal32(r32_t value) const noexcept {
		if (value < 0.0f)
			value = 0.0f;
		else if (value > 1.0f)
			value = 1.0f;
		return 128 + value * 127;
	}

	u8_t _motionSpeedValueFromReal32(r32_t value) const noexcept {
		if (value < 0.0f)
			value = 0.0f;
		else if (value > 1.0f)
			value = 1.0f;
		return value * 127;
	}

	void setMotion(i32_t partIndex, i32_t paramIndex, i32_t step, u8_t value) noexcept;
	void setMotionLevel(i32_t partIndex, i32_t step, r32_t startValue, r32_t endValue) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_LEVEL_0, step, _motionValueFromReal32(startValue));
		setMotion(partIndex, VOLCASAMPLE_MOTION_LEVEL_1, step, _motionValueFromReal32(endValue));
	}

	void setMotionPan(i32_t partIndex, i32_t step, r32_t startValue, r32_t endValue) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_PAN_0, step, _motionValueFromReal32(startValue));
		setMotion(partIndex, VOLCASAMPLE_MOTION_PAN_1, step, _motionValueFromReal32(endValue));
	}

	void setMotionSpeed(i32_t partIndex, i32_t step, r32_t startValue, r32_t endValue) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_SPEED_0, step, _motionSpeedValueFromReal32(startValue));
		setMotion(partIndex, VOLCASAMPLE_MOTION_SPEED_1, step, _motionSpeedValueFromReal32(endValue));
	}

	void setMotionAmpAttack(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_AMPEG_ATTACK, step, _motionValueFromReal32(value));
	}

	void setMotionAmpDecay(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_AMPEG_DECAY, step, _motionValueFromReal32(value));
	}

	void setMotionPitchIntensity(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_PITCHEG_INT, step, _motionValueFromReal32(value));
	}

	void setMotionPitchAttack(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_PITCHEG_ATTACK, step, _motionValueFromReal32(value));
	}

	void setMotionPitchDecay(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_PITCHEG_DECAY, step, _motionValueFromReal32(value));
	}

	void setMotionStartPoint(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_START_POINT, step, _motionValueFromReal32(value));
	}

	void setMotionLength(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_LENGTH, step, _motionValueFromReal32(value));
	}

	void setMotionHiCut(i32_t partIndex, i32_t step, r32_t value) noexcept {
		setMotion(partIndex, VOLCASAMPLE_MOTION_HICUT, step, _motionValueFromReal32(value));
	}
};




/*
 *	GrKorgSyro
 *
 ********************************************************************************/


class GrKorgSyro {

public:
	enum {
		VOLCA_SAMPLE_MAX_SAMPLE_COUNT = 100,
		VOLCA_SAMPLE_MAX_PATTERN_COUNT = 10,
		VOLCA_SAMPLE_MAX_PART_COUNT = 10
	};

	
protected:
	GrRefList *ivSyroDataArray = nullptr;

	i32_t _ivVolcaSamplePatternIndex = -1;
	GrKorgVolcaSamplePattern *_ivVolcaSamplePattern = nullptr;

public:
	GrKorgSyro() noexcept;
	~GrKorgSyro() noexcept;

	gr_err_t addSample(i32_t index, GrSignal *buffer, i32_t channel) noexcept;
	gr_err_t addSample(i32_t index, GrSignal *buffer, i32_t channel, i32_t offset, i32_t length) noexcept;
	
	gr_err_t addPattern(i32_t index) noexcept;
	gr_err_t setPattern(i32_t index) noexcept;
	GrKorgVolcaSamplePattern *getVolcaSamplePattern(i32_t index) noexcept;
	
	SyroData *newSyroData(i32_t *outIndex) noexcept;
	
	GrSignal *getSyroStreamBuffer() noexcept;
};



#endif
