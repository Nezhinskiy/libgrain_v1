//
//  GrEvent.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrEvent.h"
#include "GrApp.h"



// Global variables

GrComponent *GrEvent::gComponent = nullptr;
GrComponent *GrEvent::gPreviousComponent = nullptr;
bool GrEvent::gMousePressed = false;
bool GrEvent::gRightMousePressed = false;
gr_time_t GrEvent::gTimeOfLastMouseClick = 0;
i32_t GrEvent::gMouseDragCount = 0;
GrVec2d GrEvent::gMouseDownPos;



GrEvent::GrEvent(const NSView *nsView, const NSEvent *nsEvent, GrComponent *component) noexcept {

	mNSEvent = nsEvent;
	[mNSEvent retain];
	
	gPreviousComponent = gComponent;
	gComponent = component;
	
	switch ([nsEvent type]) {

		case NSEventTypeLeftMouseDown:		mEventType = EventType::MouseDown; break;
		case NSEventTypeLeftMouseUp:		mEventType = EventType::MouseUp; break;
		case NSEventTypeRightMouseDown:		mEventType = EventType::RightMouseDown; break;
		case NSEventTypeRightMouseUp:		mEventType = EventType::RightMouseUp; break;
		case NSEventTypeMouseMoved:			mEventType = EventType::MouseMoved; break;
		case NSEventTypeLeftMouseDragged:	mEventType = EventType::MouseDrag; break;
		case NSEventTypeRightMouseDragged:	mEventType = EventType::RightMouseDrag; break;
		case NSEventTypeMouseEntered:		mEventType = EventType::MouseEntered; break;
		case NSEventTypeMouseExited:		mEventType = EventType::MouseExited; break;
		case NSEventTypeKeyDown:			mEventType = EventType::KeyDown; break;
		case NSEventTypeScrollWheel:		mEventType = EventType::ScrollWheel; break;
		case NSEventTypeMagnify:			mEventType = EventType::Magnification; break;
		case NSEventTypeSmartMagnify:		mEventType = EventType::SmartMagnification; break;
		case NSEventTypeRotate:				mEventType = EventType::Rotation; break;

		// TODO: ...
		case NSEventTypeKeyUp:
		case NSEventTypeFlagsChanged:
		case NSEventTypeAppKitDefined:
		case NSEventTypeSystemDefined:
		case NSEventTypeApplicationDefined:
		case NSEventTypePeriodic:
		case NSEventTypeCursorUpdate:

		case NSEventTypeTabletPoint:
		case NSEventTypeTabletProximity:
		case NSEventTypeOtherMouseDown:
		case NSEventTypeOtherMouseUp:
		case NSEventTypeOtherMouseDragged:
		case NSEventTypeGesture:

		case NSEventTypeBeginGesture:
		case NSEventTypeEndGesture:
		case NSEventTypeQuickLook:
		case NSEventTypePressure:
		
		default:
			mEventType = EventType::Undefined;
			break;
	}

	
	mMousePos = [nsView convertPoint:[nsEvent locationInWindow] fromView:nil];
	mKeyMask = _keyMaskFromNSEvent(nsEvent);

	mIgnore = false;
		
	switch (mEventType) {

		case EventType::MouseDown:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed) {
				GrEvent::gMousePressed = true;
				GrEvent::gMouseDownPos = mMousePos;
				GrEvent::gMouseDragCount = 0;

				// Recognize double clicks

				gr_time_t t = gTimeOfLastMouseClick;
				gTimeOfLastMouseClick = Gr::timeStamp();
				mMouseDoubleClicked = (gTimeOfLastMouseClick - t) < GrApp::doubleKlickTime() && gComponent == gPreviousComponent;
			}
			else
				mIgnore = true;
			break;

		case EventType::RightMouseDown:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed) {
				GrEvent::gRightMousePressed = true;
				GrEvent::gMouseDownPos = mMousePos;
				GrEvent::gMouseDragCount = 0;
				mMouseDoubleClicked = false;
			}
			else
				mIgnore = true;
			break;
			
		case EventType::MouseDrag:
			if (GrEvent::gMousePressed)
				GrEvent::gMouseDragCount++;
			else
				mIgnore = true;
				break;

		case EventType::RightMouseDrag:
			if (GrEvent::gRightMousePressed)
				GrEvent::gMouseDragCount++;
			else
				mIgnore = true;
			break;

		case GrEvent::EventType::MouseUp:
			if (GrEvent::gMousePressed)
				GrEvent::gMousePressed = false;
			else
				mIgnore = true;
			break;

		case GrEvent::EventType::RightMouseUp:
			if (GrEvent::gRightMousePressed) {
				GrEvent::gRightMousePressed = false;
			}
			else
				mIgnore = true;
			break;

		case EventType::ScrollWheel:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed)
				mDelta.set([nsEvent deltaX], [nsEvent deltaY], [nsEvent deltaZ]);
			else
				mIgnore = true;
			break;

		case EventType::Magnification:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed)
				mValue = 1.0 + [nsEvent magnification];
			else
				mIgnore = true;
			break;

		case EventType::Rotation:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed)
				mValue = [nsEvent rotation];
			else
				mIgnore = true;
			break;

		case EventType::KeyDown:
			if (!GrEvent::gMousePressed && !GrEvent::gRightMousePressed) {
				NSPoint mouseLocation = [NSEvent mouseLocation];
				NSRect rect = [[nsView window] convertRectFromScreen:NSMakeRect(mouseLocation.x, mouseLocation.y, 1, 1)];
				mMousePos = [nsView convertPoint:rect.origin fromView:nil];
		
				NSString *keyCharacters = [nsEvent charactersIgnoringModifiers];
				mKeyCharactersCount = (i32_t)[keyCharacters length];
				if (mKeyCharactersCount > 0)
					mKeyChar = (i32_t)[keyCharacters characterAtIndex:0];
			}
			else
				mIgnore = true;
			break;

		default:
			break;
	}
}



GrEvent::~GrEvent() noexcept {

	[mNSEvent release];
}



r64_t GrEvent::getDragZoomX(r64_t step) const noexcept {

	if (step == 0.0)
		return 1.0;

	r64_t d = GrEvent::gMouseDownPos.mX - mMousePos.mX;
	return d >= 0.0 ? 1.0 + d / step : 1.0 / (1.0 - d / step);
}



r64_t GrEvent::getDragZoomY(r64_t step, bool flipped) const noexcept {

	if (step == 0.0)
		return 1.0;

	r64_t d = flipped ? mMousePos.mY - GrEvent::gMouseDownPos.mY : GrEvent::gMouseDownPos.mY - mMousePos.mY;
	return d >= 0.0 ? 1.0 + d / step : 1.0 / (1.0 - d / step);
}



GrEvent::DragDirection GrEvent::getDragDirection() const noexcept {
	
	if (isShiftPressedOnly())
		return std::fabs(getMouseDragDeltaX()) > std::fabs(getMouseDragDeltaY()) ? DragDirection::Horizontal : DragDirection::Vertical;

	return DragDirection::Free;
}

