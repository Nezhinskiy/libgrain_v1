//
//  GrComponent.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#ifndef __GrComponent_h__
#define __GrComponent_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrFix.h"
#include "GrArray.h"
#include "GrEvent.h"
#include "GrRect.h"
#include "GrDimension.h"
#include "GrLine.h"
#include "GrBorder.h"
#include "GrFont.h"
#include "GrColorSet.h"
#include "GrString.h"
#include "GrApp.h"
#include "GrNSView.h"
#include "GrParamSetupData.h"



typedef void (*GrComponentAction)(GrComponent *component, i32_t tag, void *infoPtr);
typedef void (*GrComponentDrawFunction)(GrComponent *component, void *infoPtr);
typedef void (*GrComponentHandleEventFunction)(GrComponent *component, void *infoPtr, const GrEvent &event);



class GrGraphicContext;
class GrLook;
class GrEvent;
class GrView;
class GrLabel;
class GrTextField;
class GrColorWell;
class GrGradient;

@class GrNSView;



class GrComponentText {

public:
	enum {
		MAX_TEXT_LENGTH = 200
	};

	GrRGB mColor;
	GrRectd mRect;
	GrFont *mFont = nullptr;
	r32_t mAlpha = 1.0f;
	GrAlignment mAlignment = GrAlignment::Center;
	char mText[MAX_TEXT_LENGTH + 1];
	
	GrComponentText() noexcept;
	GrComponentText(const char *text, const GrRectd &rect, GrFont *font, const GrRGB &color, r32_t alpha = 1, GrAlignment alignment = GrAlignment::Center) noexcept;
	void set(const char *text, const GrRectd &rect, GrFont *font, const GrRGB &color, r32_t alpha = 1, GrAlignment alignment = GrAlignment::Center) noexcept;
	
	void draw(GrGraphicContext &gc) noexcept;
};



class GrComponentColor {

public:
	i32_t mIndex = -1;	// Unknown
	GrRGB mColor;


	GrComponentColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept {
		
		mIndex = index;
		mColor.set(r, g, b);
	}
	
	
	GrComponentColor(i32_t index, const GrRGB &rgb) noexcept {

		mIndex = index;
		mColor = rgb;
	}
};



class GrComponent : public GrOb {
    
public:
    enum class ActionType  {
        None = 0,
        StateChanged,
        ViewportChanged
    };
    
    enum class DraggedType {
        Undefined = 0,
        String,
        Filenames,
        TIFF,
        RTF,
        TabularText,
        Font,
        Ruler,
        Color,
        RTFD,
        HTML,
        URL,
        PDF
    };
    
    
protected:
    GrComponentType mComponentType = GrComponentType::Undefined;
    GrComponent *mParent = nullptr;
    GrLook *mLook = nullptr;
    GrRectd mRect = GrRectd(0.0, 0.0, 100.0, 100.0);    //!< Position and size of component in view
    
    GrAlignment mEdgeAlignment = GrAlignment::Zero;
    r64_t mEdgeDistances[4] = { 0.0 };
    r64_t mBorderSize = 0.0;
    r64_t mRadius = 0.0;
    r64_t mRadiusFactors[4] = { 1.0, 1.0, 1.0, 1.0 };
    GrBorderd mPadding = { 0.0 };
    GrDimensiond mMaxDimension = { 1000000.0, 1000000.0 };
    
    r32_t mOpacity = 1.0f;
    i32_t mTag = 0;
    
    bool mFlippedView = true;
    bool mAcceptsFirstMouse = true;
    bool mHandlesMouseMoved = true;
    bool mFillBGFlag = true;
    bool mVisibility = true;
    bool mEnabled = true;
    bool mSelected = false;
    bool mHighlighted = false;
    bool mDelayed = true;
    bool mEditable = false;
    bool mToggleMode = false;
    bool mNumberMode = false;
    bool mCanGetFocus = false;
    bool mContinuousUpdate = true;
    bool mDragEntered = false;
    bool mSimpleMode = false;
    
    GrColorSet mColorSet;
    
    GrString *mText = nullptr;
    GrAlignment mTextAlignment = GrAlignment::Center;
    r64_t mTextYOffset = 0.0;
    
    GrFont *mFont = nullptr;
    GrGradient *mGradient = nullptr;
    
    
    // Mouse
    
    i32_t mMouseMode = 0;
    bool mMousePrecisionMode = false;
    
    bool mMouseInView = false;
    bool mNeedsRedrawAtMouseEnterAndExit = false;
    bool mModifiedWhileMouseDrag = false;
    bool mModifiedSinceMouseDown = false;
    
    
    GrTextField *mTextField = nullptr;
    GrLabel *mLabel = nullptr;
    GrColorWell *mColorWell = nullptr;
    GrComponent *mReceiverComponent = nullptr;
    GrComponent *mPreviousKeyComponent = nullptr;
    GrComponent *mNextKeyComponent = nullptr;
    
    
    GrComponentAction mAction = nullptr;
    void *mActionInfoPtr = nullptr;
    
    GrComponentDrawFunction _mDrawFunction = nullptr;
    void * _mDrawFunctionInfoPtr = nullptr;
    GrComponentHandleEventFunction _mHandleEventFunction = nullptr;
    void * _mHandleEventFunctionInfoPtr = nullptr;
    
    
    ActionType _mActionType = ActionType::None;
    
    NSView *mNSView = nil;
    
    
public:
    GrComponent() noexcept {}
    GrComponent(const GrRectd &rect) noexcept : GrComponent(rect, 0) {}
    GrComponent(const GrRectd &rect, i32_t tag) noexcept;
    virtual ~GrComponent() noexcept;
    
    
    virtual const char *className() const noexcept { return "GrComponent"; }
    
    static GrComponent *addComponentToView(GrComponent *component, GrView *view);
    
    
    void initCustomComponent() noexcept;
    
    GrComponentType componentType() { return mComponentType; }
    
    
    virtual void updateBeforeDrawing(const GrRectd &dirtyRect) noexcept {}
    virtual void draw(const GrRectd &dirtyRect) noexcept {}
    virtual void drawFocusFrame(GrGraphicContext &gc) noexcept;
    virtual void drawDebugFrame(GrGraphicContext &gc) noexcept;
    virtual void drawDragRect(GrGraphicContext &gc, const GrRectd &rect) noexcept;
    virtual void drawCenteredMessage(GrGraphicContext &gc, const char *message, const GrFont *font, const GrRGB &color) noexcept;
    
    virtual void needsDisplay() const noexcept { [mNSView setNeedsDisplay:YES]; }
    virtual void forcedDisplay() const noexcept;
    
    virtual GrRectd infoRectAtPos(const GrVec2d &pos, r64_t width, r64_t height) const noexcept;
    virtual GrRectd drawInfoRectAtPos(GrGraphicContext &gc, const GrVec2d &pos, r64_t width, r64_t height, const GrRGB &color, r32_t alpha = 0.7f) noexcept;
    virtual void drawInfoRectAtPos(GrGraphicContext &gc, const char *text, const GrRectd &rect, const GrFont *font, const GrRGB &fillColor, const GrRGB &textColor, r32_t alpha = 0.7f) noexcept;
    
    virtual i32_t radioGroup() const noexcept { return INT32_MIN; }
    virtual i32_t radioValue() const noexcept { return INT32_MIN; }
    virtual bool doesDrawAsButton() const noexcept { return false; }
    
    virtual GrRGB color() const noexcept { return GrRGB(); }
    
    virtual void transmit() noexcept {
        if (mReceiverComponent)
            mReceiverComponent->setByComponent(this);
    }
    
    virtual void geometryChanged() noexcept {}
    virtual void parentGeometryChanged() noexcept;
    
    virtual bool setEnabled(bool enabled) noexcept;
    virtual void setSelected(bool selected) noexcept { mSelected = selected; needsDisplay(); }
    virtual void setNumberMode(bool mode) noexcept { mNumberMode = mode; }
    
    virtual void setCanGetFocus(bool canGetFocus) noexcept { mCanGetFocus = canGetFocus; }
    virtual void setContinuousUpdate(bool continuousUpdate) noexcept { mContinuousUpdate = continuousUpdate; }
    
    virtual void stepNumber(bool useBigStep, bool negative) noexcept {}
    virtual void setHighlighted(bool highlighted) noexcept;
    
    virtual void setRadioGroup(i32_t radioGroup) noexcept {}
    virtual void setRadioValue(i32_t radioValue) noexcept {}
    virtual void setDrawAsButton(bool drawAsButton) noexcept {}
    virtual void setColor(const GrRGB &color) noexcept {}
    
    virtual void setLabel(GrLabel *label) noexcept { mLabel = label; }
    virtual void setTextField(GrTextField *textField) noexcept { mTextField = textField; }
    virtual void setColorWell(GrColorWell *colorWell) noexcept { mColorWell = colorWell; }
    virtual void setReceiverComponent(GrComponent *component) noexcept { mReceiverComponent = component; }
    virtual void deselectRadioGroup(i32_t radioGroup) noexcept {}
    
    virtual NSView *nsView() const noexcept { return mNSView; }
    
    
    virtual void handleEvent(const GrEvent &event) noexcept;
    virtual void updateAtMouseDown(const GrEvent &event) noexcept {}
    virtual void handleMouseDown(const GrEvent &event) noexcept {}
    virtual void handleMouseDrag(const GrEvent &event) noexcept {}
    virtual void handleMouseUp(const GrEvent &event) noexcept {}
    virtual void handleRightMouseDown(const GrEvent &event) noexcept {}
    virtual void handleRightMouseDrag(const GrEvent &event) noexcept {}
    virtual void handleRightMouseUp(const GrEvent &event) noexcept {}
    virtual void handleMouseEntered(const GrEvent &event) noexcept {}
    virtual void handleMouseExited(const GrEvent &event) noexcept {}
    virtual void handleMouseMoved(const GrEvent &event) noexcept {}
    
    virtual void handleScrollWheel(const GrEvent &event) noexcept {
        if (mParent) mParent->handleScrollWheel(event);
    }
    virtual void handleMagnification(const GrEvent &event) noexcept {
        if (mParent) mParent->handleMagnification(event);
    }
    virtual void handleRotation(const GrEvent &event) noexcept {
        if (mParent) mParent->handleRotation(event);
    }
    virtual void handleKeyDown(const GrEvent &event) noexcept {
        if (mParent) mParent->handleKeyDown(event);
    }
    
    virtual void handleDraggingEntered() noexcept {}
    virtual void handleDraggingExited() noexcept {}
    virtual void handleDraggingUpdated() noexcept {}
    
    virtual void becomeFirstResponder() noexcept {}
    virtual void resignFirstResponder() noexcept {}
    virtual void insertText(const char *text) noexcept {}
    
    virtual r64_t directionalPos(const GrVec2d &pos, bool horizontal) const noexcept {
        return horizontal ? pos.mX : (mFlippedView ? mRect.mHeight - pos.mY : pos.mY);
    }
    
    virtual GrFix value() const noexcept { return GrFix(); }
    virtual bool setValue(const GrFix &value) noexcept { return false; }
    virtual void setValueRange(const GrFix &min, const GrFix &max) noexcept {}
    virtual i32_t valueAsInt32() const noexcept { return 0; }
    virtual r64_t valueAsReal64() const noexcept { return 0; }
    
    virtual bool setValueInt(i32_t value) noexcept { return setValue(GrFix(value)); }
    virtual bool setValueReal(r64_t value) noexcept { return setValue(GrFix(value)); }
    
    
    virtual bool hit(const GrVec2d &pos) noexcept;
    virtual bool hit(const GrEvent &event) noexcept;
    
    virtual void fireAction() noexcept;
    virtual void fireActionAndDisplay() noexcept;
    virtual void updateRepresentations() noexcept;
    
    virtual void setByComponent(GrComponent *component) noexcept {}
    
    virtual void filesDropped(const GrStringList &pathList) noexcept {}
    
    
    virtual i32_t printChildComponents(i32_t counter) noexcept { return counter; }    // For debugging purposes
    virtual bool hasDescendant(const GrComponent *component) const noexcept { return false; }
    
    
    
    // Get
    
    bool isFlippedView() const noexcept { return mFlippedView; }
    bool acceptsFirstMouse() const noexcept { return mVisibility ? mAcceptsFirstMouse : false; }
    bool isHandlingMouseMoved() const noexcept { return mHandlesMouseMoved; }
    bool isView() const noexcept { return mComponentType == GrComponentType::View; }
    bool isSplitView() const noexcept { return mComponentType == GrComponentType::SplitView; }
    bool isScrollView() const noexcept { return mComponentType == GrComponentType::ScrollView; }
    bool isLabel() const noexcept { return mComponentType == GrComponentType::Label; }
    bool isButton() const noexcept { return mComponentType == GrComponentType::Button; }
    bool isCheckBox() const noexcept { return mComponentType == GrComponentType::CheckBox; }
    bool isTextField() const noexcept { return mComponentType == GrComponentType::TextField; }
    bool isSlider() const noexcept { return mComponentType == GrComponentType::Slider; }
    bool isColorWell() const noexcept { return mComponentType == GrComponentType::ColorWell; }
    bool isColorWheel() const noexcept { return mComponentType == GrComponentType::ColorWheel; }
    bool hasText() const noexcept { return mText ? mText->length() > 0 : false; }
    bool hasFont() const noexcept { return mFont; }
    bool hasGradient() const noexcept { return mGradient != nullptr; }
    bool isHidden() const noexcept { return !mVisibility; }
    bool isVisible() const noexcept { return mVisibility; }
    bool shouldFillBG() const noexcept { return mFillBGFlag; }
    bool isOpaque() const noexcept { return mOpacity > 0.999f; }
    bool isTransparent() const noexcept { return mOpacity < 1.0f; }
    bool isInvisible() const noexcept { return mOpacity < 0.001f; }
    bool isEnabled() const noexcept { return mEnabled; }
    bool isSelected() const noexcept { return mSelected; }
    bool isToggleMode() const noexcept { return mToggleMode; }
    bool isNumberMode() const noexcept { return mNumberMode; }
    bool canGetFocus() const noexcept {
        return mVisibility && mCanGetFocus && mEnabled && mRect.mWidth > 0.0 && mRect.mHeight > 0.0;
    }
    bool isContinuousUpdate() const noexcept { return mContinuousUpdate; }
    bool isHighlighted() const noexcept { return mHighlighted; }
    bool isDelayed() const noexcept { return mDelayed; }
    bool isEditable() const noexcept { return mEditable; }
    bool isDragEntered() const noexcept { return mDragEntered; }
    bool isSimpleMode() const noexcept { return mSimpleMode; }
    bool isHorizontal() const noexcept { return mRect.isHorizontal(); }
    bool isVertical() const noexcept { return mRect.isVertical(); }
    bool hasAction() const noexcept { return mAction != nullptr; }
    bool isMouseInView() const noexcept { return mMouseInView; }
    bool shouldRedrawAtMouseEnterAndExit() const noexcept { return mNeedsRedrawAtMouseEnterAndExit; }
    
    bool isKeyComponent() const noexcept;
    
    bool actionChangedState() const noexcept { return _mActionType == ActionType::StateChanged; }
    bool actionChangedViewport() const noexcept { return _mActionType == ActionType::ViewportChanged; }
    
    
    
    
    i32_t tag() const noexcept { return mTag; }
    r32_t opacity() const noexcept { return mOpacity; }
    
    GrRectd rect() const noexcept { return mRect; }
    bool isRectUsable() const noexcept { return mRect.usable(); }
    GrRectd boundsRect() const noexcept { return GrRectd(mRect.mWidth, mRect.mHeight); }
    GrRectd contentRect() const noexcept {
        return GrRectd(mPadding.mLeft, mPadding.mTop, mRect.mWidth - mPadding.width(), mRect.mHeight - mPadding.height());
    }
    
    GrRectd rectInRoot() const noexcept {
        GrComponent *root = this->root();
        if (root) {
            NSRect nsRect = [mNSView convertRect: mRect.nsRect() toView: root->mNSView];
            return GrRectd(nsRect);
        }
        return GrRectd();
    }
    
    
    r64_t contentHeight() const noexcept { return mRect.mHeight - mPadding.mTop - mPadding.mBottom; }
    r64_t contentWidth() const noexcept { return mRect.mWidth - mPadding.mLeft - mPadding.mRight; }
    
    
    r64_t x() const noexcept { return mRect.mX; }
    r64_t y() const noexcept { return mRect.mY; }
    r64_t width() const noexcept { return mRect.mWidth; }
    r64_t height() const noexcept { return mRect.mHeight; }
    GrDimensiond dimension() const noexcept { return GrDimensiond(mRect.mWidth, mRect.mHeight); }
    r64_t size(bool vertical) const noexcept { return vertical ? mRect.mHeight : mRect.mWidth; }
	r64_t aspectRatio() const noexcept { return mRect.mWidth != 0.0 ? mRect.mHeight / mRect.mWidth : 1; }
	r64_t shortSide() const noexcept { return mRect.shortSide(); }
	r64_t longSide() const noexcept { return mRect.longSide(); }
	virtual GrVec2d center() const noexcept { return GrVec2d(mRect.mWidth * 0.5, mRect.mHeight * 0.5); }
	r64_t centerX() const noexcept { return mRect.mWidth * 0.5; }
	r64_t centerY() const noexcept { return mRect.mHeight * 0.5; }

	r64_t radius() const noexcept { return mRadius; }
	r64_t cornerRadius(i32_t cornerIndex) const noexcept {
		return cornerIndex > 0 && cornerIndex < 4 ? mRadius * mRadiusFactors[cornerIndex] : mRadius;
	}
	r64_t borderSize() const noexcept { return mBorderSize; }
	GrBorderd padding() const noexcept { return mPadding; }
    r64_t maxWidth() const noexcept { return mMaxDimension.mWidth; }
    r64_t maxHeight() const noexcept { return mMaxDimension.mHeight; }
    GrDimensiond maxDimension() const noexcept { return mMaxDimension; }

	r64_t angleAtPos(const GrVec2d &pos, const GrVec2d &center) const noexcept {
		r64_t y = mFlippedView ? center.mY - pos.mY : pos.mY - center.mY;
		return atan2(pos.mX - center.mX, y) * 180.0 / M_PI + 180.0;
	}

	GrVec2d screenPos() const noexcept;


	i32_t mouseMode() const noexcept { return mMouseMode; }
		
	r64_t mouseX() const noexcept {
		NSPoint mousePosition = [[mNSView window] mouseLocationOutsideOfEventStream];
		return [mNSView convertPoint:mousePosition fromView:nil].x;
	}

	r64_t mouseY() const noexcept {
		NSPoint mousePosition = [[mNSView window] mouseLocationOutsideOfEventStream];
		return [mNSView convertPoint:mousePosition fromView:nil].y;
	}
		
	GrVec2d mousePos() const noexcept {
		NSPoint mousePosition = [[mNSView window] mouseLocationOutsideOfEventStream];
		return GrVec2d([mNSView convertPoint:mousePosition fromView:nil]);
	}

	GrVec2d mousePosInRoot() const noexcept {
		GrComponent *root = this->root();
		if (root) {
			NSPoint mousePosition = [[mNSView window] mouseLocationOutsideOfEventStream];
			return GrVec2d([root->mNSView convertPoint:mousePosition fromView:nil]);
		}
		return GrVec2d();
	}

		
	GrComponent *parent() const noexcept { return mParent; }
	GrComponent *parentsParent() const noexcept { return mParent ? mParent->parent() : nullptr; }
	GrComponent *root() const noexcept {

		GrComponent *c = (GrComponent *)this;
		while (c->parent()) {
			c = c->parent();
		}
			   
		return c;
	}
		
	GrLook *look() const noexcept { return mLook; }

	const char *textUtf8() const noexcept { return mText ? mText->utf8() : ""; }
	i32_t textLength() const noexcept { return mText ? mText->length() : 0; }
	GrAlignment textAlignment() const noexcept { return mTextAlignment; }
	r64_t textYOffset() const noexcept { return mTextYOffset; }

	GrFont *font() const noexcept { return mFont != nullptr ? mFont : GrApp::defaultUiFont(); }
	GrGradient *gradient() const noexcept { return mGradient; }

	GrLabel *label() const noexcept { return mLabel; }
	GrTextField *textField() const noexcept { return mTextField; }
	GrComponent *receiver() const noexcept { return mReceiverComponent; }

	GrNSView *nsParentView() const noexcept { return (GrNSView *)[mNSView superview]; }
	NSRect nsRect() const noexcept { return mRect.nsRect(); }
	NSWindow *nsWindow() const noexcept { return [nsView() window]; };


	// Set

	void setFlippedView(bool flippedView ) noexcept { mFlippedView = flippedView; }
	void setAcceptsFirstMouse(bool acceptsFirstMouse ) noexcept { mAcceptsFirstMouse = acceptsFirstMouse; }
	void setHandlesMouseMoved(bool handlesMouseMoved ) noexcept { mHandlesMouseMoved = handlesMouseMoved; }

	void setVisibility(bool visibility) noexcept;
	void hide() noexcept { setVisibility(false); }
	void show() noexcept { setVisibility(true); }

	void setLook(GrLook *look) noexcept { mLook = look; needsDisplay(); }
	void setFillBGFlag(bool fillBGFlag) noexcept { mFillBGFlag = fillBGFlag; needsDisplay(); }
	void setDragEntered(bool dragEntered) noexcept { mDragEntered = dragEntered; }
	void setSimpleMode(bool simpleMode) noexcept { mSimpleMode = simpleMode; }

	void setRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void setRect(const GrRectd &rect) noexcept;
	void setPosition(r64_t x, r64_t y) noexcept;
	virtual void setDimensions(r64_t width, r64_t height) noexcept;
		
		
	void setEdgeAligned() noexcept;
	void setEdgeAligned(GrAlignment alignment, r64_t topDistance, r64_t rightDistance, r64_t bottomDistance, r64_t leftDistance) noexcept;

	void setTag(i32_t tag) noexcept { mTag = tag; }

	void setText(const char *text) noexcept;
    void setText(const GrString &text) noexcept;
	void setFont(const GrFont *font) noexcept;
	void useAppSmallFont() noexcept { setFont(GrApp::smallUiFont()); }
    void useAppTitleFont() noexcept { setFont(GrApp::titleUiFont()); }

	void setRadius(r64_t radius) noexcept { mRadius = radius; needsDisplay(); }
	void setRadiusFactor(i32_t cornerIndex, r64_t factor) noexcept {
		if (cornerIndex > 0 && cornerIndex < 4) {
			mRadiusFactors[cornerIndex] = factor;
			needsDisplay();
		}
	}

	void setBorderSize(r64_t borderSize) noexcept { mBorderSize = borderSize; needsDisplay(); }
	void setPadding(r64_t padding) noexcept { mPadding.set(padding); geometryChanged(); needsDisplay(); }
    void setMaxDimension(const r64_t value) noexcept { mMaxDimension.set(value); geometryChanged(); needsDisplay(); }
    void setMaxDimension(r64_t maxWidth, r64_t maxHeight) noexcept { mMaxDimension.set(maxWidth, maxHeight); geometryChanged(); needsDisplay(); }
	void setPadding(GrBorderd padding) noexcept { mPadding = padding; geometryChanged(); needsDisplay(); }
	void setTextAlignment(GrAlignment textAlignment) noexcept { mTextAlignment = textAlignment; needsDisplay(); }
	void setTextYOffset(r64_t textYOffset) noexcept { mTextYOffset = textYOffset; needsDisplay(); }
	void setOpacity(r32_t opacity) noexcept { [mNSView setAlphaValue:opacity]; mOpacity = opacity; needsDisplay(); }
		
	static bool setEnabled(GrComponent *component, bool enabled) noexcept;
		
	bool enable() noexcept { return setEnabled(true); }
	bool disable() noexcept { return setEnabled(false); }
	void toggleEnabled() noexcept{ setEnabled(!mEnabled); }
		
	void select() noexcept { setSelected(true); }
	void deselect() noexcept { setSelected(false); }
	void deselectWithoutChecking() noexcept { mSelected = false; needsDisplay(); }
	void toggleSelection() noexcept { setSelected(!mSelected); }
	void setToggleMode(bool mode) noexcept { mToggleMode = mode; }
		
	void highlight() noexcept { setHighlighted(true); }
	void dehighlight() noexcept { setHighlighted(false); }

	void setDelayed(bool delayed) noexcept { mDelayed = delayed; }
	void setEditable(bool editable) noexcept { mEditable = editable; needsDisplay(); }
		
		
	void setNextKeyComponent(GrComponent *component) noexcept {

		mNextKeyComponent = component;
		if (component)
			component->mPreviousKeyComponent = this;

		if (!component)
			[mNSView setNextKeyView:nil];
		else
			[mNSView setNextKeyView:component->nsView()];
	}
		
	void setMouseMode(i32_t mouseMode ) noexcept { mMouseMode = mouseMode; }
		
	void setAction(GrComponentAction action) noexcept { setAction(action, nullptr); }
	void setAction(GrComponentAction action, void *infoPtr) noexcept {
		mAction = action;
		mActionInfoPtr = infoPtr;
	}
		
	void setToggleDebugInfoInViewsAction() noexcept { setAction(GrApp::toggleDebugInfoInViewsAction); }


	// UI Color

	bool isUiColorIndex(i32_t index) const noexcept;
	bool hasUiColor(i32_t index) const noexcept;
	void setUiColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept;
	void setUiColor(i32_t index, r32_t value) noexcept;
	void setUiColor(i32_t index, const GrRGB &color) noexcept;
	void setUiColor(i32_t index, const GrRGB &color1, const GrRGB &color2, r32_t mix) noexcept;
	void setUiColor(i32_t index, const GrHSV &color) noexcept;
    void setUiSelectedBGColor(const GrRGB &color) noexcept;
    void setUiSelectedFGColor(const GrRGB &color) noexcept;

		
		
	GrRGB uiColor(i32_t index) const noexcept;
	GrRGB uiViewColor() const noexcept { return uiColor(Gr::UI_COLOR_VIEW); }
	GrRGB uiLabelColor() const noexcept { return uiColor(Gr::UI_COLOR_LABEL); }

	virtual GrRGB uiFGColor(bool selected, bool highlighted) const noexcept;
	virtual GrRGB uiBGColor(bool selected, bool highlighted) const noexcept;
	
	GrRGB uiFGColor() const noexcept { return uiFGColor(mSelected, mHighlighted); }
	GrRGB uiBGColor() const noexcept { return uiBGColor(mSelected, mHighlighted); }
		
	virtual GrRGB uiTextFieldBGColor(bool selected) const noexcept;
	virtual GrRGB uiTextFieldFGColor(bool selected) const noexcept;

	GrRGB uiTrackColor() const noexcept { return uiColor(Gr::UI_COLOR_TRACK); }
	GrRGB uiIndicatorColor() const noexcept { return uiColor(Gr::UI_COLOR_INDICATOR); }
	GrRGB uiHandleColor() const noexcept { return uiColor(Gr::UI_COLOR_HANDLE); }
	GrRGB uiLineColor() const noexcept { return uiColor(Gr::UI_COLOR_LINE); }
	GrRGB uiEditorBGColor() const noexcept { return uiColor(Gr::UI_COLOR_EDITOR_BG); }


	// Diverse

	r64_t normalizedContentX(r64_t x) const noexcept {
		r64_t width = contentWidth();
		return width > 0.0 ? (x - mPadding.mLeft) / width : 0.0;
	}

	r64_t normalizedContentY(r64_t y) const noexcept {
		r64_t height = contentHeight();
		return height > 0.0 ? (y - mPadding.mBottom) / height : 0.0;
	}

		
	void _handleNSEvent(const NSView *nsView, const NSEvent *nsEvent) noexcept;
	void _interpretKeyEvents(const GrEvent &event) const noexcept;

		
	void registerDraggedTypes(const DraggedType *types) noexcept;
	void unregisterDraggedTypes() noexcept;
	
	void initUiColors() noexcept;
	void initUiColors(const GrRGB &viewColor,
					  const GrRGB &bgColor, const GrRGB &fgColor,
					  const GrRGB &selectedBGColor, const GrRGB &selectedFGColor,
					  const GrRGB &textFieldBGColor, const GrRGB &textFieldFGColor,
					  const GrRGB &textFieldFocusBGColor, const GrRGB &textFieldFocusFGColor,
					  const GrRGB &selectionBGColor, const GrRGB &selectionFGColor,
					  const GrRGB &editorColor) noexcept;


		
	// Utils

	void _setParent(GrComponent *parent) noexcept { mParent = parent; }
	void _setSize(r64_t width, r64_t height) noexcept;
	
	
	
	// Custom draw and event handling
	
	void setDrawFunction(GrComponentDrawFunction drawFunction, void *infoPtr = nullptr) noexcept {
		_mDrawFunction = drawFunction;
		_mDrawFunctionInfoPtr = infoPtr;
		needsDisplay();
	}

	bool hasDrawFunction() const noexcept { return _mDrawFunction; }

	void callDrawFunction() noexcept {
		if (hasDrawFunction())
			_mDrawFunction(this, _mDrawFunctionInfoPtr);
	}

	void setHandleEventFunction(GrComponentHandleEventFunction function, void *infoPtr = nullptr) noexcept {
		_mHandleEventFunction = function;
		_mHandleEventFunctionInfoPtr = infoPtr;
	}

	bool hasHandleEventFunction() const noexcept { return _mHandleEventFunction; }

	void callHandleEventFunction(const GrEvent &event) noexcept {
		_mHandleEventFunction(this, _mDrawFunctionInfoPtr, event);
	}
    
    virtual gr_err_t savePDF(const GrString &filePath) noexcept;
};



#endif  /* __GrComponent_h__ */
