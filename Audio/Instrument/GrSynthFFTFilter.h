//
//  GrSynthFFTFilter.h
//  GrLib
//
//  Created by Roald Christesen on 04.09.16.
//

#ifndef __GrSynthFFTFilter_h__
#define __GrSynthFFTFilter_h__

#include "GrSynthModule.h"
#include "Gr.h"



class GrBezierValueCurve;
class GrPartials;



class GrSynthFFTFilter : public GrSynthModule {
	

public:
	
	enum {
		CIN_AUDIO = 0,
		CIN_SHIFT_MOD,
		COUT
	};

	enum {
		PARAM_BASE_PITCH = 0,
		PARAM_TRACKING,
		PARAM_SHIFT_MOD
	};

	
protected:
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;


	// Parameters
	
	GrBezierValueCurve *mBezierValueCurve = nullptr;
	GrRangeRectd mValueCurveViewportRange;
	

	//
	
	GrPartials *mPartials = nullptr;
		

public:
	GrSynthFFTFilter(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthFFTFilter() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthFFTFilter"; }
	virtual const char *typeName() const noexcept override { return "FFTFilter"; }
	

	// Parameter getters
	
	GrFix getBasePitch() const noexcept { return paramFix(PARAM_BASE_PITCH); }
	GrFix getTracking() const noexcept { return paramFix(PARAM_TRACKING); }
	GrFix getShiftMod() const noexcept { return paramFix(PARAM_SHIFT_MOD); }
	GrBezierValueCurve *getBezierValueCurve() const noexcept { return mBezierValueCurve; }
	GrRangeRectd getCurveViewportRange() const noexcept { return mValueCurveViewportRange; }

	bool setBasePitch(GrFix &value) noexcept { return setParam(PARAM_BASE_PITCH, value); }
	bool setTracking(GrFix &value) noexcept { return setParam(PARAM_TRACKING, value); }
	bool setShifthMod(GrFix &value) noexcept { return setParam(PARAM_SHIFT_MOD, value); }
	void setCurveViewportRange(GrRangeRectd range) noexcept { mValueCurveViewportRange = range; }

	
	//
	
	virtual void resetSpecialParams() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;

	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
    
//  virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
//  virtual gr_err_t fileReaderSetCustomValue(GrFileReader *reader) noexcept override;
};



#endif
