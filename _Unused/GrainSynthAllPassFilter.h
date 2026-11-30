//
//  GrainSynthAllPassFilter.h
//  Grain
//
//  Created by Roald Christesen on 11.09.17.
//  Copyright (c) 2016 Roald Christesen. All rights reserved.
//

#ifndef __GrainSynthAllPassFilter_h__
#define __GrainSynthAllPassFilter_h__



#include "GrainSynthModule.h"
#include "Grain.h"



class GrainAllPassFilter;



class GrainSynthAllPassFilter : public GrainSynthModule {
	
	friend class GrainSynthAllPassFilterEditor;

public:
	enum {
		CONNECTOR_IN = 0,
		CONNECTOR_OUT,
		CONNECTOR_COUNT,
	};
	

protected:

	// Parameters

	GrainFix ivFreq;
	GrainFix ivFeedBackAmount;
	bool ivFeedBackPhaseInverted;
	int32_t ivStageCount;
	GrainFix ivDrive;


	// Render values
	
	GrainAllPassFilter *ivFilter = nullptr;
	

	// Pointers to connected modules

	GrainSynthModule *_inS = nullptr;
	
	static GrainSynthConnectorSetUpData gConnectorSetUpData[CONNECTOR_COUNT];
	static GrainSynthEditor *gEditor;
	

public:
	GrainSynthAllPassFilter(GrainAudioModularSynth *modularSynth) noexcept;
	virtual ~GrainSynthAllPassFilter() noexcept;

	virtual const char *getClassName() const noexcept override { return "GrainSynthAllPassFilter"; }
	virtual GrainClassID getClassID() const noexcept override { return GrainClassID::GrainSynthAllPassFilter; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept override;
	
	virtual const char *getTypeName() const noexcept override { return "AllPass Filter"; }

	virtual void setDefault() noexcept override {
		
		ivFreq = 8000;
		ivFeedBackAmount = 0;
		ivFeedBackPhaseInverted = false;
		ivStageCount = 2
		ivDrive = 0;
	}
	
	
	// Parameter get/set
	
	GrainFix getFreq() const noexcept { return ivFreq; }
	GrainFix getFeedBackAmount() const noexcept { return ivFeedBackAmount; }
	bool getFeedBackPhaseInverted() const noexcept { return ivFeedBackPhaseInverted; }
	int32_t getStageCount() const noexcept { return ivStageCount; }
	GrainFix getDrive() const noexcept { return ivDrive; }

	void setFreq(GrainFix value) noexcept { setFix(&ivFreq, value); }
	void setFeedBackAmount(GrainFix value) noexcept { setFix(&ivFeedBackAmount, value); }
	void setFeedBackPhaseInverted(bool value) noexcept { setBool(&ivFeedBackPhaseInverted, value); }
	void setStageCount(int32_t value) noexcept { setInt32(&ivStageCount, value); }
	void setDrive(GrainFix value) noexcept { setFix(&ivDrive, value); }


	//
	
	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrainMusicRenderNote *renderNote, int32_t length) noexcept override;
	virtual void initRenderValues(const GrainMusicRenderNote *renderNote) noexcept override;
	virtual int32_t trim(int32_t length) noexcept override;

	virtual bool render(const GrainMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrainDataFile *dataFile) override;
	virtual void readSpecificDataLine(GrainDataFile *dataFile) override;

	void _setFilterByLerp(real32_t t) noexcept;

	
	virtual GrainView *getEditorView() const noexcept override;
};



#endif
