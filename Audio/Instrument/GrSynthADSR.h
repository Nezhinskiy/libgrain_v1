//
//  GrSynthADSR.h
//  GrLib
//
//  Created by Roald Christesen on 17.09.16.
//

#ifndef __GrSynthADSR_h__
#define __GrSynthADSR_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "GrADSR.h"
#include "Gr.h"
#include "GrFix.h"



class GrFilterLP;
class GrKnob;
class GrTextField;

class GrSynthADSREditor;



class GrSynthADSR : public GrSynthModule {

public:

	enum {
		CIN_SPEED = 0,
		CIN_AMOUNT,
		COUT
	};
	
	enum {
		PARAM_DELAY_SWITCH = 0,
		PARAM_DELAY,
		PARAM_DELAY_SECONDS,
		PARAM_ATTACK,
		PARAM_ATTACK_SECONDS,
		PARAM_HOLD_SWITCH,
		PARAM_HOLD,
		PARAM_HOLD_SECONDS,
		PARAM_DECAY,
		PARAM_DECAY_SECONDS,
		PARAM_SUSTAIN_SWITCH,
		PARAM_SUSTAIN_LEVEL,
		PARAM_RELEASE_SWITCH,
		PARAM_RELEASE,
		PARAM_RELEASE_SECONDS,
		PARAM_FADE_IN,
		PARAM_FADE_OUT,
		PARAM_ONE_SHOT,
		PARAM_AUTO_LENGTH,
		PARAM_ATTACK_EXPONENT,
		PARAM_ATTACK_CONVEX
	};


protected:

	GrADSR mADSR;


	// Pointers to connected modules
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthADSR(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthADSR() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthADSR"; }
	virtual const char *typeName() const noexcept override { return "ADSR"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters

	bool getDelaySwitch() noexcept { return paramBool(PARAM_DELAY_SWITCH); }
	GrFix getDelay() noexcept { return paramFix(PARAM_DELAY); }
	GrFix getDelaySeconds() noexcept { return paramFix(PARAM_DELAY_SECONDS); }
	GrFix getAttack() noexcept { return paramFix(PARAM_ATTACK); }
	GrFix getAttackSeconds() noexcept { return paramFix(PARAM_ATTACK_SECONDS); }
	bool getHoldSwitch() noexcept { return paramBool(PARAM_HOLD_SWITCH); }
	GrFix getHold() noexcept { return paramFix(PARAM_HOLD); }
	GrFix getHoldSeconds() noexcept { return paramFix(PARAM_HOLD_SECONDS); }
	GrFix getDecay() noexcept { return paramFix(PARAM_DECAY); }
	GrFix getDecaySeconds() noexcept { return paramFix(PARAM_DECAY_SECONDS); }
	bool getSustainSwitch() noexcept { return paramBool(PARAM_SUSTAIN_SWITCH); }
	GrFix getSustainLevel() noexcept { return paramFix(PARAM_SUSTAIN_LEVEL); }
	bool getReleaseSwitch() noexcept { return paramBool(PARAM_RELEASE_SWITCH); }
	GrFix getRelease() noexcept { return paramFix(PARAM_RELEASE); }
	GrFix getReleaseSeconds() noexcept { return paramFix(PARAM_RELEASE_SECONDS); }
	GrFix getFadeIn() noexcept { return paramFix(PARAM_FADE_IN); }
	GrFix getFadeOut() noexcept { return paramFix(PARAM_FADE_OUT); }
	bool getOneShot() noexcept { return paramBool(PARAM_ONE_SHOT); }
	bool getAutoLength() noexcept { return paramBool(PARAM_AUTO_LENGTH); }
	GrFix getAttackExponent() noexcept { return paramFix(PARAM_ATTACK_EXPONENT); }
	bool getAttackConvex() noexcept { return paramBool(PARAM_ATTACK_CONVEX); }

	
	// Parameter setters

	bool setDelaySwitch(bool value) noexcept { return setParam(PARAM_DELAY_SWITCH, value); }
	bool setDelay(GrFix &value) noexcept { return setParam(PARAM_DELAY, value); }
	bool setDelaySeconds(GrFix &value) noexcept { return setParam(PARAM_DELAY_SECONDS, value); }
	bool setAttack(GrFix &value) noexcept { return setParam(PARAM_ATTACK, value); }
	bool setAttackSeconds(GrFix &value) noexcept { return setParam(PARAM_ATTACK_SECONDS, value); }
	bool setHoldSwitch(bool value) noexcept { return setParam(PARAM_HOLD_SWITCH, value); }
	bool setHold(GrFix &value) noexcept { return setParam(PARAM_HOLD, value); }
	bool setHoldSeconds(GrFix &value) noexcept { return setParam(PARAM_HOLD_SECONDS, value); }
	bool setDecay(GrFix &value) noexcept { return setParam(PARAM_DECAY, value); }
	bool setDecaySeconds(GrFix &value) noexcept { return setParam(PARAM_DECAY_SECONDS, value); }
	bool setSustainSwitch(bool value) noexcept { return setParam(PARAM_SUSTAIN_SWITCH, value); }
	bool setSustainLevel(GrFix &value) noexcept { return setParam(PARAM_SUSTAIN_LEVEL, value); }
	bool setReleaseSwitch(bool value) noexcept { return setParam(PARAM_RELEASE_SWITCH, value); }
	bool setRelease(GrFix &value) noexcept { return setParam(PARAM_RELEASE, value); }
	bool setReleaseSeconds(GrFix &value) noexcept { return setParam(PARAM_RELEASE_SECONDS, value); }
	bool setFadeIn(GrFix &value) noexcept { return setParam(PARAM_FADE_IN, value); }
	bool setFadeOut(GrFix &value) noexcept { return setParam(PARAM_FADE_OUT, value); }
	bool setOneShot(bool value) noexcept { return setParam(PARAM_ONE_SHOT, value); }
	bool setAutoLength(bool &value) noexcept { return setParam(PARAM_AUTO_LENGTH, value); }
	bool setAttackExponent(GrFix &value) noexcept { return setParam(PARAM_ATTACK_EXPONENT, value); }
	bool setAttackConvex(bool &value) noexcept { return setParam(PARAM_ATTACK_CONVEX, value); }
	
	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	
	void adsrChanged() noexcept;
	GrADSR *getADSRPtr() noexcept { return &mADSR; }
};



#endif
