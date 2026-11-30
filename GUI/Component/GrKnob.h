//
//  GrKnob.h
//  GrLib
//
//  Created by Roald Christesen on 26.04.14.
//

#ifndef __GrKnob_h__
#define __GrKnob_h__

#include "GrValueComponent.h"
#include "GrFix.h"
#include "GrVec2.h"



class GrKnob : public GrValueComponent {
	
	enum class Style {
		Track = 0,
		Device,
		JogWheel
	};

protected:
	Style mStyle = Style::Device;
	r32_t mTrackSpacing = 4;
	r32_t mTrackAngleOffset = 30;
	r32_t mTrackAngleSpan = 360.0f - mTrackAngleOffset * 2;
	
	GrRectd mTrackRect;
	GrRectd mKnobRect;
	
	
public:
	GrKnob(const GrRectd &rect, i32_t tag) noexcept;
	virtual ~GrKnob() noexcept;
	
	virtual const char *className() const noexcept override { return "GrKnob"; }

	
	static GrKnob *add(GrView *view, const GrRectd &rect, i32_t tag = 0);
	static GrKnob *add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr);
    static GrKnob *add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr);
	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;

	virtual bool hit(const GrEvent &event) noexcept override;
	virtual void geometryChanged() noexcept override;
	
	
	r32_t trackAngleOffset() const noexcept { return mTrackAngleOffset; }
	r32_t trackAngleSpan() const noexcept { return mTrackAngleSpan; }
	GrRectd trackRect() const noexcept { return mTrackRect; }
	GrRectd knobRect() const noexcept { return mKnobRect; }

	void setTrackAngleOffset(r32_t offset) noexcept {
		mTrackAngleOffset = Gr::clampReal32(offset, 1, 90.0f);
		mTrackAngleSpan = 360.0f - mTrackAngleOffset * 2;
		needsDisplay();
	}
	
	void setFractionalDigits(i32_t digits) noexcept {
		mFractionalDigits = Gr::clampInt32(digits, 0, 4);
        setDisplaysValue(digits >= 0);
	}


	bool setValueByPos(const GrVec2d &pos) noexcept;
};



#endif  /* __GrKnob_h__ */
