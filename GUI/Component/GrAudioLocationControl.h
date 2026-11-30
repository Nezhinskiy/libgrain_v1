//
//  GrAudioLocationControl.h
//  GrLib
//
//  Created by Roald Christesen on 30.03.15
//

#ifndef __GrAudioLocationControl_h__
#define __GrAudioLocationControl_h__

#include "GrComponent.h"
#include "GrAudio.h"
#include "GrVec2.h"
#include "GrFixVec2.h"



class GrTextField;
class GrSlider;



class GrAudioLocationControl : public GrComponent {

protected:
	
	GrFix mAudioAngle;			// Rotation around the vertical axis, clockwise, [0 - 360] degree
	GrFix mAudioDistance;		// Distance from center [0 - 1]
	
	GrVec2d _mCenter;
	GrVec2d _mAudioLoc;			// 2d vector as angle and distance
	GrVec2d _mAudioPos;			// 2d vector as x and y
	GrVec2d _mRememberedAudioPos;	// Used for dragging the location

	
	GrTextField *mAngleTextField = nullptr;
	GrTextField *mDistanceTextField = nullptr;
	GrSlider *mAngleSlider = nullptr;
	GrSlider *mDistanceSlider = nullptr;

	
public:
	GrAudioLocationControl(const GrRectd &rect) noexcept;
	virtual ~GrAudioLocationControl() noexcept;

	virtual const char *className() const noexcept override { return "GrAudioLocationControl"; }

	
	static GrAudioLocationControl *add(GrView *view, const GrRectd &rect);

	
	//
	
	virtual GrRGB color() const noexcept override;


	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void setContinuousUpdate(bool continuousUpdate) noexcept override;
	
	virtual void updateRepresentations() noexcept override;
	virtual void setByComponent(GrComponent *component) noexcept override;
	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;

	//
	
	
	void setAngleTextField(GrTextField *textField) noexcept;
	void setDistanceTextField(GrTextField *textField) noexcept;
	void setAngleSlider(GrSlider *slider) noexcept;
	void setDistanceSlider(GrSlider *slider) noexcept;


	void _checkModified() noexcept;
	void _updateDimensions() noexcept;
	void _updatePos() noexcept;

	GrVec2d audioPosToView(const GrVec2d &audioPos) const noexcept;
	GrVec2d audioPosFromView(const GrVec2d &viewPos) const noexcept;


	void _mousePointerAction(const GrEvent &event) noexcept;


	void setAudioLocation(const GrVec2d &location) noexcept;
	void setAudioLocation(const GrFixVec2 &location) noexcept;
	void setAudioPos(const GrVec2d &audioPos) noexcept;
	void setAudioAngle(const GrFix &angle) noexcept;
	void setAudioDistance(const GrFix &distance) noexcept;
	void setAudioLocation(const GrFix &angle, const GrFix &distance) noexcept;
	void setAudioAttenuation(r32_t attenuation) noexcept;


	GrFix audioAngle() const noexcept { return mAudioAngle; }
	GrFix audioDistance() const noexcept { return mAudioDistance; }
	
	GrVec2d audioPosInView() const noexcept { return audioPosToView(_mAudioPos); }

	GrVec2d audioLocation() const noexcept {
		return GrVec2d(mAudioAngle.real32(), mAudioDistance.real32());
	}
		
	GrRGB audioLocationColor(const GrVec2d &location, r32_t value) const noexcept;
};



#endif  /* __GrAudioLocationControl_h__ */
