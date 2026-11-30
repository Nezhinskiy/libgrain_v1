//
//  GrMusicSegmentView.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//

#include "GrMusicSegmentView.h"
#include "GrMusicSegmentViewport.h"
#include "GrGraphicContext.h"
#include "GrGraphicPath.h"
#include "GrAudio.h"
#include "GrApp.h"
#include "GrMenu.h"
#include "GrColor.h"
#include "GrLine.h"
#include "GrAudioLocationControl.h"
#include "GrMusicSegmentLayerSelectorView.h"



GrMusicSegmentView::GrMusicSegmentView(const GrRectd &rect) noexcept : GrView(rect) {
	
	mComponentType = GrComponentType::MusicSegmentView;

	mCanGetFocus = true;

	mContextMenu = buildContextMenu();


	_mConnectionGraphicPath.addPoint(0.0, 0.0, false, 0.0, 0.0, true, 0.0, 0.0);
	_mConnectionGraphicPath.addPoint(0.0, 0.0, true, 0.0, 0.0, false, 0.0, 0.0);
	_mConnectionGraphicPath.addPoint(0.0, 0.0, false, 0.0, 0.0, true, 0.0, 0.0);
	_mConnectionGraphicPath.addPoint(0.0, 0.0, true, 0.0, 0.0, false, 0.0, 0.0);
	_mConnectionGraphicPath.close();

    _mNoteGradientColorSpace = GrApp::deviceRGBColorSpace();    // CGColorSpaceCreateDeviceRGB();
    _mNoteGradientLocations[0] = 0.0;
    _mNoteGradientLocations[1] = 1.0;
    
    
	GrView *view = new GrMusicSegmentLayerSelectorView(this);
	addComponent(view);
}



GrMusicSegmentView::~GrMusicSegmentView() noexcept {

	GR_RELEASE(mSegment);

	delete mContextMenu;
}



/*
 *	View methods
 *
 ********************************************************************************/


void GrMusicSegmentView::drawTimeLines(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

	if (!mSegment)
		return;


	GrRectd boundsRect = this->boundsRect();

	bool drawBarsFlag = mBarWidth > 4;
	bool drawBeatsFlag = mBeatWidth > 4;
	bool drawBeatDivisionFlag = mBeatDivisionWidth > 4;

	r32_t barAlpha = mGridAlpha;
	r32_t barLineWidth = 2.0f;
	if (mBarWidth < 8)
		barAlpha = Gr::clampReal32(barAlpha * (r32_t)(mBarWidth - 4) / (8 - 4));

	r32_t beatAlpha = mGridAlpha * 0.5f;
	if (mBeatWidth < 8) {
		r32_t f =  (r32_t)(mBeatWidth - 4) / (8 - 4);
		beatAlpha = Gr::clampReal32(beatAlpha * f);
		barLineWidth = Gr::clampReal32(f * 2, 1, 3);
	}

	r32_t halfBarLineWidth = barLineWidth * 0.5f;

	r32_t beatDivisionAlpha = mGridAlpha * 0.25f;
	if (mBeatDivisionWidth < 8)
		beatDivisionAlpha *= (r32_t)(mBeatDivisionWidth - 4) / (8 - 4);


	GrRectd lineRect(0, 0, 1, boundsRect.mHeight);
	GrRectd barLineRect(0, 0, barLineWidth, boundsRect.mHeight);

    gc.setFillColor(mGridColor);
    gc.setAlpha(1);

	for (i32_t i = mFirstVisibleBeat; i <= mLastVisibleBeat; i++) {

		bool barFlag = !(i % mSegment->getBeatCount());
		r64_t beatX = xFromPos(mBeatLength * i);

		if (drawBarsFlag && barFlag) {
			barLineRect.mX = beatX - halfBarLineWidth;
            gc.setAlpha(barAlpha);
            gc.fillRect(barLineRect);
		}
		else if (drawBeatsFlag) {
			lineRect.mX = beatX - 0.5f;
            gc.setAlpha(beatAlpha);
            gc.fillRect(lineRect);
		}
		
		if (drawBeatDivisionFlag) {
			r64_t x = beatX - 0.5;
            gc.setAlpha(beatDivisionAlpha);
			for (i32_t j = 1; j < mSegment->mBeatDivision; j++) {
				x += mBeatDivisionWidth;
				lineRect.mX = x;
                gc.fillRect(lineRect);
			}
		}
	}
	
    gc.setAlpha(1);
}



void GrMusicSegmentView::drawBarNumbers(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

	if (!mSegment)
		return;
	
    GrFont *font = this->font();
	if (!font)
		return;

	i32_t barStep = 1;
	
	for (i32_t i = GR_NOTE_LENGTH_WHOLE; i > 1; i /= 2) {
		if (mBarWidth < 80.0 / i) {
			barStep = i;
			break;
		}
	}


	for (i32_t i = mFirstVisibleBar - (mFirstVisibleBar % barStep); i <= mLastVisibleBar; i += barStep) {

		r64_t barX = xFromPos(mBarLength * i);
		
		char buffer[100];
		snprintf(buffer, 100, "%d", i + 1);
		GrRectd rect(barX - 0.5f, 10, 1, 1);
        gc.drawTextInRect(buffer, rect, GrAlignment::Center, font, mFGColor, 0.5f);
	}
}



void GrMusicSegmentView::drawFreqLines(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

	GrRectd boundsRect = this->boundsRect();
	

	r64_t yStep = std::fabs(yFromPitch(0) - yFromPitch(1));
	if (yStep < (2.0 / 12))
		return;


	// Alpha for different types of lines

	r32_t alpha = mGridAlpha;
	r32_t baseKeyAlpha = mGridAlpha;
	r32_t baseKeyLineHeight = 3.0f;

	if (yStep < 8.0 / 12)
		baseKeyAlpha *= Gr::clampReal32((r32_t)(yStep - (2.0 / 12)) / ((8.0 / 12) -  - (2.0 / 12)));

	if (yStep < 8) {
		alpha = Gr::clampReal32(alpha * (r32_t)(yStep - 2) / (8 - 2));
		baseKeyLineHeight = Gr::clampReal32(baseKeyLineHeight * (r32_t)(yStep - 2) / (8 - 2), 1, 3);
	}
	r32_t halfBaseKeyLineHeight = baseKeyLineHeight * 0.5f;

	r32_t alpha2 = (mHighlightKeys && (mHighlightedKeys != 0x0)) ? alpha * 0.3f : alpha;
	

	GrRectd lineRect(0, 0, boundsRect.mWidth, 1);
	GrRectd baseLineRect(0, 0, boundsRect.mWidth, baseKeyLineHeight);

    gc.setFillColor(mGridColor);

	for (i32_t pitch = mLowestKeyPitch; pitch < mHighestKeyPitch; pitch++) {
		
		r64_t y = yFromPitch(pitch) - 0.5;

		i32_t noteClass = GrAudio::noteClassFromPitch(pitch);
		
		if (noteClass == mBaseKey) {
			baseLineRect.mY = y - halfBaseKeyLineHeight;
            gc.setAlpha(baseKeyAlpha);
            gc.fillRect(baseLineRect);
		}
		else {

			if (mHighlightKeys && (mHighlightedKeys & (0x1 << noteClass)))
                gc.setAlpha(alpha);
			else
                gc.setAlpha(alpha2);
			lineRect.mY = y - 0.5;
            gc.fillRect(lineRect);
		}
	}
	
    gc.setAlpha(1);
}



void GrMusicSegmentView::drawNote(GrGraphicContext &gc, GrMusicNote *note) noexcept {

    /*
     *  Todo: Optimize ParameterMode and intensityMode.
     */

    if (note == nullptr) {
        return;
    }

	bool noteIsVisible = note->isVisible();
	bool noteIsSelected = note->isSelected();
	bool followerIsVisible = false;

	bool hasFollower = note->hasFollower();
	GrMusicNote *follower = nullptr;

	GrMusicNoteRect *noteRect = &note->_mNoteRect;
	GrMusicNoteRect *followerRect = nullptr;
	if (hasFollower) {
		follower = note->mFollowing;
		followerRect = &follower->_mNoteRect;
		followerIsVisible = follower->isVisible();
	}


	GrRGB noteColor;
 

	r32_t noteAlpha = noteIsSelected ? mSelectedNoteAlpha : mUnselectedNoteAlpha;
	
	if (noteIsVisible || hasFollower) {

		if (note->mLayer == mSegment->getActiveLayer()) {
            
            noteDrawColor(note, noteColor);

            gc.setFillColor(noteColor, noteAlpha);
            gc.fillRect(*noteRect);

			GrLined line(noteRect->mPosHandle, noteRect->mLengthHandle);
            gc.setStrokeColor(1, 0.4f);
            gc.setStrokeWidth(1);
            gc.strokeLine(line);

			if (noteIsSelected){
				r32_t radius = 3.0f;

                gc.setFillColor(mFGColor, 0.7f);
                gc.fillCircle(noteRect->mPosHandle, radius);
                gc.fillCircle(noteRect->mLengthHandle, radius);
			}
		}
		else {
			noteColor = mDeactiveLayerColor;
			noteAlpha = mDeactiveLayerAlpha;
            gc.setFillColor(mDeactiveLayerColor, mDeactiveLayerAlpha);
            gc.fillRect(*noteRect);
		}
	}


	if (hasFollower) {
		
		// TODO: Optimize, when it can not be visible
		
		r64_t width = this->width();
		r64_t height = this->height();
//		r64_t x1 = noteRect->mLengthHandle.mX;
//		r64_t y1 = noteRect->mLengthHandle.mY;
//		r64_t x2 = followerRect->mPosHandle.mX;
//		r64_t y2 = followerRect->mPosHandle.mY;

        r64_t nx = noteRect->mX + noteRect->mWidth;
        r64_t ny1 = noteRect->mY;
        r64_t ny2 = noteRect->mY + noteRect->mHeight;

        r64_t fx = followerRect->mX;
        r64_t fy1 = followerRect->mY;
        r64_t fy2 = followerRect->mY + followerRect->mHeight;

        r64_t minY = ny1 < fy1 ? ny1 : fy1;
        r64_t maxY = ny2 > fy2 ? ny2 : fy2;

        if (nx < width && fx > 0.0 && minY < height && maxY > 0.0) {

            r64_t w = fx - nx;
			r64_t w3 = w / 3.0;

            GrGraphicPathPoint *pathPoint = (GrGraphicPathPoint *)_mConnectionGraphicPath.pointPtrAtIndex(0);
            pathPoint[0].setAnchor(nx, ny1);
            pathPoint[0].setRight(nx + w3, ny1);
            pathPoint[1].setAnchor(fx, fy1);
            pathPoint[1].setLeft(fx - w3, fy1);
            pathPoint[2].setAnchor(fx, fy2);
            pathPoint[2].setRight(fx - w3, fy2);
            pathPoint[3].setAnchor(nx, ny2);
            pathPoint[3].setLeft(nx + w3, ny2);

            gc.addPath(&_mConnectionGraphicPath);
            // gc.setFillColor(noteColor, noteAlpha);
            // gc.fillPath();

            gc.save();
            gc.clipPath();
            
            GrRGB followerColor;
            noteDrawColor(follower, followerColor);

            gc.setAlpha(noteAlpha * 0.9f);
            CGColorRef color1 = CGColorCreateGenericRGB(noteColor.red(), noteColor.green(), noteColor.blue(), 1.0f);
            CGColorRef color2 = CGColorCreateGenericRGB(followerColor.red(), followerColor.green(), followerColor.blue(), 1.0f);
            const void *colors[] = { color1, color2 };
            CFArrayRef colorsArray = CFArrayCreate(NULL, colors, 2, NULL);
            CGGradientRef gradient = CGGradientCreateWithColors(_mNoteGradientColorSpace, colorsArray, _mNoteGradientLocations);
            CGContextDrawLinearGradient(gc.cgContext(), gradient, CGPointMake(nx, 0), CGPointMake(fx, 0), 0);

            CGGradientRelease(gradient);
            CGColorRelease(color1);
            CGColorRelease(color2);
            
            gc.restore();
		}
	}
}



void GrMusicSegmentView::drawEvent(GrGraphicContext &context, GrMusicEvent *event) noexcept {

	if (!event)
		return;
	
	GrMusicEventRect eventRect;
	if (getEventRect(event, &eventRect, 1)) {

		GrRGB eventColor(1, 0, 0);	// TODO: ...
		if (event->mValue < 0.5f)
			eventColor.set(0, 0.8f, 0);	// TODO: ...
		
		context.setFillColor(eventColor, event->isSelected() ? mSelectedNoteAlpha : mUnselectedNoteAlpha);
		context.fillCircle(eventRect.mPosHandle, 4);
	}
}



void GrMusicSegmentView::drawDragNoteInfo(GrGraphicContext &context, const GrRectd &dirtyRect) noexcept {
	
	if (mDragNote) {
		
		char buffer[100];
		mDragNote->pitchString(100, buffer);

		GrMusicNoteRect *noteRect = &mDragNote->_mNoteRect;
		
		GrVec2d textPos = noteRect->mPosHandle;
		textPos.mX -= 18 + 9;

		r32_t cent = mDragNote->tuningAsCent();

		GrRGB bgColor(0, 0.5f, 0);
		GrRGB slightColor(0.5f, 0.5f, 0);
		GrRGB strongColor(0.5f, 0, 0);
		GrRGB textColor = GrRGB::gWhite;

		r32_t outOfTuneColorIntensity = std::fabsf(cent) / 50;
		bgColor.setBlend(bgColor, slightColor, strongColor, outOfTuneColorIntensity);

		GrRectd infoRect(noteRect->mPosHandle.mX - 56, noteRect->mPosHandle.mY - 10, 50, 20);

		context.setFillColor(bgColor, 0.8f);
		context.fillRoundRect(infoRect, GrApp::defaultCornerRadius());
		context.drawTextInRect(buffer, infoRect, GrAlignment::Center, font(), textColor, 0.8f);
	}
}



void GrMusicSegmentView::drawAllNotes(GrGraphicContext &context, const GrRectd &dirtyRect) noexcept {
    
    switch (mParameterMode) {
        
        case ParameterMode::SpatialPosition:
            mNoteDrawMode = NoteDrawMode::SpatialLocation;
            break;

        case ParameterMode::SpatialElevation:
            mNoteDrawMode = NoteDrawMode::Elevation;
            break;

        case ParameterMode::VariableA:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_A;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::VariableB:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_B;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;
        
        case ParameterMode::VariableC:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_C;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;
        
        case ParameterMode::VariableD:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_D;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::RandomOccurrence:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_RANDOM_OCCURRENCE;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::RandomVelocity:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_RANDOM_VELOCITY;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::RandomPitch:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_RANDOM_PITCH;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::RandomPan:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_RANDOM_PAN;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;

        case ParameterMode::RandomDelay:
            mNoteDrawIntensityVariableIndex = GrMusicNote::VARIABLE_RANDOM_DELAY;
            mNoteDrawMode = NoteDrawMode::Intensity;
            break;
    }


    drawNotesInactiveLayers(context, dirtyRect);
    drawNotesActiveLayer(context, dirtyRect);
}



void GrMusicSegmentView::drawNotesActiveLayer(GrGraphicContext &context, const GrRectd &dirtyRect) noexcept {

	GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
	while (note != nullptr) {
		drawNote(context, note);
		note = note->mNext;
	}
}



void GrMusicSegmentView::drawNotesInactiveLayers(GrGraphicContext &context, const GrRectd &dirtyRect) noexcept {

	for (i32_t layer = 0; layer < GrMusicSegment::LAYER_COUNT; layer++) {
		if (!mSegment->isLayerActive(layer) &&
			(mSegment->isLayerVisible(layer) || mSegment->isActiveLayer(layer))) {
			
			GrMusicNote *note = mSegment->getFirstNote(layer);
			while (note != nullptr) {
				drawNote(context, note);
				note = note->mNext;
			}
		}
	}
}



void GrMusicSegmentView::updateBeforeDrawing(const GrRectd &dirtyRect) noexcept {

	if (mSegment) {

		mBeatLength = (r64_t)GR_NOTE_LENGTH_WHOLE / mSegment->mBeatUnit;
		mBarLength = mBeatLength * mSegment->mBeatCount;
		mBeatDivisionLength = mBeatLength / mSegment->mBeatDivision;

		mBarWidth = widthFromLength(mBarLength);
		mBeatWidth = widthFromLength(mBeatLength);
		mBeatDivisionWidth = widthFromLength(mBeatDivisionLength);
		
		mFirstVisibleBar = mViewport.firstVisibleBar(mBarLength);
		if (mFirstVisibleBar < 0)
			mFirstVisibleBar = 0;
		mLastVisibleBar = mViewport.lastVisibleBar(mBarLength);
		if (mLastVisibleBar < mFirstVisibleBar)
			mLastVisibleBar = mFirstVisibleBar;

		mFirstVisibleBeat = mViewport.firstVisibleBeat(mBeatLength);
		if (mFirstVisibleBeat < 0)
			mFirstVisibleBeat = 0;
		mLastVisibleBeat = mViewport.lastVisibleBeat(mBeatLength);
		if (mLastVisibleBeat < mFirstVisibleBeat)
			mLastVisibleBeat = mFirstVisibleBeat;
		

		for (i32_t layer = 0; layer < GrMusicSegment::LAYER_COUNT; layer++) {

			bool layerIsActive = mSegment->isLayerActive(layer);
			if (mSegment->isLayerVisible(layer) || mSegment->isActiveLayer(layer)) {
			
				GrMusicNote *note = mSegment->getFirstNote(layer);
				while (note) {
					updateNoteRect(note, layerIsActive);
					note->setOnActiveLayerFlag(layerIsActive);
					note = note->mNext;
				}
			}
		}
	}
}



void GrMusicSegmentView::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	

	GrRectd boundsRect = this->boundsRect();

	
	// Colors.
	
	mBGColor = uiEditorBGColor();
	mFGColor = uiFGColor();
	mGridColor = uiColor(Gr::UI_COLOR_GRID);
    mCenterNoteColor.setBlend(mBGColor, mFGColor, 0.7f);

    // Todo/Optimization: Should only be initialized once!
    
    if (mSpatialLocationColorRamp.spotCount() < 1) {
        mSpatialLocationColorRamp.addSpot(uiColor(Gr::UI_COLOR_POS_CIRCLE_1));
        mSpatialLocationColorRamp.addSpot(uiColor(Gr::UI_COLOR_POS_CIRCLE_2));
        mSpatialLocationColorRamp.addSpot(uiColor(Gr::UI_COLOR_POS_CIRCLE_3));
        mSpatialLocationColorRamp.addSpot(uiColor(Gr::UI_COLOR_POS_CIRCLE_4));
    }
    
    if (mIntensityColorRamp.spotCount() < 1) {
        mIntensityColorRamp.addSpot(uiColor(Gr::UI_COLOR_INTENSITY_RAMP_1));
        mIntensityColorRamp.addSpot(uiColor(Gr::UI_COLOR_INTENSITY_RAMP_2));
        mIntensityColorRamp.addSpot(uiColor(Gr::UI_COLOR_INTENSITY_RAMP_3));
        mIntensityColorRamp.addSpot(uiColor(Gr::UI_COLOR_INTENSITY_RAMP_4));
    }

    if (mElevationColorRamp.spotCount() < 1) {
        mElevationColorRamp.addSpot(uiColor(Gr::UI_COLOR_ELEVATION_RAMP_1));
        mElevationColorRamp.addSpot(uiColor(Gr::UI_COLOR_ELEVATION_RAMP_2));
        mElevationColorRamp.addSpot(uiColor(Gr::UI_COLOR_ELEVATION_RAMP_3));
    }

    
	// Clear Background.
	
	context.setFillColor(mBGColor);
	context.fillRect(boundsRect);

	
	if (mSegment) {

		// Let the view know how many notes are selected.

		mSelectedNotesCount = mSegment->getSelectedNotesCount();

		if (mSelectedNotesCount > 0) {
			mSelectedNoteAlpha = 0.75f;
			mUnselectedNoteAlpha = 0.15f;
		}
		else
			mUnselectedNoteAlpha = 0.75f;


		drawTimeLines(context, dirtyRect);
		drawFreqLines(context, dirtyRect);


		// Draw all notes
        
		drawAllNotes(context, dirtyRect);


		// Draw all events
		// TODO: ...

		GrMusicEvent *event = mSegment->getFirstEventActiveLayer();
		while (event) {
			drawEvent(context, event);
			event = event->mNext;
		}


		drawBarNumbers(context, dirtyRect);
		
		// Time signature
		{
			char text[20];
			snprintf(text, 20, "%d/%d %d", mSegment->getBeatCount(), mSegment->getBeatUnit(),  mSegment->getBeatDivision());
			GrRectd rect(boundsRect.x2() - 100, boundsRect.y2() - 50, 80, 40);
			context.drawTextInRect(text, rect, GrAlignment::BottomRight, nullptr, mFGColor, 0.5f);
		}


		if (mDragMode == DragMode::Note) {
			drawDragNoteInfo(context, dirtyRect);
		}
		

		if (mDragMode == DragMode::Select)
			drawDragRect(context, mDragRect);
	}
	else {
		drawCenteredMessage(context, "Nothing connected", nullptr, mFGColor);
	}
	

	if (GrApp::isDebugInfoInViews()) {
		
		char buffer[256];
		GrVec2d pos(10, 10);
		
		snprintf(buffer, 256, "mFirstVisibleBar: %d", mFirstVisibleBar);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mLastVisibleBar: %d", mLastVisibleBar);
		context.drawDebugText(buffer, pos);

		snprintf(buffer, 256, "mFirstVisibleBeat: %d", mFirstVisibleBeat);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mLastVisibleBeat: %d", mLastVisibleBeat);
		context.drawDebugText(buffer, pos);

		snprintf(buffer, 256, "mBeatLength: %f", mBeatLength);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mBarLength: %f", mBarLength);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mBeatDivisionLength: %f", mBeatDivisionLength);
		context.drawDebugText(buffer, pos);

		snprintf(buffer, 256, "mBeatWidth: %f", mBeatWidth);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mBarWidth: %f", mBarWidth);
		context.drawDebugText(buffer, pos);
		snprintf(buffer, 256, "mBeatDivisionWidth: %f", mBeatDivisionWidth);
		context.drawDebugText(buffer, pos);
	}
	
	drawFocusFrame(context);
}



bool GrMusicSegmentView::hit(const GrVec2d &pos) noexcept {

	return mSegment != nullptr;
}



void GrMusicSegmentView::handleMouseDown(const GrEvent &event) noexcept {

	GrVec2d mouseDownPos = event.getMouseDownPos();

	mRememberedViewport = mViewport;
	mRememberedMousePos = posFromX(mouseDownPos.mX);
	mRememberedMousePitch = pitchFromY(mouseDownPos.mY);

	mDragMode = DragMode::Nothing;
	
	if (event.isAltPressedOnly()) {
		mDragMode = DragMode::ZoomView;
		return;
	}

	if (!mSegment)
		return;

	
	i32_t hitNotesCount = selectAtPos(mouseDownPos, event.isShiftPressed());
	if (hitNotesCount > 0) {
		rememberNotes();
		needsDisplay();
		
		if (event.isCommandPressedOnly())
			mDragMode = DragMode::Velocity;
		else if (event.isControlPressedOnly())
			mDragMode = DragMode::Variable;

		return;
	}


	if (mEditMode == EditMode::AddNotes || event.isCommandPressed()) {

		mSegment->deselectAllNotes();

		GrMusicNote note;
		getNoteValuesAtPos(mouseDownPos, note);
		if (mSnapMode) {
			note.mPos = mSegment->snapPos(note.mPos);
			note.snapPitch();
		}

		note.mLength = mNewNoteLength;

		note.mLayer = mSegment->getActiveLayer();
		note.mVelocity = 1;	// Todo ...

		note.mLocation = mNewNoteSpatialPos;
		note.deselect();
		note.mConnectionCount = 0;

		mSegment->addNote(&note);

		needsDisplay();
		return;
	}
	
	
	rememberNotes();
	startDragRect(event);
	mDragMode = DragMode::Select;
	
	if (!event.isShiftPressed()) {
		mSegment->deselectAllNotes();
		rememberNotes();
		needsDisplay();
	}
}



void GrMusicSegmentView::handleMouseDrag(const GrEvent &event) noexcept {

	GrVec2d mouseDragPos = event.getMousePos();

	if (mDragMode == DragMode::Select) {
		mDragRect.setPos2(mouseDragPos);
		selectInRect(mDragRect);
		needsDisplay();
		return;
	}
	

	i64_t mousePos = posFromX(mouseDragPos.mX);
	r64_t mousePitch = pitchFromY(mouseDragPos.mY);

	i64_t diffPos = mousePos - mRememberedMousePos;
	r64_t diffPitch = mousePitch - mRememberedMousePitch;

	if (event.isControlPressed()) {
		diffPos /= 10;
		diffPitch *= 0.1;
	}

	
	if (mDragMode == DragMode::ZoomView) {

		r32_t zoomX = event.getDragZoomX(100);
		mViewport.zoomPos(&mRememberedViewport, mRememberedMousePos, zoomX);

		r32_t zoomY = event.getDragZoomY(100, true);
		mViewport.zoomPitch(&mRememberedViewport, mRememberedMousePitch, zoomY);
		
		needsDisplay();
	}
	else {
		if (mDragNote) {
			if (mDragMode == DragMode::Velocity) {
				r32_t zoomY = event.getDragZoomY(100);
				GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
				while (note) {
					if (note->isSelected() && note->mRemembered) {
						GrMusicNote *rememberedNote = note->mRemembered;
						note->mVelocity = Gr::clampReal32(rememberedNote->mVelocity * zoomY, 0.01f, 1);
					}
					note = note->mNext;
				}
			}
			else if (mDragMode == DragMode::Variable) {
				
				if (mParameterMode == ParameterMode::SpatialPosition) {
					
					r32_t deltaX = event.getMouseDragDeltaX() / 4;
					r32_t deltaY = event.getMouseDragDeltaY() / 100;
					GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
					while (note) {
						if (note->isSelected() && note->mRemembered) {
							GrMusicNote *rememberedNote = note->mRemembered;
							note->mLocation.mX = rememberedNote->mLocation.mX + deltaX;
							note->mLocation.mY = Gr::clampReal32(rememberedNote->mLocation.mY - deltaY, 0, 1);
						}
						note = note->mNext;
					}
				}
                else if (mParameterMode == ParameterMode::SpatialElevation) {
                    
                    r32_t deltaY = event.getMouseDragDeltaY() / 100;
                    GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
                    while (note) {
                        if (note->isSelected() && note->mRemembered) {
                            GrMusicNote *rememberedNote = note->mRemembered;
                            note->mLocation.mZ = Gr::clampReal32(rememberedNote->mLocation.mZ - deltaY, -1, 1);
                        }
                        note = note->mNext;
                    }
                }
				else if (mParameterMode >= ParameterMode::VariableA && mParameterMode <= ParameterMode::RandomDelay) {
					
					i32_t parameterIndex = (i32_t)mParameterMode - (i32_t)ParameterMode::VariableA;
					r32_t deltaY = event.getMouseDragDeltaY() / 100;
					GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
					while (note) {
						if (note->isSelected() && note->mRemembered) {
							GrMusicNote *rememberedNote = note->mRemembered;
							note->mVariables[parameterIndex] = Gr::clampReal32(rememberedNote->mVariables[parameterIndex] - deltaY, 0, 1);
						}
						note = note->mNext;
					}
				}
			}
			else if (mDragMode == DragMode::Position) {
				GrMusicNote *rememberedNote = mDragNote->mRemembered;
				if (rememberedNote) {
					mDragNote->mPos = rememberedNote->mPos + diffPos;
					if (mSnapMode)
						mDragNote->mPos = mSegment->snapPos(mDragNote->mPos);
					
					mDragNote->mLength = rememberedNote->endPos() - mDragNote->mPos;
					if (mDragNote->mLength < GR_NOTE_LENGTH_MIN)
						mDragNote->mLength = GR_NOTE_LENGTH_MIN;
				}
			}
			else if (mDragMode == DragMode::Length) {
				GrMusicNote *rememberedNote = mDragNote->mRemembered;
				if (rememberedNote) {
					mDragNote->mLength = rememberedNote->mLength + diffPos;
					if (mDragNote->mLength < GR_NOTE_LENGTH_MIN)
						mDragNote->mLength = GR_NOTE_LENGTH_MIN;

					if (mSnapMode) {
						mDragNote->setLengthByPos(mSegment->snapPos(mDragNote->endPos()));
					}

					mNewNoteLength = mDragNote->mLength;
				}
			}
			else if (mDragMode == DragMode::Note) {
				GrMusicNote *rememberedNote = mDragNote->mRemembered;
				if (rememberedNote) {
					mDragNote->mPos = rememberedNote->mPos + diffPos;
					mDragNote->setPitch(rememberedNote->pitch() + (r32_t)diffPitch);
					if (mSnapMode) {
						mDragNote->mPos = mSegment->snapPos(mDragNote->mPos);
						mDragNote->snapPitch();
					
						diffPos = mDragNote->mPos - rememberedNote->mPos;
						diffPitch = mDragNote->pitch() - rememberedNote->pitch();
					}

					GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
					while (note) {
						if (note != mDragNote && note->isSelected() && note->mRemembered) {
							GrMusicNote *rememberedNote = note->mRemembered;
							if (rememberedNote) {
								note->mPos = rememberedNote->mPos + diffPos;
								note->setPitch(rememberedNote->pitch() + (r32_t)diffPitch);
							}
						}
						note = note->mNext;
					}
				}
			}

			needsDisplay();
		}
	}
}



void GrMusicSegmentView::handleMouseUp(const GrEvent &event) noexcept {
	
	mDragNote = nullptr;

	if (mDragMode != DragMode::Nothing) {
		mDragMode = DragMode::Nothing;
		needsDisplay();
	}
}



void GrMusicSegmentView::handleRightMouseDown(const GrEvent &event) noexcept {

	if (mSegment) {
		mContextMenu->popUp(this, event.getMouseDownPos() + GrVec2d(2, 8));
	}

	event.rightMousePressedFinished();
}



void GrMusicSegmentView::handleScrollWheel(const GrEvent &event) noexcept {

	i64_t x = event.getDeltaX() * mViewport.getPosRange() / width() * GrApp::scrollWheelSpeed();
	r32_t y = event.getDeltaY() * mViewport.getPitchRange() / height() * GrApp::scrollWheelSpeed();
	mViewport.scroll(x, y);
	needsDisplay();
}



void GrMusicSegmentView::handleMagnification(const GrEvent &event) noexcept {

	r32_t zoomFactor = 1.0 / event.getValue();
	GrVec2d mousePos = event.getMousePos();
	
	mViewport.zoomPos(&mViewport, posFromX(mousePos.mX), zoomFactor);
	mViewport.zoomPitch(&mViewport, pitchFromY(mousePos.mY), zoomFactor);

	needsDisplay();
}



void GrMusicSegmentView::handleKeyDown(const GrEvent &event) noexcept {

	bool displayFlag = false;

	if (event.isSingleKeyChar()) {
        
        if (mParameterMode == ParameterMode::SpatialPosition) {
            switch (event.getKeyChar()) {
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    setLocationAngleSelectedNotes(360 / 8 * (event.getKeyChar() - '5'));
                    break;
                case '1':
                case '2':
                case '3':
                case '4':
                    setLocationAngleSelectedNotes(360 / 8 * (event.getKeyChar() - '5'));
                    break;
            }
        }
            
        switch (event.getKeyChar()) {
                
            case NSBackspaceCharacter:
            case NSDeleteCharacter:
                if (event.isAltPressedOnly())
                    clearAll();
                else
                    deleteSelectedNotes();
                break;
                
            case NSEnterCharacter:
            case NSCarriageReturnCharacter:
                break;
                
            case NSDeleteFunctionKey:
                break;
                
            case NSUpArrowFunctionKey:
                mViewport.scrollUp();
                displayFlag = true;
                break;
                
            case NSDownArrowFunctionKey:
                mViewport.scrollDown();
                displayFlag = true;
                break;
                
            case NSLeftArrowFunctionKey:
                mViewport.scrollLeft();
                displayFlag = true;
                break;
                
            case NSRightArrowFunctionKey:
                mViewport.scrollRight();
                displayFlag = true;
                break;
                
            case '+':
                zoomIn();
                break;
                
            case '-':
                zoomOut();
                break;
                
            case 'f':
                if (mSegment->getSelectedNotesCount() == 0)
                    zoomAllNotes();
                else
                    zoomSelectedNotes();
                break;
                
            case 'q':
                displayFlag = mSegment->setBeatDivision(mSegment->getBeatDivision() - 1);
                break;
                
            case 'w':
                displayFlag = mSegment->setBeatDivision(mSegment->getBeatDivision() + 1);
                break;
                
            case 'c':
                connectSelectedNotes();
                break;
                
            case 'd':
                disconnectSelectedNotes();
                break;
                
            case 'M':
                posStepSelectedNotes(-mBeatLength);
                break;
                
            case 'm':
                posStepSelectedNotes(-mBeatDivisionLength);
                break;
                
            case ';':
                posStepSelectedNotes(mBeatLength);
                break;
                
            case ',':
                posStepSelectedNotes(mBeatDivisionLength);
                break;
                
            case 'a':
                if (event.isCommandPressed())
                    selectAllNotes();
                else
                    pitchStepSelectedNotes(1);
                break;
                
            case 'A':
                pitchStepSelectedNotes(12);
                break;
                
            case 's':
                pitchStepSelectedNotes(-1);
                break;
                
            case 'S':
                pitchStepSelectedNotes(-12);
                break;
                
            case 'p':
                snapPitchSelectedNotes();
                break;
                
            case 'y':
                mSnapMode = !mSnapMode;
                break;
                
            case 'i':
                mSegment->interpolateSelectedNotes();
                displayFlag = true;
                break;
                
            case 'g':
                if (event.isCommandPressed() && event.isAltPressed()) {
                    mSegment->execLastScript();
                    needsDisplay();
                }
                break;
                
            default:
                break;
        }
	}
	
	if (displayFlag)
		needsDisplay();
}



/*
 *	Get
 *
 ********************************************************************************/


bool GrMusicSegmentView::getNoteRect(const GrMusicNote *note, GrMusicNoteRect *outRect, r32_t verticalScale) const noexcept {
	
	if (!outRect)
		return false;

	outRect->mWidth = outRect->mHeight = 0;
	outRect->mVisible = true;
	
	if (!note) {
		outRect->mVisible = false;
		return false;
	}
	
//	i64_t notePos, noteDuration;
//	note->getPosAndDuration(&notePos, &noteDuration);
//	i64_t noteRightPos = notePos + noteDuration;
	
	
	if (note->mPos > mViewport.mPosEnd || note->endPos() < mViewport.mPosStart)
		outRect->mVisible = false;
		
	outRect->mX = (r32_t)xFromPos(note->mPos);
	outRect->mWidth = (r32_t)widthFromLength(note->mLength);
		
	if (outRect->mWidth < 3)
		outRect->mWidth = 3;
			
	outRect->mHeight = (r32_t)(note->mVelocity / mViewport.getPitchRange() * mRect.mHeight * verticalScale);
	if (outRect->mHeight < 5)
		outRect->mHeight = 5;
				
	outRect->mY = (r32_t)yFromPitch(note->pitch());

	outRect->mPosHandle.set(outRect->mX, outRect->mY);
	outRect->mLengthHandle.set(outRect->x2(), outRect->mY);

	outRect->mY -= outRect->mHeight / 2;

	return outRect->mVisible;
}



bool GrMusicSegmentView::getEventRect(const GrMusicEvent *event, GrMusicEventRect *outRect, r32_t verticalScale) const noexcept {
	
	if (!outRect)
		return false;
/* TODO!!!!!
	outRect->mWidth = outRect->mHeight = 0;
	outRect->mVisible = true;
	
	if (!event) {
		outRect->mVisible = false;
		return false;
	}
	
 i64_t pos, duration;
	event->getPosAndDuration(&pos, &duration);
 i64_t rightPos = pos + duration;
	
	if (pos > mViewport.mTimeEnd || rightPos < mViewport.mTimeStart)
		outRect->mVisible = false;
		
	outRect->mX = (r32_t)timeToX(pos);
	outRect->mWidth = (r32_t)durationToWidth(duration);
		
	// TODO: ...
	outRect->mHeight = 10;
	outRect->mY = 40;
		
	outRect->mPosHandle.set(outRect->mX, outRect->mY);
	outRect->mLengthHandle.set(outRect->getX2(), outRect->mY);
		
	outRect->mY -= outRect->mHeight / 2;
*/
	return outRect->mVisible;
}



void GrMusicSegmentView::getNoteValuesAtPos(const GrVec2d &pos, GrMusicNote &outNote) const noexcept {

	if (mSegment) {
		
		outNote.mPos = posFromX(pos.mX);
		outNote.mLength = 0.2f;
		
		r32_t pitch = (r32_t)pitchFromY(pos.mY);
		outNote.mFreq = GrAudio::freqFromPitch(pitch);
	}
}



/*
 *	Set
 *
 ********************************************************************************/


void GrMusicSegmentView::setSegment(GrMusicSegment *segment) noexcept {

	if (segment != mSegment) {

		if (mSegment)
			mSegment->mViewport = mViewport;

		if (segment)
			mViewport = segment->mViewport;
		
		if (segment != mSegment) {
			GR_RELEASE(mSegment);
			GR_RETAIN(segment);
			mSegment = segment;
		}
		
		needsDisplay();
	}
	
	//	if (mLayerSelector != nil)
	//		[mLayerSelector setSegment:segment];	TODO:!!!!
}



void GrMusicSegmentView::setByComponent(GrComponent *component) noexcept {
	
	if (component->componentType() == GrComponentType::AudioLocationControl) {
		if (mSegment) {
			GrAudioLocationControl *audioLocationControl = (GrAudioLocationControl *)component;
			GrVec3f xxx;		// TODO:##### audioLocationControl->getAudioPos()
			i32_t n = mSegment->setAudioPos(xxx, true);
			if (n > 0)
				needsDisplay();
		}
	}
}



/*
 *	View helper methods
 *
 ********************************************************************************/


void GrMusicSegmentView::zoomIn() noexcept {
	
	mViewport.zoomIn();
	needsDisplay();
}



void GrMusicSegmentView::zoomOut() noexcept {
	
	mViewport.zoomOut();
	needsDisplay();
}



void GrMusicSegmentView::zoomAllNotes() noexcept {
	
	if (mSegment) {
		mSegment->fitInViewport(&mViewport, mSegment->getActiveLayerMask(), GrMusicSegment::MASK_TYPE_ALL, false);
		needsDisplay();
	}
}



void GrMusicSegmentView::zoomSelectedNotes() noexcept {
	
	if (mSegment) {
		mSegment->fitInViewport(&mViewport, mSegment->getActiveLayerMask(), GrMusicSegment::MASK_TYPE_ALL, true);
		needsDisplay();
	}
}



/*
 *	Note
 *
 ********************************************************************************/


void GrMusicSegmentView::updateNoteRect(GrMusicNote *note, bool layerIsActive) const noexcept {
	
	bool visible = getNoteRect(note, &note->_mNoteRect, mVelocityScale);
	note->setVisible(visible);
	note->setOnActiveLayerFlag(layerIsActive);
}



void GrMusicSegmentView::noteDrawColor(const GrMusicNote *note, GrRGB &outColor) const noexcept {

    if (mNoteDrawMode == NoteDrawMode::Intensity) {
        mIntensityColorRamp.lookUp(note->mVariables[mNoteDrawIntensityVariableIndex], outColor);
    }
    else if (mNoteDrawMode == NoteDrawMode::Elevation) {
        mElevationColorRamp.lookUp((note->elevation() + 1.0f) * 0.5f, outColor);
    }
    else {  // NoteDrawMode::SpatialLocation
        auto noteLocation = note->spatialLocation();
        mSpatialLocationColorRamp.lookUpRing(noteLocation.locAngle() / 360.0f, outColor);
        outColor.setBlend(mCenterNoteColor, 1.0f - noteLocation.locDistance());
    }
}



bool GrMusicSegmentView::hitNote(GrMusicNote *note, const GrVec2d &pos) noexcept {
	
	if (note && note->isVisible()) {

		GrMusicNoteRect *noteRect = &note->_mNoteRect;

		if (note->isSelected()) {
			
			if (pos.distance(noteRect->mPosHandle) < 4) {
				mDragMode = DragMode::Position;
				return true;
			}
			else if (pos.distance(noteRect->mLengthHandle) < 4) {
				mDragMode = DragMode::Length;
				return true;
			}
		}
		
		if (noteRect->hit(pos)) {
			mDragMode = DragMode::Note;
			return true;
		}
	}
	
	return false;
}



void GrMusicSegmentView::rememberNotes() noexcept {
	
	if (mSegment) {
		
		GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
		while (note) {
			note->remember();
			note = note->mNext;
		}
	}
}



gr_err_t GrMusicSegmentView::connectSelectedNotes() const noexcept {
	
	if (!mSegment)
		return Gr::ERR_NULL_DATA;
	
	if (mSegment->connectSelectedNotes() > 0)
		needsDisplay();
		
	return Gr::SUCCESS;
}



void GrMusicSegmentView::disconnectSelectedNotes() const noexcept {
	
	if (mSegment) {
		if (mSegment->disconnectSelectedNotes() > 0)
			needsDisplay();
	}
}



void GrMusicSegmentView::deleteSelectedNotes() const noexcept {
	
	if (mSegment) {
		if (mSegment->deleteSelectedNotes() > 0)
			needsDisplay();
	}
}



/*
 *	Segment
 *
 ********************************************************************************/


void GrMusicSegmentView::clearAll() const noexcept {
	
	if (mSegment) {
		if (mSegment->clearAll() > 0)
			needsDisplay();
	}
}



/*
 *	Selection
 *
 ********************************************************************************/


i32_t GrMusicSegmentView::selectAtPos(const GrVec2d &pos, bool shiftMode) noexcept {

	if (!mSegment)
		return 0;

	mHitNote = nullptr;
	mHitNoteAlreadySelected = false;

	mDragNote = nullptr;


	// Test if a notes position or length should be changed

	
	if (!shiftMode) {

		GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
		while (note) {
			if (note->isSelected()) {
				if (hitNote(note, pos)) {
					if (mDragMode == DragMode::Position || mDragMode == DragMode::Length) {
						mHitNote = note;
						mDragNote = note;
						return 1;
					}
					else if (!mDragNote) {
						mHitNote = note;
						mDragNote = note;
					}
				}
			}
			
			note = note->mNext;
		}

		if (mDragNote)
			return 1;
	}
	

	
	i32_t n = 0;
	GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
	while (note) {
		if (hitNote(note, pos)) {
			if (!mHitNote) {
				mHitNote = note;
				mHitNoteAlreadySelected = note->isSelected();
			}

			if (!note->isSelected() && !shiftMode)
				mSegment->deselectAllNotes(mHitNote);
			
			if (shiftMode)
				note->toggleSelection();
			else {
				note->select();
				mDragNote = note;
			}

			n++;
		}
	
		note = note->mNext;
	}

	return n;
}



void GrMusicSegmentView::selectInRect(const GrRectd &rect) const noexcept {

	if (mSegment) {

		GrRectd tempRect(rect);
		tempRect.makePositiveSize();

		GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
		while (note) {
			if (note->isVisible()) {
				if (tempRect.hit(note->_mNoteRect))
					note->select();
				else
					note->setSelected(note->mRemembered->isSelected());
			}
			note = note->mNext;
		}
	}
}



void GrMusicSegmentView::selectAllNotes() const noexcept {
	
	if (mSegment) {
		mSegment->selectAllNotes();
		needsDisplay();
	}
}



/*
 *	Modify
 *
 ********************************************************************************/


void GrMusicSegmentView::posStepSelectedNotes(i64_t step) noexcept {

	if (mSegment) {
		if (mSegment->posStepSelectedNotes(step) > 0)
			needsDisplay();
	}
}



void GrMusicSegmentView::pitchStepSelectedNotes(r32_t step) noexcept {

	if (mSegment) {
		if (mSegment->pitchStepSelectedNotes(step) > 0) {
			needsDisplay();
		}
	}
}



void GrMusicSegmentView::snapPitchSelectedNotes() noexcept {
	
	GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected()) {
			note->setPitch(std::round(note->pitch()));
		}
		note = note->mNext;
	}
	
	needsDisplay();
}



void GrMusicSegmentView::setLocationAngleSelectedNotes(r32_t angle) noexcept {
    
    GrMusicNote *note = mSegment->getFirstNoteActiveLayer();
    while (note) {
        if (note->isSelected()) {
            note->setAngle(angle);
        }
        note = note->mNext;
    }
    
    needsDisplay();
}



void GrMusicSegmentView::setSpatialPos(const GrVec3f &spatialPos, bool selectedOnly) noexcept {

    mNewNoteSpatialPos = spatialPos;
    if (mSegment->setAudioPos(spatialPos, selectedOnly))
        needsDisplay();
}



/*
 *	UI components
 *
 ********************************************************************************/



void GrMusicSegmentView::setAudioLocationControl(GrAudioLocationControl *audioLocationControl) noexcept {
	
	mAudioLocationControl = audioLocationControl;
	if (mAudioLocationControl) {
		mAudioLocationControl->setReceiverComponent(this);
	}
}



/*
 *	Helpers
 *
 ********************************************************************************/


r64_t GrMusicSegmentView::xFromPos(i64_t pos) const noexcept {
	return (r64_t)(pos - mViewport.mPosStart) / (mViewport.mPosEnd - mViewport.mPosStart) * mRect.mWidth;
}



i64_t GrMusicSegmentView::posFromX(r64_t x) const noexcept {
	return (i64_t)std::round((mViewport.mPosEnd - mViewport.mPosStart) * (x / mRect.mWidth) + mViewport.mPosStart);
}



r64_t GrMusicSegmentView::widthFromLength(r64_t length) const noexcept {
	return length / (mViewport.mPosEnd - mViewport.mPosStart) * mRect.mWidth;
}



r64_t GrMusicSegmentView::yFromPitch(r64_t pitch) const noexcept {
	return mRect.mHeight - (r64_t)(pitch - mViewport.mPitchStart) / (mViewport.mPitchEnd - mViewport.mPitchStart) * mRect.mHeight;
}



r64_t GrMusicSegmentView::pitchFromY(r64_t y) const noexcept {
	return (mViewport.mPitchEnd - mViewport.mPitchStart) * ((mRect.mHeight - y) / mRect.mHeight) + mViewport.mPitchStart;
}



/*
 *	Context menu
 *
 ********************************************************************************/


GrMenu *GrMusicSegmentView::buildContextMenu() noexcept {

	GrMenu *menu = new GrMenu();

	GrMenu *subMenu1 = menu->addSubMenu("Parameter");
	subMenu1->addItem("Spatial Angle and Distance", MENU_ITEM_SPATIAL_POSITION_MODE);
    subMenu1->addItem("Spatial Elevation", MENU_ITEM_SPATIAL_ELEVATION_MODE);
	subMenu1->addItem("Variable A", MENU_ITEM_VARIABLE_A_MODE);
	subMenu1->addItem("Variable B", MENU_ITEM_VARIABLE_B_MODE);
	subMenu1->addItem("Variable C", MENU_ITEM_VARIABLE_C_MODE);
	subMenu1->addItem("Variable D", MENU_ITEM_VARIABLE_D_MODE);
    subMenu1->addItem("Random Occurrence", MENU_ITEM_VARIABLE_RANDOM_OCCURRENCE);
	subMenu1->addItem("Random Velocity", MENU_ITEM_VARIABLE_RANDOM_VELOCITY);
	subMenu1->addItem("Random Pitch", MENU_ITEM_VARIABLE_RANDOM_PITCH);
    subMenu1->addItem("Random Pan", MENU_ITEM_VARIABLE_RANDOM_PAN);
    subMenu1->addItem("Random Delay", MENU_ITEM_VARIABLE_RANDOM_DELAY);

	GrMenu *subMenu2 = menu->addSubMenu("Time Signatures ...");
	subMenu2->addItem("2/4", 100);
	subMenu2->addItem("3/4", 101);
	subMenu2->addItem("4/4", 102);
	subMenu2->addItem("5/4", 103);
	subMenu2->addItem("4/8", 104);
	subMenu2->addItem("5/8", 105);
	subMenu2->addItem("6/8", 106);
	subMenu2->addItem("7/8", 107);

	menu->addSeparator();

	menu->addItem("Load ...", MENU_ITEM_LOAD);
	menu->addItem("Save as ...", MENU_ITEM_SAVE_AS);

	menu->addSeparator();

	menu->addItem("Import MIDI ...", MENU_ITEM_IMPORT_MIDI);
    menu->addItem("Import CSV ...", MENU_ITEM_IMPORT_CSV);

    menu->addItem("Export MIDI ...", MENU_ITEM_EXPORT_MIDI);
    
    
	menu->addSeparator();

	menu->addItem("Execute script ...", MENU_ITEM_EXEC_SCRIPT);
	menu->addItem("Execute last script", MENU_ITEM_EXEC_LAST_SCRIPT);

	menu->addSeparator();

	menu->addItem("Transform ...", MENU_ITEM_TRANSFORM);
	menu->addItem("Spatial position ...", MENU_ITEM_SPATIAL_POSITION);

	menu->addSeparator();

	menu->addItem("Copy", MENU_ITEM_COPY);
	menu->addItem("Paste", MENU_ITEM_PASTE);
    
    menu->addItem("Save to PDF ...", MENU_ITEM_SAVE_TO_PDF);



	menu->setAction(_menuAction, this);
	subMenu1->setAction(_menuAction, this);
	subMenu2->setAction(_menuAction, this);

	return menu;
}



void GrMusicSegmentView::_menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
	if (!infoPtr)
		return;
	
	GrMusicSegmentView *view = (GrMusicSegmentView *)infoPtr;
	if (!view)
		return;

	GrMusicSegment *segment = view->getSegment();
	
	switch (tag) {

		case MENU_ITEM_SPATIAL_POSITION_MODE:
			view->setParameterMode(ParameterMode::SpatialPosition);
			break;

        case MENU_ITEM_SPATIAL_ELEVATION_MODE:
            view->setParameterMode(ParameterMode::SpatialElevation);
            break;

        case MENU_ITEM_VARIABLE_A_MODE:
			view->setParameterMode(ParameterMode::VariableA);
			break;
			
		case MENU_ITEM_VARIABLE_B_MODE:
			view->setParameterMode(ParameterMode::VariableB);
			break;
			
		case MENU_ITEM_VARIABLE_C_MODE:
			view->setParameterMode(ParameterMode::VariableC);
			break;
			
		case MENU_ITEM_VARIABLE_D_MODE:
			view->setParameterMode(ParameterMode::VariableD);
			break;

        case MENU_ITEM_VARIABLE_RANDOM_OCCURRENCE:
            view->setParameterMode(ParameterMode::RandomOccurrence);
            break;

        case MENU_ITEM_VARIABLE_RANDOM_VELOCITY:
			view->setParameterMode(ParameterMode::RandomVelocity);
			break;

		case MENU_ITEM_VARIABLE_RANDOM_PITCH:
			view->setParameterMode(ParameterMode::RandomPitch);
			break;

        case MENU_ITEM_VARIABLE_RANDOM_PAN:
            view->setParameterMode(ParameterMode::RandomPan);
            break;
			
        case MENU_ITEM_VARIABLE_RANDOM_DELAY:
            view->setParameterMode(ParameterMode::RandomDelay);
            break;

        case MENU_ITEM_TRANSFORM:
			segment->transform(true);
			view->needsDisplay();
			break;

		case MENU_ITEM_LOAD:
			segment->loadFile();
			view->needsDisplay();
			break;
			
		case MENU_ITEM_SAVE_AS:
			segment->saveFileAs();
			break;

		case MENU_ITEM_IMPORT_MIDI:
			segment->loadMIDIFile();
			view->needsDisplay();
			break;
			
        case MENU_ITEM_IMPORT_CSV:
            segment->loadCSVFile();
            view->needsDisplay();
            break;

        case MENU_ITEM_EXEC_SCRIPT:
			segment->execScript();
			view->needsDisplay();
			break;
			
		case MENU_ITEM_EXEC_LAST_SCRIPT:
			segment->execLastScript();
			view->needsDisplay();
			break;

        case MENU_ITEM_SAVE_TO_PDF:
            view->savePDF(GrApp::desktopDirPath() + "/Score Segment.pdf");
            break;
            
		case 100:	segment->set(4, 2, 4); view->needsDisplay(); break;
		case 101:	segment->set(4, 3, 4); view->needsDisplay(); break;
		case 102:	segment->set(4, 4, 4); view->needsDisplay(); break;
		case 103:	segment->set(4, 5, 4); view->needsDisplay(); break;
		case 104:	segment->set(8, 4, 4); view->needsDisplay(); break;
		case 105:	segment->set(8, 5, 4); view->needsDisplay(); break;
		case 106:	segment->set(8, 6, 4); view->needsDisplay(); break;
		case 107:	segment->set(8, 7, 4); view->needsDisplay(); break;
	}
}
