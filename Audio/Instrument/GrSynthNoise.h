//
//  GrSynthNoise.h
//  GrLib
//
//  Created by Roald Christesen on 03.09.16.
//

#ifndef __GrSynthNoise_h__
#define __GrSynthNoise_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthNoise : public GrSynthModule {
	
public:
	
	enum {
		MODE_WHITE = 0,
		MODE_PERLIN,
		MODE_CLICKS,
		MODE_COUNT
	};

	enum {
		CIN_AMP = 0,
		COUT
	};
	
	enum {
		PARAM_MODE = 0,
		PARAM_MIN_DISTANCE,		// Used in Clicks
		PARAM_MAX_DISTANCE,		// dito
		PARAM_RELEASE_TIME,		// dito
		PARAM_SPEED				// Used in Perlin Noise
	};
	
protected:
	
	r32_t mCurrentValue = 0.0f;
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthNoise(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthNoise() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthNoise"; }
	virtual const char *typeName() const noexcept override { return "Noise"; }


	// Parameter get/set

	i32_t getMode() const noexcept { return paramInt(PARAM_MODE); }
	GrFix getMinDistance() const noexcept { return paramFix(PARAM_MIN_DISTANCE); }
	GrFix getMaxDistance() const noexcept { return paramFix(PARAM_MAX_DISTANCE); }
	GrFix getReleaseTime() const noexcept { return paramFix(PARAM_RELEASE_TIME); }
	GrFix getSpeed() const noexcept { return paramFix(PARAM_SPEED); }

	bool setMode(i32_t value) noexcept { return setParam(PARAM_MODE, value); }
	bool setMinDistance(GrFix &value) noexcept { return setParam(PARAM_MIN_DISTANCE, value); }
	bool setMaxDistance(GrFix &value)  noexcept { return setParam(PARAM_MAX_DISTANCE, value); }
	bool setReleaseTime(GrFix &value)  noexcept { return setParam(PARAM_RELEASE_TIME, value); }
	bool setSpeed(GrFix &value)  noexcept { return setParam(PARAM_SPEED, value); }

	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;

	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;
};



#endif
