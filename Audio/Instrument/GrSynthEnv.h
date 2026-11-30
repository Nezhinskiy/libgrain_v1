//
//  GrSynthEnv.h
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

#ifndef __GrSynthEnv_h__
#define __GrSynthEnv_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "GrBezier.h"
#include "GrMusicRenderNote.h"
#include "Gr.h"
#include "GrViewport.h"



class GrSynthEnv : public GrSynthModule {
	
public:
	
	enum {
		ERR_INVALID = Gr::ERR_SPECIFIC,
		ERR_NO_BEZIER_CURVE
	};

	enum {
		CIN_SPEED = 0,
		CIN_AMOUNT,
		COUT
	};

	enum {
		PARAM_ATTACK = 0,
		PARAM_ATTACK_SECONDS,
		PARAM_DECAY,
		PARAM_DECAY_SECONDS,
		PARAM_RELEASE,
		PARAM_RELEASE_SECONDS,
		PARAM_ONE_SHOT
	};

	enum class State {
		Attack = 0,
		Decay,
		Sustain,
		Release,
		Terminated
	};
	

protected:
	
	// Parameters

	GrBezierValueCurve *mBezierValueCurve = nullptr;
	GrRangeRectd mValueCurveViewportRange;


	//
	
	State mState = State::Attack;
	i32_t mCountDown = 0;
	r32_t mCurrentValue = 0;

	i32_t mAttackLength = 0;			// Attack length in samples
	i32_t mDecayLength = 0;				// Decay length in samples
	i32_t mReleaseLength = 0;			// Release length in samples
	
	r64_t mReleaseCoef = 0.0;
	r32_t mReleaseStartValue = 0.0f;
	r64_t mReleaseValue = 0.0;

	i32_t mLUTSize = 8192;
	r64_t mLUTPos = 0;					// LUT read pos
	r64_t mLUTStep = 0;					// LUT read step
	

	i64_t mBezierModificationCount = -1;
	GrLUT1 *mAttackLUT = nullptr;
	GrLUT1 *mDecayLUT = nullptr;
	
	
	// Render variables
	
	r32_t _rAttack;
	r32_t _rDecay;
	r32_t _rRelease;
	bool _rOneShot;

	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthEnv(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthEnv() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthEnv"; }
	virtual const char *typeName() const noexcept override { return "Env"; }
	
	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }

	GrBezierValueCurve *getBezierValueCurve() const noexcept { return mBezierValueCurve; }

	
	// Parameter getters

	GrRangeRectd getCurveViewportRange() const noexcept { return mValueCurveViewportRange; }
	GrFix getAttack() const noexcept { return paramFix(PARAM_ATTACK); }
	GrFix getAttackSeconds() const noexcept { return paramFix(PARAM_ATTACK_SECONDS); }
	GrFix getDecay() const noexcept { return paramFix(PARAM_DECAY); }
	GrFix getDecaySeconds() const noexcept { return paramFix(PARAM_DECAY_SECONDS); }
	GrFix getRelease() const noexcept { return paramFix(PARAM_RELEASE); }
	GrFix getReleaseSeconds() const noexcept { return paramFix(PARAM_RELEASE_SECONDS); }
	bool getOneShot() noexcept { return paramBool(PARAM_ONE_SHOT); }
	

	// Parameter setters

	void setCurveViewportRange(const GrRangeRectd &range) noexcept { mValueCurveViewportRange = range; }
	void setAttack(GrFix &value) noexcept { setParam(PARAM_ATTACK, value); }
	void setAttackSeconds(GrFix &value) noexcept { setParam(PARAM_ATTACK_SECONDS, value); }
	void setDecay(GrFix &value) noexcept { setParam(PARAM_DECAY, value); }
	void setDecaySeconds(GrFix &value) noexcept { setParam(PARAM_DECAY_SECONDS, value); }
	void setRelease(GrFix &value) noexcept { setParam(PARAM_RELEASE, value); }
	void setReleaseSeconds(GrFix &value) noexcept { setParam(PARAM_RELEASE_SECONDS, value); }
	bool setOneShot(bool value) noexcept { return setParam(PARAM_ONE_SHOT, value); }


	
	//

	virtual void resetSpecialParams() noexcept override;
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

//  virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
//  virtual gr_err_t fileReaderSetCustomValue(GrFileReader *reader) noexcept override;

	//
	

	void setDecayBeginIndex(i32_t index) noexcept;
	
	void addPoint(r32_t x, r32_t y, r32_t leftAngle, r32_t leftDistance, r32_t rightAngle, r32_t rightDistance, GrBezier::PointType pointType, GrBezierValueCurvePoint::Status status) noexcept;
	
	bool process() noexcept;
	
	void _setLUTAccess(i32_t length) noexcept;
};



#endif
