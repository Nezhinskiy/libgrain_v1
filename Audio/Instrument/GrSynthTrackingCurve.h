//
//  GrSynthTrackingCurve.h
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#ifndef __GrSynthTrackingCurve_h__
#define __GrSynthTrackingCurve_h__

#include "GrSynthModule.h"
#include "Gr.h"



class GrBezierValueCurve;



class GrSynthTrackingCurve : public GrSynthModule {
    
public:
    
    enum {
        CIN_SCALE = 0,
        COUT
    };
    
    
protected:
    
    // Parameters
    
    GrBezierValueCurve *mBezierValueCurve = nullptr;
    GrRangeRectd mValueCurveViewportRange;
    
    //
    
    static GrSynthConnectorSetupData gConnectorSetupData[];
    static GrParamSetupData gParamSetupData[];
    static GrSynthEditor *gEditor;
    
    
public:
    GrSynthTrackingCurve(GrModularSynth *modularSynth) noexcept;
    virtual ~GrSynthTrackingCurve() noexcept;
    
    virtual const char *className() const noexcept override { return "GrSynthTrackingCurve"; }
    virtual const char *typeName() const noexcept override { return "TrackingCurve"; }
    
    virtual void resetSpecialParams() noexcept override;
    
    
    // Parameter get/set
    
    GrBezierValueCurve *getBezierValueCurve() const noexcept { return mBezierValueCurve; }
    GrRangeRectd getCurveViewportRange() const noexcept { return mValueCurveViewportRange; }
    
    
    void setCurveViewportRange(GrRangeRectd range) noexcept { mValueCurveViewportRange = range; }
    
    
    //
    
    virtual gr_err_t validateSpecific() noexcept override;
    
    virtual void clearConnections() noexcept override;
    virtual bool checkConnections() noexcept override;
    
    virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
    virtual i32_t trim(i32_t length) noexcept override;
    virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;
    
    virtual void saveSpecificData(GrFile *file) override;
    //	virtual void readData(GrFile *file) noexcept override;
    
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
};



#endif
