//
//  GrSpatSysControl.h
//  GrLib
//
//  Created by Roald Christesen on 02.09.2023.
//

#ifndef __GrSpatSysControl_h__
#define __GrSpatSysControl_h__

#include "GrValueComponent.h"
#include "GrFix.h"
#include "GrVec2.h"



class GrSpatSysControl : public GrValueComponent {
	
public:
    enum Mode {
        Distance = 0,
        Elevation
    };

protected:
	GrRectd mActiveRect;
    Mode mMode = Mode::Distance;
    
		
public:
    GrSpatSysControl(const GrRectd &rect, i32_t tag) noexcept;
	virtual ~GrSpatSysControl() noexcept;
	
	virtual const char *className() const noexcept override { return "GrSpatSysControl"; }

	
	static GrSpatSysControl *add(GrView *view, const GrRectd &rect, i32_t tag = 0);
    static GrSpatSysControl *add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr);
    static GrSpatSysControl *add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr);

    Mode mode() const noexcept { return mMode; }
    void setMode(Mode mode) noexcept { mMode = mode; }

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;

	virtual bool hit(const GrEvent &event) noexcept override;
	virtual void geometryChanged() noexcept override;
	
	GrRectd activeRect() const noexcept { return mActiveRect; }

	bool setValueByPos(const GrVec2d &pos) noexcept;
};



#endif  /* __GrSpatSysControl_h__ */
