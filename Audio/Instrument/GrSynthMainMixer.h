//
//  GrSynthMainMixer.h
//  GrLib
//
//  Created by Roald Christesen on 01.08.17.
//

//	TODO:
//  Elevation per channel
//  Distance per channel
//  Delay per channel
//  Direct out per channel
//  Modulation input connectors
//  Effect Sends?
//  Main effects?

#ifndef __GrSynthMainMixer_h__
#define __GrSynthMainMixer_h__

#include "Gr.h"
#include "GrSynthModule.h"
#include "GrFix.h"
#include "GrAudio.h"
#include "GrSimpleSlider.h"



class GrSynthMainMixer : public GrSynthModule {
	
public:
	
	enum {
		MAX_CHANNEL_COUNT = 8,
		SPATIAL_COUNT = 2
	};

	enum {
		CIN_CH1 = 0,
		CIN_CH2,
		CIN_CH3,
		CIN_CH4,
		CIN_CH5,
		CIN_CH6,
		CIN_CH7,
		CIN_CH8,
		CONNECTOR_SIGNAL    // TODO:!!!!, RAUS!?!?
	};

	enum {
		PARAM_LEVEL1 = 0, PARAM_LEVEL2, PARAM_LEVEL3, PARAM_LEVEL4, PARAM_LEVEL5, PARAM_LEVEL6, PARAM_LEVEL7, PARAM_LEVEL8,
        PARAM_PAN1, PARAM_PAN2, PARAM_PAN3, PARAM_PAN4, PARAM_PAN5, PARAM_PAN6, PARAM_PAN7, PARAM_PAN8,
        PARAM_SPAT_DISTANCE1, PARAM_SPAT_DISTANCE2, PARAM_SPAT_DISTANCE3, PARAM_SPAT_DISTANCE4, PARAM_SPAT_DISTANCE5, PARAM_SPAT_DISTANCE6, PARAM_SPAT_DISTANCE7, PARAM_SPAT_DISTANCE8,
        PARAM_SPAT_ELEVATION1, PARAM_SPAT_ELEVATION2, PARAM_SPAT_ELEVATION3, PARAM_SPAT_ELEVATION4, PARAM_SPAT_ELEVATION5, PARAM_SPAT_ELEVATION6, PARAM_SPAT_ELEVATION7, PARAM_SPAT_ELEVATION8,
        PARAM_MUTE1, PARAM_MUTE2, PARAM_MUTE3, PARAM_MUTE4, PARAM_MUTE5, PARAM_MUTE6, PARAM_MUTE7, PARAM_MUTE8,
        PARAM_SOLO1, PARAM_SOLO2, PARAM_SOLO3, PARAM_SOLO4, PARAM_SOLO5, PARAM_SOLO6, PARAM_SOLO7, PARAM_SOLO8
	};

	enum {
		SPATIAL_MODE_OFF = 0,
		SPATIAL_MODE_ROTATE,
		SPATIAL_MODE_PAN,
		SPATIAL_MODE_MOVE_FRONT_BACK,
		SPATIAL_MODE_MOVE_LEFT_RIGHT,
		SPATIAL_MODE_MOVE_DIAGONAL,
		SPATIAL_MODE_COUNT
	};

protected:
	
	// Parameters
	
    i32_t mSpatialIndex[MAX_CHANNEL_COUNT] = { 0 };
    i32_t mSpatialMode[SPATIAL_COUNT] = { 0 };
	GrFix mSpatialSpeed[SPATIAL_COUNT];
	GrFix mSpatialAmount[SPATIAL_COUNT];
	GrFix mSpatialRandom[SPATIAL_COUNT];
    bool mSpatialRestart[SPATIAL_COUNT] = { false };


	//

	i32_t _mChannelCount = MAX_CHANNEL_COUNT;
	r32_t _mChannelWidth = 20.0f;
	u16_t _mConnectedChannelMask = 0x0;		//


	GrSimpleSlider mSlider[MAX_CHANNEL_COUNT];

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	

public:
	GrSynthMainMixer(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthMainMixer() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthMainMixer"; }
	virtual const char *typeName() const noexcept override { return "MainMixer"; }

    
    static GrParamSetupData *paramSetupDataById(i32_t id) {
        return GrParamSetupData::paramSetupByUid(gParamSetupData, id);
    }

    
	// Parameter getters

    GrFix level(i32_t channel) const noexcept {
        return isChannel(channel) ? paramFix(PARAM_LEVEL1 + channel) : 0;
	}

    GrFix pan(i32_t channel) const noexcept {
        return isChannel(channel) ? paramFix(PARAM_PAN1 + channel) : 0;
    }

    bool mute(i32_t channel) const noexcept {
        return isChannel(channel) ? paramFix(PARAM_MUTE1 + channel).boolean() : 0;
    }

    bool solo(i32_t channel) const noexcept {
        return isChannel(channel) ? paramFix(PARAM_SOLO1 + channel).boolean() : 0;
    }

    bool isInSoloState() const noexcept {
        for (i32_t i = 0; i < MAX_CHANNEL_COUNT; i++) {
            if (paramFix(PARAM_SOLO1 + i).boolean())
                return true;
        }
        return false;
    }

    // TODO: Rename get...
    i32_t getSpatialIndex(i32_t channel) const noexcept { return isChannel(channel) ? mSpatialIndex[channel] : 0; }
    i32_t getSpatialMode(i32_t index) const noexcept { return isSpatialIndex(index) ? mSpatialMode[index] : SPATIAL_MODE_OFF; }
	GrFix getSpatialSpeed(i32_t index) const noexcept { return isSpatialIndex(index) ? mSpatialSpeed[index] : 0; }
	GrFix getSpatialAmount(i32_t index) const noexcept { return isSpatialIndex(index) ? mSpatialAmount[index] : 0; }
	GrFix getSpatialRandom(i32_t index) const noexcept { return isSpatialIndex(index) ? mSpatialRandom[index] : 0; }
	bool getSpatialRestart(i32_t index) const noexcept { return isSpatialIndex(index) ? mSpatialRestart[index] : false; }


	// Parameter setters

	bool setLevel(i32_t channel, GrFix &value) noexcept {
        if (isChannel(channel)) {
            return setParam(PARAM_LEVEL1 + channel, value);
        }
		return false;
	}

    bool setPan(i32_t channel, GrFix value) noexcept {
		if (isChannel(channel)) {
			value.setPrecision(2);
            return setParam(PARAM_PAN1 + channel, value);
		}
        return false;
	}

    bool setCenter(i32_t channel, GrFix value) noexcept {
        if (isChannel(channel)) {
            value.setPrecision(2);
            return setParam(PARAM_SPAT_DISTANCE1 + channel, value);
        }
        return false;
    }

    bool setMute(i32_t channel, bool value) noexcept {
        if (isChannel(channel)) {
            return setParam(PARAM_MUTE1 + channel, value);
        }
        return false;
	}

    bool setSolo(i32_t channel, bool value) noexcept {
        if (isChannel(channel)) {
            return setParam(PARAM_SOLO1 + channel, value);
        }
        return false;
    }

    void setSpatialIndex(i32_t channel, i32_t value) noexcept {
		if (isChannel(channel))
			setInt32(mSpatialIndex[channel], value);
	}
	
	void setSpatialMode(i32_t index, i32_t value) noexcept {
		if (isSpatialIndex(index))
			setInt32(mSpatialMode[index], value);
	}
	
	void setSpatialSpeed(i32_t index, GrFix value) noexcept {
		if (isSpatialIndex(index)) {
			value.setPrecision(2);
			setFix(mSpatialSpeed[index], value);
		}
	}
	
	void setSpatialAmount(i32_t index, GrFix value) noexcept {
		if (isSpatialIndex(index)) {
			value.setPrecision(2);
			setFix(mSpatialAmount[index], value);
		}
	}
	
	void setSpatialRandom(i32_t index, GrFix value) noexcept {
		if (isSpatialIndex(index)) {
			value.setPrecision(2);
			setFix(mSpatialRandom[index], value);
		}
	}

	void setSpatialRestart(i32_t index, bool value) noexcept {
		if (isSpatialIndex(index))
			setBool(mSpatialRestart[index], value);
	}

	
	
	r32_t getChannelAmplitude(i32_t channel) noexcept {

		return GrAudio::amplitudeFromLevel(level(channel).real32() * 0.01f);
	}
	

	virtual void updateDimensions() noexcept override;
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
    virtual bool inputShouldRead(i32_t inputIndex) noexcept;


	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	
	virtual bool isMainMixer() const noexcept override { return true; }

	
	bool isChannel(i32_t channel) const noexcept { return channel >= 0 && channel < _mChannelCount; }
	bool isChannelConnected(i32_t channel) const noexcept;
		
	bool isSpatialIndex(i32_t index) const noexcept { return index >= 0 && index < SPATIAL_COUNT; }


	bool doesChannelRender(i32_t channel) const noexcept;
    bool isChannelEnabled(i32_t channel) const noexcept;

	GrSynthModule *getChannelModule(i32_t channel) const noexcept;
    GrString getChannelModuleName(i32_t channel) const noexcept;

		
	void mixChannel(const GrMusicRenderNote *renderNote, i32_t channel);
};



#endif
