//
//  GrGradientControl.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.01.13.
//

#include "GrGradientControl.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrLabel.h"
#include "GrToggle.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrColorWheel.h"
#include "GrPopUpButton.h"
#include "GrMenu.h"
#include "GrPopUpButton.h"
#include "GrSavePanel.h"



GrGradientControl::GrGradientControl(const GrRectd &rect) noexcept : GrComponent(rect) {
	
	mComponentType = GrComponentType::GradientControl;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];

	mPadding.set(0, 4, 12, 4);
	mGradient = new GrGradient();
	mRadius = 6.0f;
	mFont = GrApp::smallUiFont();
	
	mContextMenu = _buildContextMenu();
	
	geometryChanged();
}



GrGradientControl::~GrGradientControl() noexcept {
	
	GR_RELEASE(mGradient);
}



GrGradientControl *GrGradientControl::add(GrView *view, const GrRectd &rect) {
	
	return (GrGradientControl *)GrComponent::addComponentToView((GrComponent *)new GrGradientControl(rect), view);
}



bool GrGradientControl::setEnabled(bool enabled) noexcept {
	
	bool result = GrComponent::setEnabled(enabled);
	
	if (result) {
		
		GrComponent::setEnabled(mColorWheel, enabled);
		GrComponent::setEnabled(mCoefSlider, enabled);
		GrComponent::setEnabled(mCoefTextField, enabled);
		GrComponent::setEnabled(mStepSlider, enabled);
		GrComponent::setEnabled(mStepTextField, enabled);
	}
	
	if (mLabel)
		mLabel->setEnabled(enabled);
		
	return result;
}



void GrGradientControl::geometryChanged() noexcept {
	
	mGradientRect = boundsRect();
	mGradientRect.inset(mPadding);
	
	mGradientWidth = mGradientRect.width();
}



void GrGradientControl::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);


	bool disabled = !mEnabled;
	
//	GrRectd boundsRect = getBoundsRect();
	GrRectd gradientRect = contentRect();
	
	GrRGB viewColor = uiViewColor();
	GrRGB bgColor = uiBGColor();
	GrRGB fgColor = uiFGColor();
	
	if (disabled) {
		mLook->disableColorMixed(fgColor, bgColor, viewColor);
		mLook->disableColor(bgColor, viewColor);
	}

	
	// Draw the gradient
	
	context.save();


	context.beginPath();
	context.addRoundRectPath(gradientRect, mRadius);
	context.clipPath();

	i32_t stopCount = mGradient->stopCount();
	if (stopCount > 1) {

		mGradient->drawInRect(context, gradientRect, GrDirection::LeftToRight, true, true);
		
		if (disabled) {
			context.setFillColor(bgColor, 1.0f - GrApp::uiDisabledAlpha());
			context.fillRect(gradientRect);
		}
	}
	else {
		context.setFillColor(bgColor);
		context.fillRect(gradientRect);
	}
	
	context.restore();
	
	
	// Draw the stop handles
	
	if (mEnabled) {
		
		GrRGB handleColor = uiColor(Gr::UI_COLOR_HANDLE);
		context.setFillColor(handleColor);

		for (i32_t i = 0; i < stopCount; i++) {
			const GrGradientStop *stop = mGradient->stopPtrAtIndex(i);
			if (stop) {
				GrRectd stopRect = this->stopRect(stop);
				if (!stop->isSelected())
					stopRect.inset(3);
					context.fillOval(stopRect);
			}
		}
	}

	if (stopCount < 1)
		drawCenteredMessage(context, "Empty Gradient", nullptr, fgColor);
	else if (stopCount == 1)
		drawCenteredMessage(context, "Needs an extra Color Stop", nullptr, fgColor);
}



void GrGradientControl::handleMouseDown(const GrEvent &event) noexcept {
	
	if (!mGradient) {
		event.mousePressedFinished();
	}
	
	mDragStarted = false;
	GrVec2d mouseDownPos = event.getMouseDownPos();

	
	if (mouseDownPos.mY > mGradientRect.y2()) {
		
		i32_t stopIndex = stopIndexAtPos(mouseDownPos);
		mMouseHitsStop = false;
		
		if (stopIndex >= 0) {
			
			GrGradientStop *stop = mGradient->stopPtrAtIndex(stopIndex);
			if (stop) {
				
				if (event.isShiftPressedOnly()) {
					if (!stop->isSelected()) {
						updateStopParameters(stop);
					}
					stop->toggleSelection();
					needsDisplay();
					return;
				}
				
				if (!event.isShiftPressedOnly() && !stop->isSelected())
					mGradient->deselectAllStops();
					
					if (!stop->isSelected()) {
						stop->select();
						needsDisplay();
					}
				
				updateStopParameters(stop);
				
				mGradient->rememberSelectedStops();
				mMouseHitsStop = true;
				if (!mMouseHitsStop)
					event.mousePressedFinished();
			}
			
			return;
		}
		
		
		// Insert a new stop
		
		if (event.isShiftPressedOnly())	// No inserts when shift is pressed
			return;
		
		GrRGB newColor;
		
		r32_t pos = viewXToPos(mouseDownPos.mX);
		mGradient->lookUpColor(pos, newColor);
		
		mGradient->addStop(pos, newColor);
		GrGradientStop *newStop = mGradient->lastStopPtr();
		
		mGradient->deselectAllStops();
		newStop->select();
		newStop->remember();
		mMouseHitsStop = true;
		
		if (mColorWheel) {
			mColorWheel->setReceiverComponent(this);
			mColorWheel->setColor(newColor);
		}
		
		event.mousePressedFinished();
		needsDisplay();
	}
	else {
		mGradient->deselectAllStops();
		needsDisplay();
	}
}



void GrGradientControl::handleMouseUp(const GrEvent &event) noexcept {
	
	if (mMouseHitsStop && event.getMouseY() > height() + 20) {
		mGradient->removeSelectedStops();
		fireAction();
	}
	
	mMouseHitsStop = false;
	needsDisplay();
}



void GrGradientControl::handleMouseDrag(const GrEvent &event) noexcept {
	
	if (!mMouseHitsStop)
		return;
	
	if (!mDragStarted) {
		if (std::fabs(event.getMouseDragDeltaX()) > 2.0f)
			mDragStarted = true;
			}
	
	if (mDragStarted) {
		if (mGradient->moveSelectedStops(event.getMouseDragDeltaX() / mGradientRect.width())) {
			needsDisplay();
			fireAction();
		}
	}
}



void GrGradientControl::handleRightMouseDown(const GrEvent &event) noexcept {
	
	if (!mGradient) {
		event.mousePressedFinished();
	}
	
	GrVec2d pos = event.getMouseDownPos();
	pos.translate(2, 8);
	_updateContextMenu();
	mContextMenu->popUp(this, pos);
	event.rightMousePressedFinished();
}



void GrGradientControl::setByComponent(GrComponent *component) noexcept {
	
	bool changed = false;
	
	if (component) {
		
		if (component->componentType() == GrComponentType::ColorWheel) {
			
			GrColorWheel *colorWheel = (GrColorWheel *)component;
			GrRGB rgb = colorWheel->color();
			changed = mGradient->setColorOfSelectedStops(rgb);
		}
		else if (component->componentType() == GrComponentType::Slider) {
			
			GrSlider *slider = (GrSlider *)component;
			GrFix value = slider->value();
			
			if (slider == mCoefSlider) {
				changed = mGradient->setCoefOfSelectedStops(value.real32());
				if (mCoefTextField)
					mCoefTextField->setValue(value);
			}
			else if (slider == mStepSlider) {
				changed = mGradient->setStepCountOfSelectedStops(value.real32());
				if (mStepTextField)
					mStepTextField->setValue(value);
			}
		}
		else if (component->componentType() == GrComponentType::TextField) {
			
			GrTextField *textField = (GrTextField *)component;
			GrFix value = textField->value();
			
			if (textField == mCoefTextField) {
				changed = mGradient->setCoefOfSelectedStops(value.real32());
				if (mCoefSlider)
					mCoefSlider->setValue(value);
			}
			else if (textField == mStepTextField) {
				changed = mGradient->setStepCountOfSelectedStops(value.int32());
				if (mStepSlider)
					mStepSlider->setValue(value);
			}
		}
	}
	
	if (changed) {
		needsDisplay();
		fireAction();
	}
}



void GrGradientControl::updateRepresentations() noexcept {
	
	/* Todo
	 if (_combineModePopup != nil)
		[_combineModePopup selectItemWithTag:Gr::colorCombinationModeIndex(combineMode)];
	 
	 if (_amountSlider != nil)
		[_amountSlider setFloatValue:amount];
	 
	 if (_amountTextField != nil)
		[_amountTextField setFloatValue:amount];
	 */
}



i32_t GrGradientControl::stopIndexAtPos(GrVec2d pos) const noexcept {
	
	for (i32_t i = 0; i < mGradient->stopCount(); i++) {
		GrGradientStop *stop = mGradient->stopPtrAtIndex(i);
		if (stop) {
			r32_t x = viewPosToX(stop);
			if (pos.mX > x - 6 && pos.mX < x + 6)
				return i;
		}
	}
	
	return -1;
}



GrRectd GrGradientControl::stopRect(const GrGradientStop *stop) const noexcept {
		
	GrRectd rect;
		
	if (stop)
		rect.set(viewPosToX(stop) - 4.5f, height() - 10, 9, 9);
		
	return rect;
}



r32_t GrGradientControl::viewPosToX(const GrGradientStop *stop) const noexcept {
	
	return stop ? mPadding.mLeft + stop->pos() * mGradientWidth : 0.0f;
}



r32_t GrGradientControl::viewXToPos(r32_t x) const noexcept {

	return mGradientWidth < 1.0f ? 0.0f : Gr::clampReal32((x - mPadding.mLeft) / mGradientWidth);
}



void GrGradientControl::setGradient(GrGradient *gradient) noexcept {
		
	if (!gradient) {
		if (mExternalGradient)
			mGradient = new GrGradient();
		mExternalGradient = false;
	}
	else {
		if (gradient != mGradient) {
			GR_RELEASE(mGradient);
			GR_RETAIN(gradient);
			mGradient = gradient;
		}

		mExternalGradient = true;
	}
		
	updateRepresentations();
	needsDisplay();
}



void GrGradientControl::setColorWheel(GrColorWheel *colorWheel) noexcept {

	if (mColorWheel)
		mColorWheel->setReceiverComponent(nullptr);
	
	mColorWheel = colorWheel;
	if (mColorWheel) {
		mColorWheel->setReceiverComponent(this);
		mColorWheel->setEnabled(mEnabled);
	}
}



void GrGradientControl::setCoefSlider(GrSlider *slider) noexcept {
	
	mCoefSlider = slider;
	
	if (mCoefSlider) {
		mCoefSlider->setReceiverComponent(this);
		mCoefSlider->setEnabled(mEnabled);
		mCoefSlider->setUpReal(0, 2, 0, 1, 0.01, 0.1);
	}
}



void GrGradientControl::setCoefTextField(GrTextField *textField) noexcept {
	
	mCoefTextField = textField;

	if (mCoefTextField) {
		mCoefTextField->setReceiverComponent(this);
		mCoefTextField->setEnabled(mEnabled);
		mCoefTextField->setNumberMode(true);
		mCoefTextField->setValueRangeInt32(0, 2);
	}
}



void GrGradientControl::setStepSlider(GrSlider *slider) noexcept {
	
	mStepSlider = slider;
	
	if (mStepSlider) {
		mStepSlider->setReceiverComponent(this);
		mStepSlider->setEnabled(mEnabled);
		mStepSlider->setUpReal(0, 32, 0, 0, 1, 1);
	}
}



void GrGradientControl::setStepTextField(GrTextField *textField) noexcept {
	
	mStepTextField = textField;
	
	if (mStepTextField) {
		mStepTextField->setReceiverComponent(this);
		mStepTextField->setEnabled(mEnabled);
		mStepTextField->setNumberMode(true);
		mStepTextField->setValueRangeInt32(0, 32);
	}
}





void GrGradientControl::setGradientColor(i32_t index, const GrRGB &rgb) noexcept {

	if (index >= 0 && index < mGradient->stopCount()) {
		if (mGradient->setColorAtIndex(index, rgb)) {
			fireAction();
		}
	}
}



void GrGradientControl::setGradientColorHSV(i32_t index, const GrHSV &hsv) noexcept {

	if (index >= 0 && index < mGradient->stopCount()) {
		if (mGradient->setColorAtIndex(index, hsv)) {
			fireAction();
		}
	}
}



void GrGradientControl::updateStopParameters(const GrGradientStop *stop) noexcept {
	
	if (stop) {

		if (mColorWheel) {
			GrRGBA color;
			stop->color(color);
			mColorWheel->setColor(color);
			mColorWheel->setReceiverComponent(this);
		}

		if (mCoefSlider)
			mCoefSlider->setValue(stop->coef());

		if (mCoefTextField)
			mCoefTextField->setValue(stop->coef());

		if (mStepSlider)
			mStepSlider->setValue(stop->stepCount());
		
		if (mStepTextField)
			mStepTextField->setValue(stop->stepCount());
	}
}



/*
 *	Context menu
 *
 ********************************************************************************/



void GrGradientControl::_menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
	if (!infoPtr)
		return;
	
	GrGradientControl *control = (GrGradientControl *)infoPtr;
	GrGradient *gradient = control->gradient();
	if (!gradient)
		return;
	
	bool changed = false;
	
	switch (tag) {
		case GrGradientControl::MENU_OPTIONS:

		case GrGradientControl::MENU_RESET:
			gradient->reset();
			changed = true;
			break;

		case GrGradientControl::MENU_SELECT_ALL:
			gradient->selectAllStops();
			changed = true;
			break;

		case GrGradientControl::MENU_REVERT_SELECTION:
			gradient->revertStopSelection();
			changed = true;
			break;

		case GrGradientControl::MENU_SELECT_EACH_SECOND:
			gradient->selectStopEach(2);
			changed = true;
			break;

		case GrGradientControl::MENU_FLIP:
			gradient->flip();
			changed = true;
			break;

		case GrGradientControl::MENU_DISTRIBUTE:
			gradient->distribute();
			changed = true;
			break;

		case GrGradientControl::MENU_STRETCH:
			gradient->stretch();
			changed = true;
			break;
			
		case GrGradientControl::MENU_LOAD_FILE:
			control->loadFromFile();
			changed = true;
			break;

		case GrGradientControl::MENU_SAVE_FILE:
			control->saveToFileAs();
			break;
	}

	if (changed) {
		control->needsDisplay();
	}
}



GrMenu *GrGradientControl::_buildContextMenu() noexcept {
	
	GrMenu *menu = new GrMenu();

	menu->addItem("Options ...", GrGradientControl::MENU_OPTIONS);
	menu->addItem("Reset", GrGradientControl::MENU_RESET);
	
	menu->addSeparator();
	menu->addItem("Select all", GrGradientControl::MENU_SELECT_ALL);
	menu->addItem("Revert selection", GrGradientControl::MENU_REVERT_SELECTION);
	menu->addItem("Select each second", GrGradientControl::MENU_SELECT_EACH_SECOND);

	GrMenu *editMenu = menu->addSubMenu("Edit");
//	editMenu->addItem("Copy", GrGradientControl::MENU_COPY);	Todo
//	editMenu->addItem("Paste", GrGradientControl::MENU_PASTE);
	editMenu->addItem("Distribute", GrGradientControl::MENU_DISTRIBUTE);
	editMenu->addItem("Stretch", GrGradientControl::MENU_STRETCH);
	editMenu->addItem("Flip", GrGradientControl::MENU_FLIP);
	editMenu->setAction(_menuAction, this);

	menu->addSeparator();
	GrMenu *fileMenu = menu->addSubMenu("File");
	fileMenu->addItem("Load ...", GrGradientControl::MENU_LOAD_FILE);
	fileMenu->addItem("Save ...", GrGradientControl::MENU_SAVE_FILE);
	fileMenu->setAction(_menuAction, this);

	menu->setAction(_menuAction, this);
	
	return menu;
}



void GrGradientControl::_updateContextMenu() noexcept {

	i32_t stopCount = 0;
	i32_t selectedStopCount = 0;
	if (mGradient) {
		stopCount = mGradient->stopCount();
		selectedStopCount = mGradient->selectedStopCount();
	}

	bool usable = stopCount > 0;
//	bool hasSelection = selectedStopCount > 0;

	if (mContextMenu) {
		mContextMenu->setItemEnabled(GrGradientControl::MENU_DISTRIBUTE, usable);
		mContextMenu->setItemEnabled(GrGradientControl::MENU_STRETCH, usable);
		mContextMenu->setItemEnabled(GrGradientControl::MENU_FLIP, usable);
	}
}



void GrGradientControl::loadFromFile() noexcept {

	printf("loadFromFile\n");
	// 			gradient->setFromDataFile([[fileURL path] UTF8String]);

}



void GrGradientControl::saveToFileAs() noexcept {

	if (!mGradient)
		return;

	GrSavePanel *savePanel = new GrSavePanel();	// TODO: dirKey???
	if (savePanel) {
			
		savePanel->setFileTypes("data,DATA");
//		savePanel->setNameFieldFromFilePath(mFilePath);	// TODO: ???
			
		if (savePanel->runModal()) {
				
			auto filePath = savePanel->getFilePath();
            mGradient->saveDataFile(filePath);
			
//			savePanel->dirPathToUserDefaults();	// TODO: ???
		}
	}
}
