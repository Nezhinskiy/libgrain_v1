//
//  GrComponent.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrComponent.h"
#include "GrGraphicContext.h"
#include "GrEvent.h"
#include "Gr.h"
#include "GrRect.h"
#include "GrWindow.h"
#include "GrView.h"
#include "GrLabel.h"
#include "GrTextField.h"
#include "GrColorWell.h"
#include "GrApp.h"
#include "GrGradient.h"

#include "GrNSView.h"
#include "GrNSWindow.h"
#include "GrNSPopUpButton.h"



GrComponentText::GrComponentText() noexcept {

	set(nullptr, GrRectd(0, 0, 100, 100), nullptr, GrRGB(0, 0, 0));
}



GrComponentText::GrComponentText(const char *text, const GrRectd &rect, GrFont *font, const GrRGB &color, r32_t alpha, GrAlignment alignment) noexcept {

	set(text, rect, font, color, alpha, alignment);
}



void GrComponentText::set(const char *text, const GrRectd &rect, GrFont *font, const GrRGB &color, r32_t alpha, GrAlignment alignment) noexcept {
	
	mColor = color;
	mRect = rect;
	mFont = font ? font : GrApp::defaultUiFont();
	if (text) {
		strncpy(mText, text, MAX_TEXT_LENGTH);
		mText[MAX_TEXT_LENGTH] = 0;
	}
	else {
		mText[0] = 0;
	}
}



void GrComponentText::draw(GrGraphicContext &gc) noexcept {
	
    gc.drawTextInRect(mText, mRect, mAlignment, mFont, mColor, mAlpha);
}



GrComponent::GrComponent(const GrRectd &rect, i32_t tag) noexcept : mTag(tag) {
	
	mRect = rect;
	mLook = GrApp::lookPtr();
}



GrComponent::~GrComponent() noexcept {

	delete mText;
	
	GR_RELEASE(mFont);
	GR_RELEASE(mGradient);
}


GrComponent *GrComponent::addComponentToView(GrComponent *component, GrView *view) {

	if (component != nullptr && view != nullptr) {
		view->addComponent(component);
	}

	return component;
}



void GrComponent::initCustomComponent() noexcept {

	mComponentType = GrComponentType::Custom;
	mNSView = [[GrNSView alloc] initForUI:this rect:mRect];
}



/*
 *	Virtual methods
 *
 ********************************************************************************/


void GrComponent::drawFocusFrame(GrGraphicContext &gc) noexcept {

    gc.save();

	GrRectd rect = boundsRect();
	GrRGB viewColor = uiViewColor();
	GrRGB focusColor = uiColor(Gr::UI_COLOR_FOCUS_FRAME);
	bool inFocus = isKeyComponent();

    gc.beginPath();
	rect.expand(1);
    gc.addRectPath(rect);
	rect.inset(inFocus ? 3 : 2);
    gc.addRectPath(rect);

	if (inFocus) {
        gc.setFillColor(focusColor);
	}
	else {
		GrRGB color(viewColor, focusColor, 0.2f);
        gc.setFillColor(viewColor);
	}

    gc.fillPathEvenOdd();
		
    gc.restore();
}



void GrComponent::drawDebugFrame(GrGraphicContext &gc) noexcept {
	
    gc.save();
		
	GrRGB color(1, 0, 0);
    gc.setFillColor(color, 0.45f);
	GrRectd rect = boundsRect();
    gc.fillFrame(rect, 2);
		
    gc.restore();
}



void GrComponent::drawDragRect(GrGraphicContext &gc, const GrRectd &rect) noexcept {
	
    gc.save();

	GrRGB color = uiColor(Gr::UI_COLOR_EDITOR_FG);
    gc.setFillColor(color, 0.05f);
    gc.fillRect(rect);
    gc.setStrokeWidth(1);
    gc.setStrokeSolid();
    gc.setStrokeJoinStyle(GrStrokeJoinStyle::Bevel);
    gc.setStrokeColor(color, 0.25f);
    gc.strokeRect(rect);
		
    gc.restore();
}



void GrComponent::drawCenteredMessage(GrGraphicContext &gc, const char *message, const GrFont *font, const GrRGB &color) noexcept {
	
	if (message) {
        gc.drawTextInRect(message, contentRect(), GrAlignment::Center, font, color);
	}
}



void GrComponent::forcedDisplay() const noexcept {

	[mNSView setNeedsDisplay:YES];
	[mNSView displayIfNeeded];
}


GrRectd GrComponent::infoRectAtPos(const GrVec2d &pos, r64_t width, r64_t height) const noexcept {
	
	GrRectd rect(pos.mX + 8, pos.mY - height / 2, width, height);
	
	if (rect.x2() > this->width())
		rect.mX = pos.mX - width - 4;
	
    rect.mX = Gr::clampReal64(rect.mX, 3, this->width() - width - 3);
    rect.mY = Gr::clampReal64(rect.mY, 3, this->height() - height - 3);

	return rect;
}



GrRectd GrComponent::drawInfoRectAtPos(GrGraphicContext &gc, const GrVec2d &pos, r64_t width, r64_t height, const GrRGB &color, r32_t alpha) noexcept {
	
	GrRectd rect = infoRectAtPos(pos, width, height);
    gc.setFillColor(color, alpha);
    gc.fillRoundRect(rect, GrApp::defaultCornerRadius());
	
	return rect;
}



void GrComponent::drawInfoRectAtPos(GrGraphicContext &gc, const char *text, const GrRectd &rect, const GrFont *font, const GrRGB &fillColor, const GrRGB &textColor, r32_t alpha) noexcept {
	
	if (text) {
		
        gc.setFillColor(fillColor, alpha);
        gc.fillRoundRect(rect, GrApp::defaultCornerRadius());
        gc.drawTextInRect(text, rect, GrAlignment::Center, font, textColor, alpha);
	}
}



void GrComponent::parentGeometryChanged() noexcept {
	
    if (mParent && mEdgeAlignment != GrAlignment::Zero) {
	
        GrRectd rect = mParent->mRect.edgeAlignedRect(mEdgeAlignment, mEdgeDistances[Gr::EDGE_TOP], mEdgeDistances[Gr::EDGE_RIGHT], mEdgeDistances[Gr::EDGE_BOTTOM], mEdgeDistances[Gr::EDGE_LEFT]);
        if (rect != mRect) {
            setRect(rect);
        }
    }
}



bool GrComponent::setEnabled(bool enabled) noexcept {
	
	bool result = false;
	
	if (enabled != mEnabled) {

		mEnabled = enabled;

		if (!enabled && isKeyComponent()) {
			NSWindow *nsWindow = this->nsWindow();
			[nsWindow selectNextKeyView:mNSView];
		}

		if (componentType() == GrComponentType::PopUpButton) {
			[((GrNSPopUpButton *)mNSView) setEnabled:mEnabled];
		}

		result = true;
		needsDisplay();
	}
	
	if (mTextField)
		mTextField->setEnabled(enabled);
	
	if (mLabel)
		mLabel->setEnabled(enabled);
	
	if (mColorWell)
		mColorWell->setEnabled(enabled);
		
	return result;
}



void GrComponent::setHighlighted(bool highlighted) noexcept {

	if (mHighlighted != highlighted) {
		mHighlighted = highlighted;
		needsDisplay();
	}
}



void GrComponent::handleEvent(const GrEvent &event) noexcept {
	
	if (!mEnabled)
		return;

	if (hasHandleEventFunction()) {
		callHandleEventFunction(event);
		return;
	}
	
	GrEvent::EventType eventType = event.getEventType();
	
	switch (eventType) {
		case GrEvent::EventType::MouseDown:
		case GrEvent::EventType::RightMouseDown:
			mModifiedWhileMouseDrag = false;
			mModifiedSinceMouseDown = false;
			mMousePrecisionMode = event.isControlPressedOnly();
			updateAtMouseDown(event);
			if (eventType == GrEvent::EventType::RightMouseDown)
				handleRightMouseDown(event);
			else
				handleMouseDown(event);
			break;
			
		case GrEvent::EventType::MouseDrag:
		case GrEvent::EventType::RightMouseDrag:
			if (eventType == GrEvent::EventType::RightMouseDrag)
				handleRightMouseDrag(event);
			else
				handleMouseDrag(event);
			break;
			
		case GrEvent::EventType::MouseUp:
		case GrEvent::EventType::RightMouseUp:
			if (eventType == GrEvent::EventType::RightMouseUp)
				handleRightMouseUp(event);
			else
				handleMouseUp(event);
			event.mousePressedFinished();
			break;
			
		case GrEvent::EventType::MouseEntered:
			mMouseInView = true;
			handleMouseEntered(event);
			break;
			
		case GrEvent::EventType::MouseExited:
			mMouseInView = false;
			handleMouseExited(event);
			break;
			
		case GrEvent::EventType::MouseMoved:
			handleMouseMoved(event);
			break;

		case GrEvent::EventType::ScrollWheel:
			handleScrollWheel(event);
			break;
			
		case GrEvent::EventType::Magnification:
			handleMagnification(event);
			break;
			
		case GrEvent::EventType::Rotation:
			handleRotation(event);
			break;
			
		case GrEvent::EventType::KeyDown:
			handleKeyDown(event);
			break;
			
		default:
			break;
	}
}



bool GrComponent::hit(const GrVec2d &pos) noexcept {
	
	return boundsRect().hit(pos);
}



bool GrComponent::hit(const GrEvent &event) noexcept {

	return hit(event.getMousePos());
}




void GrComponent::fireAction() noexcept {
	
	updateRepresentations();
	transmit();
	
	if (mAction) {
		mAction(this, mTag, mActionInfoPtr);
	}
}



void GrComponent::fireActionAndDisplay() noexcept {
	
	fireAction();
	needsDisplay();
}



void GrComponent::updateRepresentations() noexcept {
	
	if (mTextField) {
		mTextField->setValue(value());
	}
	
	if (mColorWell)
		mColorWell->setByComponent(this);
}



bool GrComponent::isKeyComponent() const noexcept {

    GrNSWindow *nsWindow = (GrNSWindow *)[mNSView window];
    GrWindow *window = [nsWindow getWindow];
    return [nsWindow firstResponder] == mNSView && window->isKeyWindow();
}



/*
 *	Get
 *
 ********************************************************************************/


GrVec2d GrComponent::screenPos() const noexcept {

	NSWindow *window = [mNSView window];
	NSRect windowRect = [window frame];
	NSRect viewInWindowRect = [mNSView convertRect: [mNSView bounds] toView: nil];

	return GrVec2d(windowRect.origin.x + viewInWindowRect.origin.x,
				  windowRect.origin.y + viewInWindowRect.origin.y + mRect.mHeight);
}



/*
 *	Set
 *
 ********************************************************************************/



void GrComponent::setVisibility(bool visibility) noexcept {

	if (mTextField)
		mTextField->setVisibility(visibility);

	mVisibility = visibility;
	[mNSView setHidden:!mVisibility];
}



void GrComponent::setRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	setRect(GrRectd(x, y, width, height));
}



void GrComponent::setRect(const GrRectd &rect) noexcept {
	
	GrRectd newRect = rect;
	newRect.avoidNegativeSize();
	
	if (newRect != mRect) {
		mRect = newRect;
		[mNSView setFrame:rect.nsRect()];
		geometryChanged();
		needsDisplay();
	}
}



void GrComponent::setPosition(r64_t x, r64_t y) noexcept {

	if (x != mRect.mX || y != mRect.mY) {
		mRect.mX = x;
		mRect.mY = y;
		[mNSView setFrameOrigin:NSMakePoint(x, y)];
		needsDisplay();
	}
}



void GrComponent::setDimensions(r64_t width, r64_t height) noexcept {
	
	if (width < 0)
		width = 0;
	
	if (height < 0)
		height = 0;
	
	if (width != mRect.mWidth || height != mRect.mHeight) {
		mRect.mWidth = width;
		mRect.mHeight = height;
		[mNSView setFrameSize:NSMakeSize(width, height)];
		geometryChanged();
		needsDisplay();
	}
}



void GrComponent::setEdgeAligned() noexcept {

    setEdgeAligned(GrAlignment::Center, 0, 0, 0, 0);
}



void GrComponent::setEdgeAligned(GrAlignment alignment, r64_t topDistance, r64_t rightDistance, r64_t bottomDistance, r64_t leftDistance) noexcept {

    mEdgeAlignment = alignment;
    mEdgeDistances[Gr::EDGE_TOP] = topDistance;
    mEdgeDistances[Gr::EDGE_RIGHT] = rightDistance;
    mEdgeDistances[Gr::EDGE_BOTTOM] = bottomDistance;
    mEdgeDistances[Gr::EDGE_LEFT] = leftDistance;
	
	parentGeometryChanged();
}



void GrComponent::setText(const char *text) noexcept {
	
	if (!text)
		text = "";

	if (!mText)
		mText = new GrString(16);
	else
		mText->clear();
		
	mText->append(text);

	needsDisplay();
}



void GrComponent::setText(const GrString &text) noexcept {

    setText(text.utf8());
}



void GrComponent::setFont(const GrFont *font) noexcept {

	if (font) {
		if (!mFont)
			mFont = new GrFont(font->getFontName(), font->getFontSize());
		else
			mFont->set(font->getFontName(), font->getFontSize());
		needsDisplay();
	}
}



bool GrComponent::setEnabled(GrComponent *component, bool enabled) noexcept {
	
	return component ? component->setEnabled(enabled) : false;
}



/*
 *	UI Color
 *
 ********************************************************************************/


bool GrComponent::isUiColorIndex(i32_t index) const noexcept {
	
	return index >= Gr::UI_COLOR_FIRST && index <= Gr::UI_COLOR_LAST;
}



bool GrComponent::hasUiColor(i32_t index) const noexcept {

	return mColorSet.isColorIndex(index);
}



void GrComponent::setUiColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept {
	
	mColorSet.setColor(index, r, g, b);
}



void GrComponent::setUiColor(i32_t index, r32_t value) noexcept {
	
	setUiColor(index, value, value, value);
}



void GrComponent::setUiColor(i32_t index, const GrRGB &color) noexcept {
	
	setUiColor(index, color.red(), color.green(), color.blue());
}



void GrComponent::setUiColor(i32_t index, const GrRGB &color1, const GrRGB &color2, r32_t mix) noexcept {
	
	GrRGB color(color1, color2, mix);
	setUiColor(index, color.red(), color.green(), color.blue());
}



void GrComponent::setUiColor(i32_t index, const GrHSV &color) noexcept {

	GrRGB rgb(color);
	setUiColor(index, rgb.red(), rgb.green(), rgb.blue());
}



void GrComponent::setUiSelectedBGColor(const GrRGB &color) noexcept {
    
    setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
    setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, GrRGB(uiColor(Gr::UI_COLOR_BG), uiColor(Gr::UI_COLOR_BG_SELECTED), 0.7f));
}



void GrComponent::setUiSelectedFGColor(const GrRGB &color) noexcept {
    
    setUiColor(Gr::UI_COLOR_FG_SELECTED, color);
    setUiColor(Gr::UI_COLOR_FG_SELECTED_HIGHLIGHTED, GrRGB(uiColor(Gr::UI_COLOR_FG), uiColor(Gr::UI_COLOR_FG_SELECTED), 0.7f));
}



GrRGB GrComponent::uiColor(i32_t index) const noexcept {
	
	if (mColorSet.hasColor(index)) {
		return mColorSet.colorAtIndex(index);
	}
	else if (mParent) {
		return mParent->uiColor(index);
	}
	else {
		return GrApp::uiColorByIndex(index);
	}
}



GrRGB GrComponent::uiFGColor(bool selected, bool highlighted) const noexcept {

	return uiColor(Gr::UI_COLOR_FG + Gr::uiGetColorOffset(selected, highlighted));
}



GrRGB GrComponent::uiBGColor(bool selected, bool highlighted) const noexcept {
	
	return uiColor(Gr::UI_COLOR_BG + Gr::uiGetColorOffset(selected, highlighted));
}



GrRGB GrComponent::uiTextFieldBGColor(bool selected) const noexcept {

	i32_t colorIndex = Gr::UI_COLOR_TEXTFIELD_BG;
	
	bool focused = isKeyComponent();

	if (selected && focused)
		colorIndex = Gr::UI_COLOR_TEXTFIELD_BG_SELECTED;
	else if (focused)
		colorIndex = Gr::UI_COLOR_TEXTFIELD_BG_FOCUSED;

	return uiColor(colorIndex);
}



GrRGB GrComponent::uiTextFieldFGColor(bool selected) const noexcept {
	
	i32_t colorIndex = Gr::UI_COLOR_TEXTFIELD_FG;
	
	bool focused = isKeyComponent();

	if (selected && focused)
		colorIndex = Gr::UI_COLOR_TEXTFIELD_FG_SELECTED;
	else if (focused)
		colorIndex = Gr::UI_COLOR_TEXTFIELD_FG_FOCUSED;

	return uiColor(colorIndex);
}



/*
 *	Diverse
 *
 ********************************************************************************/


void GrComponent::_handleNSEvent(const NSView *nsView, const NSEvent *nsEvent) noexcept {

    GrEvent event(nsView, nsEvent, this);
	if (event.shouldBeHandled())
		handleEvent(event);
}



void GrComponent::_interpretKeyEvents(const GrEvent &event) const noexcept {

	if (NSView *nsView = this->nsView()) {
		[nsView interpretKeyEvents:[NSArray arrayWithObject:event.getNSEvent()]];
	}
}



void GrComponent::registerDraggedTypes(const DraggedType *types) noexcept {
	
	if (types) {
		
		NSMutableArray *nsTypesArray = [[NSMutableArray alloc] init];

		bool run = true;
		for (i32_t i = 0; run; i++) {

			switch (types[i]) {
				case DraggedType::String: [nsTypesArray addObject:NSPasteboardTypeString]; break;
				case DraggedType::Filenames: [nsTypesArray addObject:NSPasteboardTypeFileURL]; break;
				case DraggedType::TIFF: [nsTypesArray addObject:NSPasteboardTypeTIFF]; break;
				case DraggedType::RTF: [nsTypesArray addObject:NSPasteboardTypeRTF]; break;
				case DraggedType::TabularText: [nsTypesArray addObject:NSPasteboardTypeTabularText]; break;
				case DraggedType::Font: [nsTypesArray addObject:NSPasteboardTypeFont]; break;
				case DraggedType::Ruler: [nsTypesArray addObject:NSPasteboardTypeRuler]; break;
				case DraggedType::Color: [nsTypesArray addObject:NSPasteboardTypeColor]; break;
				case DraggedType::RTFD: [nsTypesArray addObject:NSPasteboardTypeRTFD]; break;
				case DraggedType::HTML: [nsTypesArray addObject:NSPasteboardTypeHTML]; break;
				case DraggedType::URL: [nsTypesArray addObject:NSPasteboardTypeURL]; break;
				case DraggedType::PDF: [nsTypesArray addObject:NSPasteboardTypePDF]; break;
					
				default:
					run = false;
					break;
			}
		}
		
		if ([nsTypesArray count] > 0) {
			[mNSView registerForDraggedTypes:nsTypesArray];
		}
	

		[nsTypesArray release];
	}
}



void GrComponent::unregisterDraggedTypes() noexcept {
	
	[mNSView unregisterDraggedTypes];
}



void GrComponent::_setSize(r64_t width, r64_t height) noexcept {
	
	if (width != mRect.mWidth || height != mRect.mHeight) {
		mRect.mWidth = width;
		mRect.mHeight = height;
	}
}


// TODO: raus???
void GrComponent::initUiColors() noexcept {
	
	GrRGB color(0, 157, 203, 255);
	GrRGB viewColor(49, 56, 63, 255);
	GrRGB iBeamColor(0, 157, 203, 255);


	setUiColor(Gr::UI_COLOR_VIEW, viewColor);

	
	// Label
	
	setUiColor(Gr::UI_COLOR_LABEL, viewColor, GrRGB::gWhite, 0.5f);
	
	
	// Line
	
	setUiColor(Gr::UI_COLOR_LINE, viewColor, GrRGB::gBlack, 0.1f);
	
	
	// Focus frame

	setUiColor(Gr::UI_COLOR_FOCUS_FRAME, color, viewColor, 0.6f);
	
	
	
	// BG, FG
	
	setUiColor(Gr::UI_COLOR_BG, viewColor, GrRGB::gWhite, 0.1f);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
	setUiColor(Gr::UI_COLOR_BG_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.18f);
	color *= 1.25f;
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
	
	setUiColor(Gr::UI_COLOR_FG, viewColor, GrRGB::gWhite, 0.85f);
	setUiColor(Gr::UI_COLOR_FG_SELECTED, viewColor, GrRGB::gWhite, 0.95f);
	setUiColor(Gr::UI_COLOR_FG_HIGHLIGHTED, GrRGB::gWhite);
	setUiColor(Gr::UI_COLOR_FG_SELECTED_HIGHLIGHTED, GrRGB::gWhite);
	
	
	// TextField
	
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG_FOCUSED, viewColor, GrRGB::gWhite, 0.1f);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG_SELECTED, GrRGB::gWhite);
	
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG, viewColor, GrRGB::gWhite, 0.7f);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG_FOCUSED, viewColor, GrRGB::gWhite, 0.9f);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG_SELECTED, 0.1f);

	setUiColor(Gr::UI_COLOR_TEXTFIELD_IBEAM, iBeamColor);

	
	
	// Title
	
	setUiColor(Gr::UI_COLOR_TITLE_BG, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_HIGHLIGHTED, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED_HIGHLIGHTED, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_DISBALED, viewColor, GrRGB::gBlack, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED_DISBALED, viewColor, GrRGB::gBlack, 0.1f);
	
	setUiColor(Gr::UI_COLOR_TITLE_FG, viewColor, GrRGB::gWhite, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED, viewColor, GrRGB::gWhite, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_DISBALED, viewColor, GrRGB::gWhite, 0.25f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED_DISBALED, viewColor, GrRGB::gWhite, 0.25f);
	
	setUiColor(Gr::UI_COLOR_MARKER, color);
	
	setUiColor(Gr::UI_COLOR_SWITCH, 0);	// TODO:!!!!!!
	setUiColor(Gr::UI_COLOR_SWITCH_SELECTED, 0);
	setUiColor(Gr::UI_COLOR_SWITCH_HIGHLIGHTED, 0);
	setUiColor(Gr::UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED, 0);
	
	setUiColor(Gr::UI_COLOR_TRACK, viewColor, GrRGB::gBlack, 0.3f);
	setUiColor(Gr::UI_COLOR_HANDLE, viewColor, GrRGB::gWhite, 0.75f);
	setUiColor(Gr::UI_COLOR_INDICATOR, viewColor, GrRGB::gWhite, 0.15f);
	
	
	// Editor
	
	setUiColor(Gr::UI_COLOR_EDITOR_BG, viewColor, GrRGB::gBlack, 0.4f);
	setUiColor(Gr::UI_COLOR_EDITOR_FG, viewColor, GrRGB::gWhite, 0.75f);
	setUiColor(Gr::UI_COLOR_EDITOR_COLOR1, 0.2f, 0.4f, 0.8f);	// TODO:!!!!!
	setUiColor(Gr::UI_COLOR_EDITOR_COLOR2, 0.2f, 0.8f, 0.4f);
	
	
	// Grid
	
	setUiColor(Gr::UI_COLOR_GRID, viewColor, GrRGB::gWhite, 0.06f);
	setUiColor(Gr::UI_COLOR_SUBGRID, viewColor, GrRGB::gWhite, 0.03f);


	//
	
	setUiColor(Gr::UI_COLOR_DISPLAY_BG, viewColor, GrRGB::gBlack, 0.5f);
	setUiColor(Gr::UI_COLOR_DISPLAY_TEXT, 0, 1, 0);
	setUiColor(Gr::UI_COLOR_DISPLAY_BORDER, 0, 0, 1);
	
	setUiColor(Gr::UI_COLOR_WAVE_BG, viewColor, GrRGB::gBlack, 0.4f);
	setUiColor(Gr::UI_COLOR_WAVE_BG_SELECTED, viewColor, GrRGB::gBlack, 0.2f);
	setUiColor(Gr::UI_COLOR_WAVE, color);
}



void GrComponent::initUiColors(const GrRGB &viewColor, const GrRGB &bgColor, const GrRGB &fgColor, const GrRGB &selectedBGColor, const GrRGB &selectedFGColor, const GrRGB &textFieldBGColor, const GrRGB &textFieldFGColor, const GrRGB &textFieldFocusBGColor, const GrRGB &textFieldFocusFGColor, const GrRGB &selectionBGColor, const GrRGB &selectionFGColor, const GrRGB &editorColor) noexcept {
	
	// Set all colors based on a dark background color
	
	GrHSV bgColorHSV(bgColor);

	
	GrRGB bgSelected = selectedBGColor;
	GrRGB bgHighlighted = bgColor;
	bgHighlighted.scaleValue(1.4f);
	GrRGB bgSelectedHighligted = bgSelected;
	bgSelectedHighligted.scaleValue(1.4f);
	GrRGB bgDisabled(bgColor, bgColor, 0.65f);
	GrRGB bgSelectedDisabled(bgSelected, bgColor, 0.65f);
	
	GrRGB fgSelected = selectedFGColor;
	GrRGB fgHighlighted = fgColor;
	fgHighlighted.scaleValue(1.4f);
	GrRGB fgSelectedHighligted = fgSelected;
	fgSelectedHighligted.scaleValue(1.4f);
	
	
	GrRGB switchNormal(0.5f);
	GrRGB switchSelected(0, 0.5f, 0.7f);
	GrRGB switchHighlighted = switchSelected;
	switchHighlighted.scaleValue(1.15f);
	GrRGB switchSelectedHighlighted = switchSelected;
	switchSelectedHighlighted.scaleValue(1.15f);
	
	GrRGB track = bgColor;
	GrRGB handle = fgColor;
	GrRGB indicator = selectedBGColor;
	
	GrRGB editorBG = editorColor;
	GrRGB editorFG = fgColor;
	
	
	GrRGB displayBG(0.05f, 0.2f, 0.16f);
	GrRGB displayText = displayBG;
	displayText.scaleValue(0.2f);
	GrRGB displayBorder = displayBG;
	displayText.scaleValue(0.6);
	
	
	setUiColor(Gr::UI_COLOR_VIEW, viewColor);
	
	
	// Label
	
	setUiColor(Gr::UI_COLOR_LABEL, bgColor, fgColor, 0.6f);
	
	
	// Line
	
	setUiColor(Gr::UI_COLOR_LINE, bgColor, fgColor, 0.15f);
	
	
	// BG, FG
	
	setUiColor(Gr::UI_COLOR_BG, bgColor);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, bgSelected);
	setUiColor(Gr::UI_COLOR_BG_HIGHLIGHTED, bgHighlighted);
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, bgSelectedHighligted);
	
	setUiColor(Gr::UI_COLOR_FG, fgColor);
	setUiColor(Gr::UI_COLOR_FG_SELECTED, fgSelected);
	setUiColor(Gr::UI_COLOR_FG_HIGHLIGHTED, fgHighlighted);
	setUiColor(Gr::UI_COLOR_FG_SELECTED_HIGHLIGHTED, fgSelectedHighligted);
	
	
	// TextField
	
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG, textFieldBGColor);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG_FOCUSED, textFieldFocusBGColor);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_BG_SELECTED, selectionBGColor);
	
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG, textFieldFGColor);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG_FOCUSED, textFieldFocusFGColor);
	setUiColor(Gr::UI_COLOR_TEXTFIELD_FG_SELECTED, selectionFGColor);
	
	setUiColor(Gr::UI_COLOR_TEXTFIELD_IBEAM, 0.9f, 0.4f, 0);
	
	
	// Title
	
	setUiColor(Gr::UI_COLOR_TITLE_BG, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_HIGHLIGHTED, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED_HIGHLIGHTED, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_DISBALED, 0.1f);
	setUiColor(Gr::UI_COLOR_TITLE_BG_SELECTED_DISBALED, 0.1f);
	
	setUiColor(Gr::UI_COLOR_TITLE_FG, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_HIGHLIGHTED, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED_HIGHLIGHTED, 0.5f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_DISBALED, 0.3f);
	setUiColor(Gr::UI_COLOR_TITLE_FG_SELECTED_DISBALED, 0.3f);
	
	setUiColor(Gr::UI_COLOR_MARKER, 0, 0.5f, 0.7f);
	
	setUiColor(Gr::UI_COLOR_SWITCH, switchNormal);
	setUiColor(Gr::UI_COLOR_SWITCH_SELECTED, switchSelected);
	setUiColor(Gr::UI_COLOR_SWITCH_HIGHLIGHTED, switchHighlighted);
	setUiColor(Gr::UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED, switchSelectedHighlighted);
	
	setUiColor(Gr::UI_COLOR_TRACK, 0.2f);
	setUiColor(Gr::UI_COLOR_HANDLE, 0.6f);
	setUiColor(Gr::UI_COLOR_INDICATOR, 0.5f);
	
	
	// Editor
	
	setUiColor(Gr::UI_COLOR_EDITOR_BG, editorBG);
	setUiColor(Gr::UI_COLOR_EDITOR_FG, editorFG);
	setUiColor(Gr::UI_COLOR_EDITOR_COLOR1, GrHSV(210.0f / 360, 0.75f, 0.8f));
	setUiColor(Gr::UI_COLOR_EDITOR_COLOR2, 0.7f, 0.5f, 0.15f);


	// Grid
	
	setUiColor(Gr::UI_COLOR_GRID, editorBG, editorFG, 0.15f);
	setUiColor(Gr::UI_COLOR_SUBGRID, editorBG, editorFG, 0.06f);
	
	setUiColor(Gr::UI_COLOR_DISPLAY_BG, displayBG);
	setUiColor(Gr::UI_COLOR_DISPLAY_TEXT, displayText);
	setUiColor(Gr::UI_COLOR_DISPLAY_BORDER, displayBorder);
	
	setUiColor(Gr::UI_COLOR_WAVE_BG, editorBG);
	setUiColor(Gr::UI_COLOR_WAVE_BG_SELECTED, editorBG);
	setUiColor(Gr::UI_COLOR_WAVE, GrHSV(190.0f / 360, 0.8f, 0.9f));
}



gr_err_t GrComponent::savePDF(const GrString &filePath) noexcept {
    
    NSView *nsView = this->nsView();
    NSString *pdfFilePath = filePath.nsString();

    NSData *pdfData = [nsView dataWithPDFInsideRect:[nsView bounds]];
    if (pdfData) {
    
        NSError *error;
        BOOL success = [pdfData writeToFile:pdfFilePath options:NSDataWritingAtomic error:&error];
        if (!success) {
            NSLog(@"Error: %@", [error localizedDescription]);
        }
    } else {
        NSLog(@"Error: Failed to create PDF data from NSView");
    }

    return Gr::SUCCESS;
}
