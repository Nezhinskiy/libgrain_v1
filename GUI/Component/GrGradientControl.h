//
//  GrGradientControl.h
//  GrLib
//
//  Created by Roald Christesen on 18.01.13
//

#ifndef __GrGradientControl_h__
#define __GrGradientControl_h__

#include "GrToggle.h"
#include "GrColor.h"
#include "GrUtils.h"
#include "GrGradient.h"



class GrColorWheel;
class GrPopUpButton;
class GrSlider;
class GrTextField;
class GrGradientStop;
class GrMenu;



class GrGradientControl : public GrComponent {
	
public:

	enum {
		MENU_OPTIONS = 0,
		
		MENU_RESET,
		MENU_SELECT_ALL,
		MENU_REVERT_SELECTION,
		MENU_SELECT_EACH_SECOND,

		MENU_COPY,
		MENU_PASTE,

		MENU_DISTRIBUTE,
		MENU_STRETCH,
		MENU_FLIP,

		MENU_LOAD_FILE,
		MENU_SAVE_FILE
	};


protected:
	
	bool mExternalGradient = false;
	bool mMouseHitsStop = false;
	bool mDragStarted = false;
	
	GrRectd mGradientRect;
	r32_t mGradientWidth;
	

	GrMenu *mContextMenu;
	
	GrColorWheel *mColorWheel = nullptr;
	GrSlider *mCoefSlider = nullptr;
	GrTextField *mCoefTextField = nullptr;
	GrSlider *mStepSlider = nullptr;
	GrTextField *mStepTextField = nullptr;

	
public:
	GrGradientControl(const GrRectd &rect) noexcept;
	virtual ~GrGradientControl() noexcept;
	
	virtual const char *className() const noexcept override { return "GrGradientControl"; }


	static GrGradientControl *add(GrView *view, const GrRectd &rect);

	
	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void geometryChanged() noexcept override;

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;

	virtual void setByComponent(GrComponent *component) noexcept override;
	virtual void updateRepresentations() noexcept override;

	
	i32_t stopIndexAtPos(GrVec2d pos) const noexcept;
	GrRectd stopRect(const GrGradientStop *stop) const noexcept;

	r32_t viewPosToX(const GrGradientStop *stop) const noexcept;
	r32_t viewXToPos(r32_t x) const noexcept;

	void setGradient(GrGradient *gradient) noexcept;
	void setColorWheel(GrColorWheel *colorWheel) noexcept;
	void setCoefSlider(GrSlider *slider) noexcept;
	void setCoefTextField(GrTextField *textField) noexcept;
	void setStepSlider(GrSlider *slider) noexcept;
	void setStepTextField(GrTextField *textField) noexcept;
	void setGradientColor(i32_t index, const GrRGB &rgb) noexcept;
	void setGradientColorHSV(i32_t index, const GrHSV &hsv) noexcept;
	

	void updateStopParameters(const GrGradientStop *stop) noexcept;
	
	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
	GrMenu *_buildContextMenu() noexcept;
	void _updateContextMenu() noexcept;
	
	void loadFromFile() noexcept;
	void saveToFileAs() noexcept;
};



#endif  /* __GrGradientControl_h__ */
