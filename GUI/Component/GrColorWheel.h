//
//  GrColorWheel.h
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#ifndef __GrColorWheel_h__
#define __GrColorWheel_h__

#include "GrView.h"
#include "GrHSV.h"
#include "GrFixVec3.h"



class GrColorWell;
class GrSlider;
class GrTextField;
class GrGraphicContext;


class GrColorWheel : public GrComponent {
	
public:
	enum {
		MOUSE_MODE_NONE,
		MOUSE_MODE_VALUE,
		MOUSE_MODE_HUE_SATURATION
	};

	enum {
		CONTROL_TAG_HUE_TEXTFIELD,
		CONTROL_TAG_SATURATION_TEXTFIELD,
		CONTROL_TAG_VALUE_TEXTFIELD,
		CONTROL_TAG_HUE_SLIDER,
		CONTROL_TAG_SATURATION_SLIDER,
		CONTROL_TAG_VALUE_SLIDER
	};

	
protected:
	r32_t mTrackSize = 6;
	r32_t mSpacerSize = 6;
	r32_t mHueSize = 12;
	r32_t mInnerSpacing = 2;
	r32_t mValueSliderOffsetAngle = 20;

	GrFixVec3 mColor;
	GrFixVec3 mDefaultColor;

	GrSlider *mHueSlider = nullptr;
	GrSlider *mSaturationSlider = nullptr;
	GrSlider *mValueSlider = nullptr;
	GrTextField *mHueTextField = nullptr;
	GrTextField *mSaturationTextField = nullptr;
	GrTextField *mValueTextField = nullptr;
	GrColorWell *mColorWell = nullptr;


	// Computed properties

	GrVec2d mCenter;
	r32_t mTrackOuterRadius;
	r32_t mTrackInnerRadius;
	r32_t mHueOuterRadius;
	r32_t mHueInnerRadius;
	r32_t mInnerRadius;

	GrRectd mTrackRect;
	GrRectd mHueRect;
	GrRectd mInnerRect;
	
	//

	GrVec2f mRememberedColorPos;
	

	GrFixVec3 mMouseDownColor;
	GrFixVec3 mCurrentColor;

	
public:
	GrColorWheel(const GrRectd &rect) noexcept;
	virtual ~GrColorWheel() noexcept;

	virtual const char *className() const noexcept override { return "GrColorWheel"; }

	
	static GrColorWheel *add(GrView *view, const GrRectd &rect);

	
	virtual GrVec2d center() const noexcept override { return mCenter; }
	
	virtual GrRGB color() const noexcept override {
		GrHSV hsv;
		mColor.hsv(hsv);
		return GrRGB(hsv);
	}

	virtual void setColor(GrRGB &color) noexcept {
		GrHSV hsv(color);
		mColor.setHSV(hsv);
		updateRepresentations();
		needsDisplay();
	}
	
	GrHSV hsvColor() const noexcept {
		GrHSV hsv;
		mColor.hsv(hsv);
		return hsv;
	}
	
	GrVec2f colorPos() const noexcept;
	r32_t hueAngle(const GrVec2f &pos) const noexcept;
	r32_t valueAngle(const GrVec2f &pos) const noexcept;
	r32_t distance(const GrVec2f &pos) const noexcept;
	
	r32_t trackStartAngle() const noexcept { return 90.0f + mValueSliderOffsetAngle; }
	r32_t trackAngleSpan() const noexcept { return 360.0f - mValueSliderOffsetAngle * 2; }
	r32_t trackValue() const noexcept { return mColor.zReal32(); }
	r32_t trackSize() const noexcept { return mTrackSize; }
	r32_t trackOuterRadius() const noexcept { return mTrackOuterRadius; }
	r32_t trackInnerRadius() const noexcept { return mTrackInnerRadius; }
	r32_t hueOuterRadius() const noexcept { return mHueOuterRadius; }
	r32_t hueInnerRadius() const noexcept { return mHueInnerRadius; }
	r32_t innerRadius() const noexcept { return mInnerRadius; }

	virtual bool setEnabled(bool enabled) noexcept override ;

	void setTrackSize(r32_t trackSize) noexcept { mTrackSize = trackSize; needsDisplay(); }
	void setSpacerSize(r32_t spacerSize) noexcept { mSpacerSize = spacerSize; needsDisplay(); }
	void setHueSize(r32_t hueSize) noexcept { mHueSize = hueSize; needsDisplay(); }
	void setInnerSpace(r32_t innerSpace) noexcept { mInnerSpacing = innerSpace; needsDisplay(); }
	
	void setColorPos(const GrVec2f &pos) noexcept;

	void setHueTextField(GrTextField *textField) noexcept;
	void setSaturationTextField(GrTextField *textField) noexcept;
	void setValueTextField(GrTextField *textField) noexcept;
	void setHueSlider(GrSlider *slider) noexcept;
	void setSaturationSlider(GrSlider *slider) noexcept;
	void setValueSlider(GrSlider *slider) noexcept;
	void setColorWell(GrColorWell *colorWell) noexcept override;
	
	virtual void setByComponent(GrComponent *component) noexcept override;
	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void drawHueRing(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	virtual void drawCrossLine(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;


	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;

	virtual void handleRightMouseDown(const GrEvent &event) noexcept override {}
	virtual void handleRightMouseDrag(const GrEvent &event) noexcept override {}
	virtual void handleRightMouseUp(const GrEvent &event) noexcept override {}
	
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleMagnification(const GrEvent &event) noexcept override;
	virtual void handleRotation(const GrEvent &event) noexcept override;

	
	bool _mousePointerAction(const GrEvent &event) noexcept;
	void _checkModified() noexcept;
	void _updateDimensions() noexcept;

	virtual void updateRepresentations() noexcept override;
};



#endif  /* __GrColorWheel_h__ */
