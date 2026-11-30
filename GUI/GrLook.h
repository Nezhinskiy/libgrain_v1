//
//  GrLook.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrLook_h__
#define __GrLook_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrRect.h"



class GrRGB;
class GrComponent;
class GrGraphicContext;
class GrSeparator;
class GrLabel;
class GrButton;
class GrIconButton;
class GrCheckBox;
class GrToggle;
class GrPopUpButton;
class GrTransportButton;
class GrStateSymbolButton;
class GrTextField;
class GrKnob;
class GrSlider;
class GrSpatSysControl;
class GrColorWheel;
class GrAudioLocationControl;



class GrLook : public GrOb {

private:
	
	r32_t mAlpha = 0.4f;
	r32_t mInvAlpha = 0.6f;

public:
	GrLook() : GrOb() {}
	virtual ~GrLook() {};

	virtual const char *className() const noexcept { return "GrLook"; }
	
	
	r32_t getAlpha() const noexcept { return mAlpha; }
	r32_t getInvAlpha() const noexcept { return mInvAlpha; }
	
	
	void disableColorMixed(GrRGB &fgColor, const GrRGB &bgColor, const GrRGB &viewColor) const noexcept;
	static void disableColorMixed(GrRGB &fgColor, const GrRGB &bgColor, const GrRGB &viewColor, r32_t mix) noexcept;
	void disableColor(GrRGB &bgColor, const GrRGB &viewColor) const noexcept;
	static void disableColor(GrRGB &bgColor, const GrRGB &viewColor, r32_t mix) noexcept;

	void drawBGRect(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize, r32_t radius) const noexcept;
	void drawBGRect(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize, r32_t radius1, r32_t radius2, r32_t radius3, r32_t radius4) const noexcept;
	void drawBGRoundBar(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize) const noexcept;
	void drawCircleSlider(GrGraphicContext &gc, r32_t offset, r32_t value, const GrVec2d &center, r32_t radius, r32_t trackSize, r32_t startAngle, r32_t angleSpan, const GrRGB &trackColor, const GrRGB &indicatorColor, const GrRGB &handleColor, bool enabled) const noexcept;
	
	virtual void drawComponentBorder(GrGraphicContext &gc, GrComponent *component) const noexcept;

	
	virtual void drawSeparator(GrGraphicContext &gc, GrSeparator *component) const noexcept;
	virtual void drawLabel(GrGraphicContext &gc, GrLabel *component) const noexcept;
	virtual void drawButton(GrGraphicContext &gc, GrButton *component) const noexcept;
	virtual void drawIconButton(GrGraphicContext &gc, GrIconButton *component) const noexcept;
	virtual void drawCheckBox(GrGraphicContext &gc, GrCheckBox *component) const noexcept;
	virtual void drawToggle(GrGraphicContext &gc, GrToggle *component) const noexcept;
	virtual void drawPopUpBezel(GrGraphicContext &gc, GrPopUpButton *component) const noexcept;
	virtual void drawPopUpText(GrGraphicContext &gc, GrPopUpButton *component, const GrRectd &rect, const char *text) const noexcept;
	virtual void drawTransportButton(GrGraphicContext &gc, GrTransportButton *component) const noexcept;
	virtual void drawStateSymbolButton(GrGraphicContext &gc, GrStateSymbolButton *component) const noexcept;
	
	virtual void drawTextFieldBG(GrGraphicContext &gc, GrTextField *component) const noexcept;
	virtual void drawTextFieldSelectionBG(GrGraphicContext &gc, GrTextField *component, r32_t x1, r32_t x2) const noexcept;
	virtual void drawTextFieldCursor(GrGraphicContext &gc, GrTextField *component, r32_t x) const noexcept;

	virtual void drawKnob(GrGraphicContext &gc, GrKnob *component) const noexcept;
	virtual void drawSlider(GrGraphicContext &gc, GrSlider *component) const noexcept;
    virtual void drawSpatSysControl(GrGraphicContext &gc, GrSpatSysControl *component) const noexcept;
	virtual void drawColorWheel(GrGraphicContext &gc, GrColorWheel *component) const noexcept;
	virtual void drawAudioLocationControl(GrGraphicContext &gc, GrAudioLocationControl *component) const noexcept;
};



#endif  /* __GrLook_h__ */
