//
//  GrSynthConvolver.h
//  GrLib
//
//  Created by Roald Christesen on 16.04.17.
//

#ifndef __GrSynthConvolver_h__
#define __GrSynthConvolver_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "GrRangeRect.h"
#include "Gr.h"



class GrSynthConvolver : public GrSynthModule {
	
public:
	
	enum {
		CIN_AUDIO = 0,
		CIN_LINK,
		COUT_LINK,
		COUT
	};
	
	enum {
		PARAM_CHANNEL = 0,
		PARAM_MIX,
		PARAM_LEVEL
	};

protected:

	// Parameters
	
	GrString mPath;
	GrSignal *mIRBuffer = nullptr;
	GrRangeRectd mIRViewportRange;

	//

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	
	
public:
	GrSynthConvolver(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthConvolver() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthConvolver"; }
	virtual const char *typeName() const noexcept override { return "Convolver"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }

	
	// Parameter getters

	GrSignal *getIRBuffer() const noexcept { return mIRBuffer; }
	GrSignal *getUsedIRBuffer() noexcept { return getUsedConvolver()->getIRBuffer(); }
	i32_t getUsedIRSampleCount() noexcept {
		GrSignal *irBuffer = getUsedIRBuffer();
		return irBuffer ? irBuffer->length() : 0;
	}

	GrRangeRectd getIRViewportRange() const noexcept { return mIRViewportRange; }

	i32_t getChannel() const noexcept { return paramInt(PARAM_CHANNEL); }
	GrFix getMix() const noexcept { return paramFix(PARAM_MIX); }
	GrFix getLevel() const noexcept { return paramFix(PARAM_LEVEL); }

	
	// Parameter setters

	void setIRViewportRange(GrRangeRectd range) noexcept { mIRViewportRange = range; }

	bool setChannel(i32_t value) noexcept { return setParam(PARAM_CHANNEL, value); }
	bool setMix(GrFix &value) noexcept { return setParam(PARAM_MIX, value); }
	bool setLevel(GrFix &value) noexcept { return setParam(PARAM_LEVEL, value); }


	//
	
	i32_t getChannelCount() noexcept;
	void validateChannel() noexcept;

	GrSynthConvolver *getLinkedConvolver() noexcept;
	GrSynthConvolver *getUsedConvolver() noexcept;

	void loadImpulseResponseFromFile(const GrString &filePath) noexcept;

	
	//
	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
		
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;
		
	virtual void saveSpecificData(GrFile *file) override;

    virtual gr_err_t fileReaderSetCustomValue(GrFileReader *reader) noexcept override;

    
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;

	virtual void emptyingEditor() const noexcept override;
};



#endif
