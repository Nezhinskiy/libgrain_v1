//
//  GrEvent.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#ifndef __GrEvent_h__
#define __GrEvent_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrVec2.h"
#include "GrVec3.h"



class GrComponent;



enum GrKeyCode {

	Enter =	NSEnterCharacter,
	Backspace = NSBackspaceCharacter,
	Tab = NSTabCharacter,
	NewLine = NSNewlineCharacter,
	FormFeed = NSFormFeedCharacter,
	CarriageReturn = NSCarriageReturnCharacter,
	BackTab = NSBackTabCharacter,
	Delete = NSDeleteCharacter,
	LineSeparator = NSLineSeparatorCharacter,
	ParagraphSeparator = NSParagraphSeparatorCharacter,
	
	FunctionUpArrow = NSUpArrowFunctionKey,
	FunctionDownArrow = NSDownArrowFunctionKey,
	FunctionLeftArrow = NSLeftArrowFunctionKey,
	FunctionRightArrow = NSRightArrowFunctionKey,

	FunctionF1 = NSF1FunctionKey,
	FunctionF2 = NSF2FunctionKey,
	FunctionF3 = NSF3FunctionKey,
	FunctionF4 = NSF4FunctionKey,
	FunctionF5 = NSF5FunctionKey,
	FunctionF6 = NSF6FunctionKey,
	FunctionF7 = NSF7FunctionKey,
	FunctionF8 = NSF8FunctionKey,
	FunctionF9 = NSF9FunctionKey,
	FunctionF10 = NSF10FunctionKey,
	FunctionF11 = NSF11FunctionKey,
	FunctionF12 = NSF12FunctionKey,
	FunctionF13 = NSF13FunctionKey,
	FunctionF14 = NSF14FunctionKey,
	FunctionF15 = NSF15FunctionKey,
	FunctionF16 = NSF16FunctionKey,
	FunctionF17 = NSF17FunctionKey,
	FunctionF18 = NSF18FunctionKey,
	FunctionF19 = NSF19FunctionKey,
	FunctionF20 = NSF20FunctionKey,
	FunctionF21 = NSF21FunctionKey,
	FunctionF22 = NSF22FunctionKey,
	FunctionF23 = NSF23FunctionKey,
	FunctionF24 = NSF24FunctionKey,
	FunctionF25 = NSF25FunctionKey,
	FunctionF26 = NSF26FunctionKey,
	FunctionF27 = NSF27FunctionKey,
	FunctionF28 = NSF28FunctionKey,
	FunctionF29 = NSF29FunctionKey,
	FunctionF30 = NSF30FunctionKey,
	FunctionF31 = NSF31FunctionKey,
	FunctionF32 = NSF32FunctionKey,
	FunctionF33 = NSF33FunctionKey,
	FunctionF34 = NSF34FunctionKey,
	FunctionF35 = NSF35FunctionKey,

	FunctionInsert = NSInsertFunctionKey,

	FunctionDelete = NSDeleteFunctionKey,
	FunctionHome = NSHomeFunctionKey,
	FunctionBegin = NSEndFunctionKey,
	FunctionEnd = NSInsertFunctionKey,
	FunctionPageUp = NSPageUpFunctionKey,
	FunctionPageDown = NSPageDownFunctionKey,
	FunctionPrintScreen = NSPrintScreenFunctionKey,
	FunctionScrollLock = NSScrollLockFunctionKey,
	FunctionPause = NSPauseFunctionKey,

	FunctionSysReq = NSSysReqFunctionKey,
	FunctionBreak = NSBreakFunctionKey,
	FunctionReset = NSResetFunctionKey,
	FunctionStop = NSStopFunctionKey,
	FunctionMenu = NSMenuFunctionKey,
	FunctionUser = NSUserFunctionKey,
	FunctionSystem = NSSystemFunctionKey,
	FunctionPrint = NSPrintFunctionKey,
	FunctionClearLine = NSClearLineFunctionKey,

	FunctionClearDisplay = NSClearDisplayFunctionKey,
	FunctionInsertLine = NSInsertLineFunctionKey,
	FunctionDeleteLine = NSDeleteLineFunctionKey,
	FunctionInsertChar = NSInsertCharFunctionKey,
	FunctionDeleteChar = NSDeleteCharFunctionKey,
	FunctionPrev = NSPrevFunctionKey,
	FunctionNext = NSNextFunctionKey,
	FunctionSelect = NSSelectFunctionKey,
	FunctionExecute = NSExecuteFunctionKey,
	FunctionUndo = NSUndoFunctionKey,
	FunctionRedo = NSRedoFunctionKey,
	FunctionFind = NSFindFunctionKey,
	FunctionHelp = NSHelpFunctionKey,
	FunctionModeSwitch = NSModeSwitchFunctionKey
};


class GrEvent {

public:

	enum class EventType {
		Undefined = 0,
		MouseDown = 1,
		MouseDrag,
		MouseUp,
		MouseEntered,
		MouseExited,
		MouseMoved,
		RightMouseDown,
		RightMouseDrag,
		RightMouseUp,
		ScrollWheel,
		Magnification,
		SmartMagnification,
		Rotation,
		KeyDown,
	};
	

	enum {
		KeyMask_CapsLock = 0x1 << 0,
		KeyMask_Shift = 0x1 << 1,
		KeyMask_Control = 0x1 << 2,
		KeyMask_Alternate = 0x1 << 3,
		KeyMask_Command = 0x1 << 4,
		KeyMask_NumericPad = 0x1 << 5,
		KeyMask_Help = 0x1 << 6,
		KeyMask_Function = 0x1 << 7,
		
		KeyMask_ModifierKeys = (KeyMask_Shift | KeyMask_Control | KeyMask_Alternate | KeyMask_Command)
	};
	
	
	enum class DragDirection {
		Free = 0,
		Horizontal,
		Vertical
	};
	
private:
	EventType mEventType = EventType::Undefined;
	const NSEvent *mNSEvent = nil;
	GrVec2d mMousePos;
	r64_t mValue = 0.0;
	GrVec3d mDelta;
	u32_t mKeyMask = 0x0;
	i32_t mKeyCharactersCount = 0;
	i32_t mKeyChar = 0;
	bool mMouseDoubleClicked = false;
	bool mIgnore = false;
	
	static bool gMousePressed;
	static bool gRightMousePressed;
	static GrComponent *gComponent;
	static GrComponent *gPreviousComponent;
	static gr_time_t gTimeOfLastMouseClick;
	static GrVec2d gMouseDownPos;
	static i32_t gMouseDragCount;

	
public:
	GrEvent() noexcept {}
	GrEvent(const NSView *nsView, const NSEvent *nsEvent, GrComponent *component) noexcept;
	~GrEvent() noexcept;

	bool shouldBeIgnored() const noexcept { return mIgnore; }
	bool shouldBeHandled() const noexcept { return !mIgnore; }
	
	EventType getEventType() const noexcept { return mEventType; }
	const NSEvent *getNSEvent() const noexcept { return mNSEvent; }
	
	GrComponent *getComponent() const noexcept { return gComponent; }
	GrComponent *getPreviousComponent() const noexcept { return gPreviousComponent; }
	bool isMousePressed() const noexcept { return GrEvent::gMousePressed; }
	bool isMouseDoubleClicked() const noexcept { return mMouseDoubleClicked; }
	gr_time_t getTimeOfLastMouseClick() const noexcept { return gTimeOfLastMouseClick; }
	GrVec2d getMousePos() const noexcept { return mMousePos; }
	r64_t getMouseX() const noexcept { return mMousePos.mX; }
	r64_t getMouseY() const noexcept { return mMousePos.mY; }
	GrVec2d getMouseDownPos() const noexcept { return GrEvent::gMouseDownPos; }
	r64_t getMouseDownX() const noexcept { return GrEvent::gMouseDownPos.mX; }
	r64_t getMouseDownY() const noexcept { return GrEvent::gMouseDownPos.mY; }
	i32_t getMouseDragCount() const noexcept { return GrEvent::gMouseDragCount; }
	r64_t getDragZoomX(r64_t step) const noexcept;
	r64_t getDragZoomY(r64_t step, bool flipped = false) const noexcept;
	
	r64_t getMouseDragDeltaX() const noexcept { return mMousePos.mX - GrEvent::gMouseDownPos.mX; }
	r64_t getMouseDragDeltaY() const noexcept { return mMousePos.mY - GrEvent::gMouseDownPos.mY; }
	GrVec2d getMouseDragDelta() const noexcept { return GrVec2d(getMouseDragDeltaX(), getMouseDragDeltaY()); }
	r64_t getMouseDragDistance() const noexcept { return mMousePos.distance(GrEvent::gMouseDownPos); }
	DragDirection getDragDirection() const noexcept;
	
	r64_t getValue() const noexcept { return mValue; }
	GrVec3d getDelta() const noexcept { return mDelta; }
	r64_t getDeltaX() const noexcept { return mDelta.mX; }
	r64_t getDeltaY() const noexcept { return mDelta.mY; }
	r64_t getDeltaZ() const noexcept { return mDelta.mZ; }
	u32_t getKeyMask() const noexcept { return mKeyMask; }
	i32_t getKeyCharactersCount() const noexcept { return mKeyCharactersCount; }
	i32_t getKeyChar() const noexcept { return mKeyChar; }

	bool isSingleKeyChar() const noexcept { return getKeyCharactersCount() == 1; }

	bool isMouseDown() const noexcept { return mEventType == EventType::MouseDown; }
	bool isMouseUp() const noexcept { return mEventType == EventType::MouseUp; }
	bool isMouseDrag() const noexcept { return mEventType == EventType::MouseDrag; }
	
	bool isAltPressed() const noexcept { return mKeyMask & KeyMask_Alternate; }
	bool isControlPressed() const noexcept { return mKeyMask & KeyMask_Control; }
	bool isShiftPressed() const noexcept { return mKeyMask & KeyMask_Shift; }
	bool isCommandPressed() const noexcept { return mKeyMask & KeyMask_Command; }
	bool isCapsLock() const noexcept { return mKeyMask & KeyMask_CapsLock; }
	
	bool isAltPressedOnly() const noexcept { return (mKeyMask & KeyMask_ModifierKeys) == KeyMask_Alternate; }
	bool isControlPressedOnly() const noexcept { return (mKeyMask & KeyMask_ModifierKeys) == KeyMask_Control; }
	bool isShiftPressedOnly() const noexcept { return (mKeyMask & KeyMask_ModifierKeys) == KeyMask_Shift; }
	bool isCommandPressedOnly() const noexcept { return (mKeyMask & KeyMask_ModifierKeys) == KeyMask_Command; }

	void setMousePos(const GrVec2d &pos) noexcept { mMousePos = pos; }
	void setKeyMask(u32_t keyMask) noexcept { mKeyMask = keyMask; }

	void mousePressedFinished() const noexcept { GrEvent::gMousePressed = false; }
	void rightMousePressedFinished() const noexcept { GrEvent::gRightMousePressed = false; }
	
	r64_t distanceFromMouse(GrVec2d pos) const noexcept { return mMousePos.distance(pos); }
	
	static u32_t _keyMaskFromNSEvent(const NSEvent *nsEvent) noexcept {
		u32_t keyMask = 0x0;
		NSEventModifierFlags modifierFlags = [nsEvent modifierFlags];
		if (modifierFlags & NSEventModifierFlagCapsLock)	keyMask |= KeyMask_CapsLock;
		if (modifierFlags & NSEventModifierFlagShift)		keyMask |= KeyMask_Shift;
		if (modifierFlags & NSEventModifierFlagControl)		keyMask |= KeyMask_Control;
		if (modifierFlags & NSEventModifierFlagOption)		keyMask |= KeyMask_Alternate;
		if (modifierFlags & NSEventModifierFlagCommand)		keyMask |= KeyMask_Command;
		if (modifierFlags & NSEventModifierFlagNumericPad)	keyMask |= KeyMask_NumericPad;
		if (modifierFlags & NSEventModifierFlagHelp)		keyMask |= KeyMask_Help;
		if (modifierFlags & NSEventModifierFlagFunction)	keyMask |= KeyMask_Function;
		return keyMask;
	}
    
    static CGEventFlags _keyMaskToCGEventFlags(u32_t keyMask) noexcept {
        CGEventFlags flags = 0x0;
        if (keyMask & KeyMask_Shift) { flags |= kCGEventFlagMaskShift; }
        if (keyMask & KeyMask_Control) { flags |= kCGEventFlagMaskControl; }
        if (keyMask & KeyMask_Alternate) { flags |= kCGEventFlagMaskAlternate; }
        if (keyMask & KeyMask_Command) { flags |= kCGEventFlagMaskCommand; }
        if (keyMask & KeyMask_NumericPad) { flags |= kCGEventFlagMaskNumericPad; }
        if (keyMask & KeyMask_Help) { flags |= kCGEventFlagMaskHelp; }
        if (keyMask & KeyMask_CapsLock) {} // TODO:!!!!!
        if (keyMask & KeyMask_Function) {}  // TODO:!!!!!
        return flags;
    }
};



#endif  /* __GrEvent_h__ */
