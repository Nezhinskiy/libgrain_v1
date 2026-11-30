//
//  GrSynthFormantFilter.h
//  GrLib
//
//  Created by Roald Christesen on 21.04.17.
//

#ifndef __GrSynthFormantFilter_h__
#define __GrSynthFormantFilter_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "GrFilterButterworth.h"
#include "GrFilterBandPass.h"
#include "Gr.h"



class GrSynthFormantFilterPart {
	
	friend class GrSynthFormantFilter;

private:
	GrFix mFrequency[5];
	GrFix mLevel[5];
	GrFix mBandwidth[5];

public:
	GrSynthFormantFilterPart() noexcept {
	}
	
	void set(i32_t groupIndex, i32_t soundIndex) noexcept;

	bool isBand(i32_t bandIndex) const noexcept { return bandIndex >= 0 && bandIndex < 5; }
	GrFix getFrequency(i32_t bandIndex) const noexcept { return isBand(bandIndex) ? mFrequency[bandIndex] : 0; }
	GrFix getLevel(i32_t bandIndex) const noexcept { return isBand(bandIndex) ? mLevel[bandIndex] : 0; }
	GrFix getBandwidth(i32_t bandIndex) const noexcept { return isBand(bandIndex) ? mBandwidth[bandIndex] : 0; }

	bool setFrequency(i32_t bandIndex, GrFix value) noexcept {
		if (isBand(bandIndex)) {
			if (value != mFrequency[bandIndex]) {
				mFrequency[bandIndex] = value;
				return true;
			}
		}
		return false;
	}

	bool setLevel(i32_t bandIndex, GrFix value) noexcept {
		if (isBand(bandIndex)) {
			if (value != mLevel[bandIndex]) {
				mLevel[bandIndex] = value;
				return true;
			}
		}
		return false;
	}

	bool setBandwidth(i32_t bandIndex, GrFix value) noexcept {
		if (isBand(bandIndex)) {
			if (value != mBandwidth[bandIndex]) {
				mBandwidth[bandIndex] = value;
				return true;
			}
		}
		return false;
	}
};



class GrSynthFormantFilter : public GrSynthModule {
	
public:
	
	enum {
		CIN_AUDIO = 0,
		CIN_FORMANT,
		CIN_SHIFT_FREQ,
		CIN_SCALE_BANDWIDTH,
		
		FREQ_BAND_COUNT = 5,
	};
	
	enum {
		PART_COUNT = 4,

		PRESET_GROUP_COUNT = 6,
		PRESET_SOUND_COUNT = 9,
		PRESET_COUNT = PRESET_GROUP_COUNT * PRESET_SOUND_COUNT
	};
	
	enum {
		SOUND_A = 0,
		SOUND_E,
		SOUND_I,
		SOUND_O,
		SOUND_U,
		SOUND_Ä,
		SOUND_Ö,
		SOUND_Ü,
		SOUND_Å,
	};


protected:
	// Parameters
	
	i32_t mBandCount = 3;
	i32_t mPartIndex = 0;
	GrSynthFormantFilterPart mParts[PART_COUNT];
	
	//
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	

	//
	
	r32_t _mMinFreq[PART_COUNT][FREQ_BAND_COUNT];
	r32_t _mMaxFreq[PART_COUNT][FREQ_BAND_COUNT];
	r32_t _mLevel[PART_COUNT][FREQ_BAND_COUNT];

	GrFilterButterworth *_mFilters[FREQ_BAND_COUNT] = { nullptr };

	
public:
	GrSynthFormantFilter(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthFormantFilter() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthFormantFilter"; }
	virtual const char *typeName() const noexcept override { return "FormantFilter"; }


	// Parameter get/set

	i32_t getBandCount() const noexcept { return mBandCount; }
	void setBandCount(i32_t value) noexcept { mBandCount = value; }

	i32_t getPartIndex() const noexcept { return mPartIndex; }
	void setPartIndex(i32_t value) noexcept { mPartIndex = value; }
	
	GrSynthFormantFilterPart *getPart(i32_t index) noexcept {
		return index >= 0 && index < PART_COUNT ? &mParts[index] : nullptr;
	}

	
	//
	
	static const char *getPresetGroupName(i32_t index) noexcept;
	static const char *getPresetSoundName(i32_t index) noexcept;

	
	//
	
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
