//
//  GrSynthMixer.h
//  GrLib
//
//  Created by Roald Christesen on 13.08.16.
//

#ifndef __GrSynthMixer_h__
#define __GrSynthMixer_h__

#include "GrSynthModule.h"
#include "Gr.h"
#include "GrSimpleSlider.h"



class GrWave;



class GrSynthMixer : public GrSynthModule {
	
public:
	
	enum {
		MAX_CHANNEL_COUNT = 8
	};

	enum {
		CIN_1 = 0,
		CIN_2,
		CIN_3,
		CIN_4,
		CIN_5,
		CIN_6,
		CIN_7,
		CIN_8,
		COUT,
		
		CIN_FIRST_CHANNEL = CIN_1,
		CIN_LAST_CHANNEL = CIN_8
	};

	enum {
		PARAM_LEVEL_1 = 0,
		PARAM_LEVEL_2,
		PARAM_LEVEL_3,
		PARAM_LEVEL_4,
		PARAM_LEVEL_5,
		PARAM_LEVEL_6,
		PARAM_LEVEL_7,
		PARAM_LEVEL_8,
		PARAM_MUTE_1,
		PARAM_MUTE_2,
		PARAM_MUTE_3,
		PARAM_MUTE_4,
		PARAM_MUTE_5,
		PARAM_MUTE_6,
		PARAM_MUTE_7,
		PARAM_MUTE_8,
	};


protected:
	
	//
	
	i32_t _mChannelCount = MAX_CHANNEL_COUNT;
	r32_t _mChannelWidth = 20.0f;
	u16_t _mConnectedChannelMask = 0x0;		//

	
	GrSimpleSlider mSlider[MAX_CHANNEL_COUNT];

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;


public:
	GrSynthMixer(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthMixer() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthMixer"; }
	virtual const char *typeName() const noexcept override { return "Mixer"; }
	
	
	// Parameter get/set
	
	GrFix getLevel(i32_t channel) const noexcept {
		return isChannel(channel) ? paramFix(PARAM_LEVEL_1 + channel) : GrFix(0);
	}

	bool getMute(i32_t channel) const noexcept {
		return isChannel(channel) ? paramBool(PARAM_MUTE_1 + channel) : false;
	}

	void setLevel(i32_t channel, const GrFix &value) noexcept {
		if (isChannel(channel)) {
			setParam(PARAM_LEVEL_1 + channel, value);
		}
	}

	void setMute(i32_t channel, bool value) noexcept {
		if (isChannel(channel)) {
			setParam(PARAM_MUTE_1 + channel, value);
		}
	}

	r32_t getChannelAmplitude(i32_t channel) const noexcept {
		return getLevel(channel).real32() * 0.01f;
	}

	virtual void updateDimensions() noexcept override;
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;


	virtual bool inputShouldRead(i32_t inputIndex) noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	
	bool isChannel(i32_t channel) const noexcept {
		return channel >= 0 && channel < _mChannelCount;
	}

	bool isChannelConnected(i32_t channel) const noexcept {
		return isChannel(channel) ? getChannelModule(channel) != nullptr : false;
	}

	bool doesChannelRender(i32_t channel) const noexcept;
		
	GrSynthModule *getChannelModule(i32_t channel) const noexcept {
		return isChannel(channel) ? connectedInputModule(CIN_1 + channel) : nullptr;
	}

    GrString getChannelModuleName(i32_t channel) const noexcept;
};



#endif
