//
//  GrSlider.h
//  GrLib
//
//  Created by Roald Christesen on 25.04.14.
//

#ifndef __GrSlider_h__
#define __GrSlider_h__

#include "GrValueComponent.h"
#include "GrRect.h"



class GrSlider : public GrValueComponent {

public:
	enum class SliderType {
		Normal = 0,
		Kelvin,
		Hue
	};

	enum class HandleType {
		Standard = 0,
		ColorCircle,
        Fader
	};
	

protected:
	SliderType mSliderType = SliderType::Normal;
	HandleType mHandleType = HandleType::Standard;
	
	GrRGB mCustomColor;

	GrRectd mHandleRect;
	bool mHandleHit = false;
	

public:
	GrSlider(const GrRectd &rect, i32_t tag) noexcept;
	virtual ~GrSlider() noexcept;
	
	virtual const char *className() const noexcept override { return "GrSlider"; }

	
	static GrSlider *add(GrView *view, const GrRectd &rect, i32_t tag = 0);
    static GrSlider *add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr);
    static GrSlider *add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr);

	
	virtual void setColor(const GrRGB &color) noexcept override { mCustomColor = color; needsDisplay(); }
	virtual GrRGB color() const noexcept override;
	virtual bool hit(const GrEvent &event) noexcept override;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;

	virtual void setColorWell(GrColorWell *colorWell) noexcept override;
	
	
	bool isNormalSlider() const noexcept { return mSliderType == SliderType::Normal; }
	bool isKelvinSlider() const noexcept { return mSliderType == SliderType::Kelvin; }
	bool isHueSlider() const noexcept { return mSliderType == SliderType::Hue; }

	SliderType sliderType() const noexcept { return mSliderType; }
	HandleType handleType() const noexcept { return mHandleType; }
	GrRectd handleRect() const noexcept { return mHandleRect; }
	r32_t length() const noexcept { return mRect.longSide(); }
	
	r64_t pixelStep() const noexcept;
	
	void setHandleType(HandleType type) noexcept { mHandleType = type; needsDisplay(); }
	void setHandleTypeColorCircle() noexcept { mHandleType = HandleType::ColorCircle; needsDisplay(); }
	void setHandleRect(const GrRectd &rect) noexcept { mHandleRect = rect; needsDisplay(); }
	void setKelvinSlider(i32_t k0, i32_t k1, i32_t kDefault, r32_t saturation = 0.95f, r32_t value = 0.85f) noexcept;
	void setHueSlider(r32_t saturation = 0.95f, r32_t value = 0.85f) noexcept;
	bool setValueByPos(const GrVec2d &pos) noexcept;
};



#endif  /* __GrSlider_h__ */
