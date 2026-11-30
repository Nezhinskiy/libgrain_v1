//
//  GrMusicScoreView.cpp
//  graGrLibinlib
//
//  Created by Roald Christesen on 19.03.14.
//

#include "GrMusicScoreView.h"
#include "GrGraphicContext.h"
#include "GrMusicSegmentView.h"
#include "GrMusicSegment.h"
#include "GrMusicTrack.h"
#include "GrMusicTempo.h"
#include "GrMusicPart.h"
#include "GrMusicSection.h"
#include "GrApp.h"
#include "GrButton.h"
#include "GrView.h"
#include "GrMenu.h"
#include "GrIconButton.h"
#include "GrGradient.h"



GrMusicScoreView::GrMusicScoreView(const GrRectd &rect) noexcept : GrView(rect) {

	mComponentType = GrComponentType::MusicScoreView;

	mHandlesMouseMoved = true;
	mCanGetFocus = true;

	mPlayheadRect.zero();


	// Track UI
	
//	GrIcon *trackSelectIcon = GrApp::getIcon(GrApp::IconIndex::TinyPlus);	Todo
	GrRectd trackSelectIconRect(mControlsWidth - 1 - 22, mTrackYOffs + 1, 22, mTrackHeight - 1);

	for (i32_t i = 0; i < GrMusicScore::MAX_TRACK_COUNT; i++) {
		trackSelectIconRect.mY += mTrackHeight;
	}
	
	buildContextMenu();
}



GrMusicScoreView::~GrMusicScoreView() noexcept {

	GR_RELEASE(mScore);
	delete mContextMenu;
}



void GrMusicScoreView::updateBeforeDrawing(const GrRectd &dirtyRect) noexcept {

	if (mScore) {
		mScore->sortItems();
		mItemCount = mScore->itemCount();
		mHighlightedItemCount = mScore->highlightedItemCount();
	}
	else {
		mItemCount = 0;
		mHighlightedItemCount = 0;
	}
	
    mBoundsRect = boundsRect();

	r64_t x = mControlsWidth;
	r64_t w = mBoundsRect.mWidth - mControlsWidth;
	
	mSectionAreaRect.set(x, 0, w, mSectionHeight);
    mPlayheadAreaRect.set(x, mSectionAreaRect.y2() + 1, w, mPlayheadAreaHeight);
    
    r64_t y = mPlayheadAreaRect.y2() + 1;
	mControlsRect.set(0, 0, mControlsWidth, height());
    mScoreTitleRect.set(0, mPlayheadAreaRect.mY, mControlsRect.mWidth, mPlayheadAreaRect.mHeight);

    mTrackAreaRect.set(x, y, w, height() - y);
	mTracksHeight = getTrackCount() * mTrackHeight;
	mTrackMaxYOffs = mTracksHeight + mTrackHeight - mTrackAreaRect.mHeight + 3;
    if (mTrackMaxYOffs < 0) {
        mTrackMaxYOffs = 0;
    }
    mTrackYOffs = Gr::clampReal64(mTrackYOffs, 0, mTrackMaxYOffs);


	_updateRange();
	
	mViewColor = uiColor(Gr::UI_COLOR_VIEW);
	mEditorColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
	mViewIsDark = mEditorColor.isDark();

	mBGColor = uiColor(Gr::UI_COLOR_BG);
	mBGSelectedColor = uiColor(Gr::UI_COLOR_BG_SELECTED);
	mFGColor = uiColor(Gr::UI_COLOR_FG);
	mFGSelectedColor = uiColor(Gr::UI_COLOR_FG_SELECTED);
	mLineColor = uiColor(Gr::UI_COLOR_LINE);
	mGridColor = uiColor(Gr::UI_COLOR_GRID);
	mItemBorderColor = uiColor(Gr::UI_COLOR_FG);


	GrRectd trackSelectIconRect(mControlsWidth - 2 - 22, 1 - mTrackYOffs, 22, mTrackHeight - 2);
}



void GrMusicScoreView::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext gc(this);

	
    mDefaultTrackColor = uiColor(Gr::UI_COLOR_ELEMENT_DEFAULT);

    
    // Draw the background

    gc.setFillColor(mEditorColor);
    gc.fillRect(mBoundsRect);
	
	if (mScore != nullptr) {

		drawSections(gc, dirtyRect);
		drawTracks(gc, dirtyRect);
		drawItems(gc, dirtyRect);

        gc.setFillColor(mLineColor);
        gc.fillRect(0, mTrackAreaRect.mY, mBoundsRect.mWidth, 1);
		
		
		if (mDragMode == DragMode::Select) {
			drawDragRect(gc, mDragRect);
		}

        drawPlayhead(gc, dirtyRect);
        drawControls(gc, dirtyRect);
	}
	else {
		drawCenteredMessage(gc, "Nothing connected", nullptr, uiFGColor());
	}
	
	
	drawFocusFrame(gc);


	if (GrApp::isDebugInfoInViews()) {

		char buffer[256];
		GrVec2d pos(10, 10);

		snprintf(buffer, 256, "mDragMode: %d", (i32_t)mDragMode);
        gc.drawDebugText(buffer, pos);

		snprintf(buffer, 256, "mTrackHeight: %f, mTrackYOffs: %f, mTrackMaxYOffs: %f", mTrackHeight, mTrackYOffs, mTrackMaxYOffs);
        gc.drawDebugText(buffer, pos);

		if (mScore) {

			char bpmBuffer[GrFix::STR_BUFFER_SIZE];
			mScore->bpm().toStr(bpmBuffer, GrFix::STR_BUFFER_SIZE, GR_FIX_DECIMAL_PRECISION);
			snprintf(buffer, 256, "bpm: %s", bpmBuffer);
            gc.drawDebugText(buffer, pos);

			snprintf(buffer, 256, "track count: %d", mScore->trackCount());
            gc.drawDebugText(buffer, pos);

			snprintf(buffer, 256, "selectedTrackIndex: %d", mScore->selectedTrackIndex());
            gc.drawDebugText(buffer, pos);

			snprintf(buffer, 256, "item count: %d", mScore->itemCount());
            gc.drawDebugText(buffer, pos);
		}
	}
}



void GrMusicScoreView::handleMouseDown(const GrEvent &event) noexcept {
	
    if (mScore == nullptr) {
        return;
    }

    if (mControlsRect.hit(event.getMouseDownPos())) {
        
        Gr::beep();
        return;
    }

    
    if (event.isAltPressedOnly()) {
        mRememberedPos = posFromViewX(event.getMouseDownPos().mX);
        mRememberedViewLeftPos = mViewLeftPos;
        mRememberedViewRightPos = mViewRightPos;
        mDragMode = DragMode::ZoomView;
        return;
    }

	if (mPlayheadRect.hit(event.getMouseDownPos())) {
		mDragMode = DragMode::Playhead;
		return;
	}
	
    if (mPlayheadAreaRect.hit(event.getMouseDownPos())) {
		setPlayheadByViewX(event.getMouseDownX());
		mDragMode = DragMode::Playhead;
		return;
	}

	
	mDragMode = DragMode::Nothing;
	mDragItem = nullptr;
	
	if (mHitItem && mHitDetail != GrMusicScoreHitDetail::Nothing) {

		if (mHitDetail == GrMusicScoreHitDetail::Head) {
			mRememberedPos = mHitItem->getPos();
			mRememberedLength = mHitItem->mLength;
			mDragMode = DragMode::ItemHead;
		}
		else if (mHitDetail == GrMusicScoreHitDetail::Tail) {
			mRememberedPos = mHitItem->getPos();
			mRememberedLength = mHitItem->mLength;
			mDragMode = DragMode::ItemTail;
		}
		else if (mHitDetail == GrMusicScoreHitDetail::PartLoop) {
			GrMusicPart *part = (GrMusicPart *)mHitItem;
			mRememberedPos = part->mPos + part->mLoopPos;
			mDragMode = DragMode::PartLoop;
		}
		else if (mHitDetail == GrMusicScoreHitDetail::PartNewLoop) {
			GrMusicPart *part = (GrMusicPart *)mHitItem;
			mRememberedPos = part->mPos + part->mLength;
			mDragMode = DragMode::PartLoop;
		}
		
		return;
	}

	
	GrMusicSection *section = hitSection(event.getMouseDownPos());
	if (section) {
		deselectAllSections();
		section->select();
		needsDisplay();
		return;
	}


	GrMusicItem *item = hitItem(event.getMouseDownPos());
	if (item) {
		if (!event.isShiftPressed() && !item->isSelected()) {
			deselectAllItems();
			
			if (item->isPart()) {
				GrMusicPart *part = (GrMusicPart *)item;
				if (mSegmentView != nullptr) {
					mSegmentView->setSegment(part->getSegment());
				}
			}
		}

		item->setSelected(event.isShiftPressed() ? !item->isSelected() : true);

		if (item->isSelected() && !event.isShiftPressed() && !item->isLocked()) {
			mDragMode = DragMode::Item;
			mDragItem = item;
			
			mRememberedTrackIndex = item->getTrackIndex();
			mRememberedPos = item->getPos();

			rememberAllItems();
		}
		
		needsDisplay();
		return;
	}

	
	startDragRect(event);
	mDragMode = DragMode::Select;
	if (!event.isShiftPressed())
		deselectAllItems();
}



void GrMusicScoreView::handleRightMouseDown(const GrEvent &event) noexcept {

	mContextMenu->popUp(this, event.getMouseDownPos() + GrVec2d(2, 8));
	event.rightMousePressedFinished();
}



void GrMusicScoreView::handleMouseDrag(const GrEvent &event) noexcept {

    if (mScore == nullptr) {
        return;
    }
    
    if (mDragMode == DragMode::ZoomView) {
        
        r32_t zoomX = event.getDragZoomX(100);

        mViewLeftPos = mRememberedPos - (mRememberedPos - mRememberedViewLeftPos) * zoomX;
        mViewRightPos = mRememberedPos + (mRememberedViewRightPos - mRememberedPos) * zoomX;
        needsDisplay();

        return;
    }

    
    if (mHitDetail == GrMusicScoreHitDetail::PartNewLoop) {
        mHitDetail = GrMusicScoreHitDetail::PartLoop;
    }

	r64_t mouseDeltaX = event.getMouseDragDeltaX();
	r64_t posDelta =	posDeltaFromViewDelta(mouseDeltaX);
	

	if (mDragMode == DragMode::Select) {
		
		GrVec2d pos = event.getMousePos();
        pos.mX = Gr::clampReal64(pos.mX, mTrackAreaRect.mX, mTrackAreaRect.x2());
        pos.mY = Gr::clampReal64(pos.mY, mPlayheadAreaRect.mY, mTrackAreaRect.y2());
		
		mDragRect.setPos2(pos);
		selectItemsInRect(mDragRect);
		needsDisplay();
	}
    else if (mDragMode == DragMode::Playhead) {
		setPlayheadByViewX(event.getMouseX());
	}
	else if (mDragMode == DragMode::Item) {
		i32_t trackDelta = (i32_t)std::round(event.getMouseDragDeltaY() / mTrackHeight);
		posDelta = movePos(mRememberedPos, mouseDeltaX);
		dragSelectedItems(posDelta, trackDelta);
		mScore->setMustSortItems();
		needsDisplay();
	}
	else if (mDragMode == DragMode::ItemHead) {
		posDelta = movePos(mRememberedPos, mouseDeltaX);
		mHitItem->mPos = mRememberedPos + posDelta;
		mHitItem->mLength = Gr::clampReal64(mRememberedLength - posDelta, 1, DBL_MAX);
		mScore->setMustSortItems();
		needsDisplay();
	}
	else if (mDragMode == DragMode::ItemTail) {
		posDelta = movePos(mRememberedPos + mRememberedLength, mouseDeltaX);
		mHitItem->mLength = Gr::clampReal64((mRememberedPos + mRememberedLength + posDelta - mRememberedPos), 1, DBL_MAX);
		mScore->setMustSortItems();
		needsDisplay();
	}
	else if (mDragMode == DragMode::PartLoop) {
		GrMusicPart *part = (GrMusicPart *)mHitItem;

		posDelta = movePos(mRememberedPos, mouseDeltaX);
		r64_t pos = mRememberedPos + posDelta;

		part->mLoopPos = pos - part->mPos;
		if (part->mLoopPos < 1)
			part->mLoopPos = 1;

		if (part->mLoopPos >= mHitItem->mLength)
			part->disableLoop();

		needsDisplay();
	}
}



void GrMusicScoreView::handleMouseUp(const GrEvent &event) noexcept {

	if (!mScore)
		return;

	if (mDragMode != DragMode::Nothing) {
		if (mDragMode == DragMode::Select) {
			mScore->selectTouchedItems();
		}

		mDragMode = DragMode::Nothing;
		mHitDetail = GrMusicScoreHitDetail::Nothing;
		needsDisplay();
	}
}



void GrMusicScoreView::handleMouseEntered(const GrEvent &event) noexcept {
}



void GrMusicScoreView::handleMouseExited(const GrEvent &event) noexcept {
}



void GrMusicScoreView::handleMouseMoved(const GrEvent &event) noexcept {

	if (!mScore)
		return;
	
	GrVec2d mousePos = this->mousePos();

	GrMusicItem *newHitItem = nullptr;
	GrMusicScoreHitDetail newHitDetail = GrMusicScoreHitDetail::Nothing;
	
	if (auto items = getItemsPtr()) {

        GrRefListIterator iter(items, true);
		while (auto item = (GrMusicItem *)iter.next()) {

			if ((mHighlightedItemCount == 0 || item->isSelected()) && !item->isLocked()) {

				GrMusicScoreHitDetail detail = item->hitDetail(mousePos, this);
				if (detail != GrMusicScoreHitDetail::Nothing) {
					newHitDetail = detail;
					newHitItem = item;
				}
			}

			if ((mHighlightedItemCount == 0 || item->isSelected()) && item->mViewRect.hit(mousePos))
				break;
		}
	}

	if (newHitItem != mHitItem) {
		mHitItem = newHitItem;
		needsDisplay();
	}

	if (newHitDetail != mHitDetail) {
		mHitDetail = newHitDetail;
		needsDisplay();
	}
}



void GrMusicScoreView::handleScrollWheel(const GrEvent &event) noexcept {

	if (width() > 1) {

		r64_t dx = event.getDeltaX() / mHorizontalScale * GrApp::scrollWheelSpeed();
		mViewLeftPos -= dx;
		mViewRightPos -= dx;

		r64_t dy = event.getDeltaY() * GrApp::scrollWheelSpeed();
		mTrackYOffs -= dy;

		needsDisplay();
	}
}



void GrMusicScoreView::handleMagnification(const GrEvent &event) noexcept {
	
	r64_t scale = 1.0 / event.getValue();
	r64_t pivot = posFromViewX(event.getMouseX());

	mViewLeftPos = pivot + (mViewLeftPos - pivot) * scale;
	mViewRightPos = pivot + (mViewRightPos - pivot) * scale;

	fireActionAndDisplay();
}



void GrMusicScoreView::handleKeyDown(const GrEvent &event) noexcept {

	if (event.isSingleKeyChar()) {
		switch (event.getKeyChar()) {
			case NSBackspaceCharacter:
			case NSDeleteCharacter:
				removeSelectedItems();
				break;

//			case NSUpArrowFunctionKey:
//			case NSDownArrowFunctionKey:
				
			case NSLeftArrowFunctionKey: scroll(0.25f); break;
			case NSRightArrowFunctionKey: scroll(-0.25f); break;
			case NSDownArrowFunctionKey: mTrackYOffs += mTrackHeight; needsDisplay(); break;
			case NSUpArrowFunctionKey: mTrackYOffs -= mTrackHeight; needsDisplay(); break;

			case '+': zoom(2); break;
			case '-': zoom(0.5f); break;
			case 'f': zoomSelected(); break;

			// TODO: implement ...
//			case 'h': break;
//			case 'f': [self zoomFit]; break;
//			case 'c': [self scrollToMouse]; break;
//			case 's': [self showRegionLeft]; break;
//			case 'e': [self showRegionRight]; break;
//			case 'i': [self setRegionLeftToMouseX]; break;
//			case 'o': [self setRegionRightToMouseX]; break;
//			case 'n': [self addRegionAtSelection]; break;
//			case 'l': [self toggleLockedSelectedItems]; break;
//			case ' ': [self fireCustomAction:10 mousePressed:false data:nullptr]; break;
				
			default:
				break;
		}
	}
}



bool GrMusicScoreView::hit(const GrVec2d &pos) noexcept {

	return mScore != nullptr;
}



void GrMusicScoreView::drawSections(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
	if (!mScore)
		return;


    GrRefListIterator iter(mScore->sectionsPtr());
	while (auto section = (GrMusicSection *)iter.next()) {
		
		// Is the section visible

		if (section->pos() <= mViewRightPos && section->endPos() >= mViewLeftPos) {
				
			section->setVisibility(true);

            GrRectd viewRect;
            viewRect.mX = posToViewX(section->pos());
            viewRect.mY = 4;
            viewRect.mWidth = posToViewX(section->endPos()) - viewRect.mX;
            viewRect.mHeight = 16;
            section->setViewRect(viewRect);

			GrRectd rect = viewRect;
			rect.inset(1);


			// Draw

			if (rect.mWidth > 0.2f) {

                gc.save();
                gc.addRoundRectPath(rect, 3);
                gc.clipPath();

				if (section->isSelected())
                    gc.setFillColor(mBGSelectedColor);
				else
                    gc.setFillColor(mBGColor);
                gc.fillRect(rect);
					
				if (viewRect.mWidth > 20) {
						
					GrRGB textColor = section->isSelected() ? mFGSelectedColor : mFGColor;
					char buffer[100];
					snprintf(buffer, 100, "%d/%d", section->beatCount(), section->beatType());
                    gc.drawTextInRect(buffer, viewRect, GrAlignment::Center, GrApp::smallUiFont(), textColor);
				}

                gc.restore();
			}
				
				
				
			// Grid
				
			GrRectd lineRect(posToViewX(section->pos()) - 0.5, 24, 2, height() - 24);
			
			r64_t xStep = mHorizontalScale * 64.0 / section->beatType();

			i32_t barCount = section->barCount();
			i32_t beatCount = section->beatCount();

			r32_t barGridAlpha = 1.0f;
			r32_t beatGridAlpha = xStep > 8 ? 0.25f : 0.25f * xStep / 32;
			r64_t firstX = lineRect.mX;
			bool showBeatSubGrid = mShowBeatSubGrid && beatGridAlpha > 0.1f;
			
			for (i32_t barIndex = 0; barIndex < barCount; barIndex++) {

                gc.setFillColor(mGridColor, barIndex == 0 ? 1 : barGridAlpha);
                gc.fillRect(lineRect);
				lineRect.mX += xStep;
				
				if (barGridAlpha < 0.1f)
					break;

				if (showBeatSubGrid) {
                    gc.setFillColor(mGridColor, beatGridAlpha);
					for (i32_t beatIndex = 1; beatIndex < beatCount; beatIndex++) {
                        gc.fillRect(lineRect);
						lineRect.mX += xStep;
					}
				}
				else
					lineRect.mX += (section->beatCount() - 1) * xStep;
				
				if (barIndex == 0) {
					if ((lineRect.mX - firstX) < 3)
						break;
					barGridAlpha = (lineRect.mX - firstX) / 30;
					if (barGridAlpha > 1)
						barGridAlpha = 1;
				}
			}
		}
		else
			section->setVisibility(false);
	}
}



void GrMusicScoreView::drawTracks(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
    if (mScore == nullptr) {
        return;
    }

    auto tracks = getTracks();
    if (tracks == nullptr) {
        return;
    }
	

	GrRectd lineRect(0, 0, mBoundsRect.mWidth, 1);
	
	r64_t trackX = mControlsWidth;
	r64_t trackWidth = mBoundsRect.mWidth - mControlsWidth;
	r64_t trackY = mTrackAreaRect.mY - std::round(mTrackYOffs);
	i32_t trackIndex = 0;
	
//	i32_t selectedTrackIndex = getSelectedTrackIndex();

    GrRefListIterator iter(tracks);
	while (auto track = (GrMusicTrack *)iter.next()) {

		track->mViewRect.set(trackX, trackY, trackWidth, mTrackHeight);
		
//		if (trackIndex == selectedTrackIndex) {
//			gc.setFillColor(mFGColor, 0.08f);
//			gc.fillRect(track->mViewRect);
//		}

		if (trackY > mTrackAreaRect.mY) {
			lineRect.mY = trackY;
            gc.setFillColor(mGridColor);
            gc.fillRect(lineRect);
		}

		trackY += mTrackHeight;
		trackIndex++;
	}

	lineRect.mY = trackY;
    gc.setFillColor(mGridColor);
    gc.fillRect(lineRect);
}



void GrMusicScoreView::drawItem(GrGraphicContext &gc, const GrRectd &dirtyRect, GrMusicItem *item) noexcept {

	updateItemViewRect(item);

	if (item->draws()) {

		GrRectd itemRect = item->mViewRect;
		bool itemIsTempo = item->isTempo();
		bool itemIsPart = item->isPart();

		bool clipFlag = false;
		if (itemIsPart && itemRect.mY < mTrackAreaRect.mY) {
			GrRectd clipRect = itemRect.intersection(mTrackAreaRect);
            gc.save();
            gc.clipRect(clipRect);
			clipFlag = true;
		}
		
		GrRGB color = item->mColor;
        if (color.isInvalid()) {
            color = mDefaultTrackColor;
        }

        // GrRGB color = item->mLocked ? lockedColor : item->mColor;	// Todo: Implement drawing style for locked. May be with stripes?
		
		r32_t alpha = 1.0f;
		if (mHighlightedItemCount > 0 && (!item->isSelected() && !item->isTouched()))
			alpha = 0.25f;
			
		GrRGB tempColor(mEditorColor, item->mColor, alpha);
		GrRGB textColor = tempColor.uiTextColor(!item->isLocked());
			
		GrRectd fillRect = itemRect;
			
		if (itemIsTempo) {
			
            gc.setFillColor(color, alpha);
            gc.fillRect(fillRect);
		}
		else if (itemIsPart) {
				
			GrMusicPart *part = (GrMusicPart *)item;
				
			if (part->mLoopPos > 0 && part->mLoopPos < part->mLength) {
					
				r64_t loopX = posToViewX(part->mPos + part->mLoopPos);
				r64_t loopWidth = loopX - itemRect.mX;
				if (loopWidth < 0)
					loopWidth = 0;
						
				fillRect.mWidth = loopX - itemRect.mX;
					
                gc.setFillColor(color, alpha);
                gc.fillRect(fillRect);
						
				GrRGB loopFillColor(color, mEditorColor, 0.2f);
						
				fillRect.mX = loopX;
				fillRect.mWidth = itemRect.x2() - loopX;
						
                gc.setFillColor(loopFillColor, alpha);
                gc.fillRect(fillRect);
						
				if (loopWidth > 2) {
							
                    gc.setFillColor(mEditorColor, 0.5f);
							
					GrRectd lineRect(loopX - 0.5f, itemRect.mY, 1, itemRect.mHeight);
					i32_t loopIndex = 1;
					while (lineRect.mX < itemRect.x2()) {
                        gc.fillRect(lineRect);
						loopIndex++;
						lineRect.mX = posToViewX(part->mPos + part->mLoopPos * loopIndex) - 0.5f;
					}
				}
			}
			else {
                gc.setFillColor(color, alpha);
                gc.fillRect(fillRect);
			}
		}
		
		
		if (item == mHitItem) {

			GrRGB handleColor = color;
			if (color.hsvValue() > 0.4f)
				handleColor.scaleValue(0.7f);
			else
				handleColor.scaleValue(1.8f);

            gc.setFillColor(handleColor);

			GrRectd handleRect = item->mViewRect;
			r64_t handleWidth = Gr::clampReal64(item->mViewRect.mWidth, 1, 8);

			if (mHitDetail == GrMusicScoreHitDetail::Head) {
				handleRect.mWidth = handleWidth;
                gc.fillRect(handleRect);
			}
			else if (mHitDetail == GrMusicScoreHitDetail::Tail) {
				handleRect.mX += handleRect.mWidth - handleWidth;
				handleRect.mWidth = handleWidth;
                gc.fillRect(handleRect);
			}
			else if (mHitDetail == GrMusicScoreHitDetail::PartNewLoop) {
				handleRect.mX += handleRect.mWidth - handleWidth;
				handleRect.mWidth = handleWidth;
				handleRect.mY += handleRect.mHeight * 2 / 3;
				handleRect.mHeight /= 3;
                gc.fillRect(handleRect);
			}
			else if (mHitDetail == GrMusicScoreHitDetail::PartLoop) {
				GrMusicPart *part = (GrMusicPart *)item;
				
				if (part->mLoopPos < 0) {
					handleRect.mX += handleRect.mWidth - handleWidth;
					handleRect.mWidth = handleWidth;
					handleRect.mY += handleRect.mHeight * 2 / 3;
					handleRect.mHeight /= 3;
                    gc.fillRect(handleRect);
				}
				else {
					handleRect.mX = part->getLoopViewX(this) - 4.5f;
					handleRect.mWidth = 4;
                    gc.fillRect(handleRect);
				}
			}
		}
		
		GrRectd textRect = item->mViewRect;
		textRect.inset(2);
		
		if (textRect.mWidth > 6) {
			
            gc.save();
            gc.clipRect(textRect);
			
			if (itemIsTempo) {

				GrMusicTempo *tempo = (GrMusicTempo *)item;

				char buffer[GrFix::STR_BUFFER_SIZE];
				tempo->mBPM.toStr(buffer, GrFix::STR_BUFFER_SIZE, GR_FIX_DECIMAL_PRECISION);
                gc.drawTextInRect(buffer, textRect, GrAlignment::Center, GrApp::smallUiFont(), textColor, alpha);
				
			}
			else if (itemIsPart) {
				
				GrMusicPart *part = (GrMusicPart *)item;
                gc.drawTextInRect(part->mName, textRect, GrAlignment::Center, GrApp::smallUiFont(), textColor, alpha);
			}
			
            gc.restore();
		}
		
		if (clipFlag)
            gc.restore();
	}
}



void GrMusicScoreView::drawItems(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
    if (mScore == nullptr || mItemCount < 0) {
        return;
    }
	
    auto items = getItemsPtr();
	if (items != nullptr) {

        GrRefListIterator iter(items);
		
		// Init all items and 'predraw' items, if necessary

		bool bgFlag = mHighlightedItemCount > 0 && mHighlightedItemCount != mItemCount;
        gc.setFillColor(mEditorColor);

		while (auto item = (GrMusicItem *)iter.next()) {
			updateItemViewRect(item);
			if (bgFlag && !item->isSelected() && item->draws()) {
				
				GrRectd rect = item->mViewRect;
				if (rect.intersect(mTrackAreaRect)) {
                    gc.fillRect(rect);
				}
			}
		}

		// Draw all items
		
		iter.reset();
		while (auto item = (GrMusicItem *)iter.next()) {
            if (item != mHitItem) {
                drawItem(gc, dirtyRect, item);
            }
		}
		
        if (mHitItem != nullptr) {
            drawItem(gc, dirtyRect, mHitItem);
        }
	}
}



void GrMusicScoreView::drawControls(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

    if (dirtyRect.hit(mControlsRect) == false) {
        return;     // Not visible
    }


    gc.setFillColor(mEditorColor);
    gc.fillRect(mControlsRect);

	
    // i32_t selectedTrackIndex = getSelectedTrackIndex();

	GrRectd lineRect(0, mTrackAreaRect.mY - std::round(mTrackYOffs), mControlsWidth, 1);
	GrRectd trackRect(0, lineRect.mY, mControlsWidth, mTrackHeight);

    gc.setFillColor(mLineColor, 1.0f);

	i32_t n = getTrackCount();
	for (i32_t trackIndex = 0; trackIndex < n; trackIndex++) {
		
		GrMusicTrack *track = mScore->trackAtIndex(trackIndex);
		if (track) {

			GrRectd colorRect(mControlsWidth - 12, trackRect.mY + 3, 10, mTrackHeight - 5);
            gc.setFillColor(track->mColor);
            gc.fillRoundRect(colorRect, 2);
			
			GrRectd textRect = trackRect;
			textRect.inset(0, 3, 0, 10);

            gc.drawTextInRect(track->getName(), textRect, GrAlignment::Left, font(), mFGColor);

            gc.setFillColor(mLineColor, 1.0f);
            gc.fillRect(lineRect);
		}

		lineRect.mY += mTrackHeight;
        trackRect.moveDown();
	}
    
    
    // Draw "Add Track" Button
    
    {
        GrRectd rect = trackRect.centeredSquare();
        rect.inset(3);
        gc.setFillColor(uiColor(Gr::UI_COLOR_BG));
        gc.fillCircle(rect);
    }

    gc.setFillColor(mLineColor, 0.4f);
    gc.fillRect(lineRect);
	

    {
        // Title
//        GrRectd rect(0, 0, mControlsRect.mWidth, 40);
        
        gc.setFillColor(mEditorColor);
        gc.fillRect(mScoreTitleRect);
        GrRectd rect = mScoreTitleRect;
        rect.inset(0, 0, 0, 10);
        gc.drawTextInRect("Score", rect, GrAlignment::Left, GrApp::titleUiFont(), mFGColor);

        // Horizontal line between title and tracks
//        gc.setFillColor(mLineColor);
//        rect.mY = mControlsRect.mY;
//        rect.mHeight = 1;
//        gc.fillRect(rect);
        
        // Vertical line between controls and segment part
        GrRectd lineRect(mControlsRect.x2() - 1, 0, 1, mBoundsRect.mHeight);
        gc.setFillColor(mLineColor);
        gc.fillRect(lineRect);
    }
}



void GrMusicScoreView::drawPlayhead(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
	if (mScore && mEnabled) {

		r64_t x = getPlayheadViewX();
		mPlayheadRect.set(x - 4, 0, 8, height());
		
		GrRectd rect(x - 2, 0, 4, height());
		
        gc.setFillColor(mEditorColor, 0.6f);
        gc.fillRect(rect);
		rect.set(x - 1, 0, 2, rect.mHeight);
        gc.setFillColor(mFGColor);
        gc.fillRect(rect);
	}
}



r64_t GrMusicScoreView::posFromViewX(r64_t x, GrMusicSection *section) const noexcept {
	
	if (section) {
		return (r64_t)(x - section->viewRectX()) / mHorizontalScale;
	}

	return 0;
}




r64_t GrMusicScoreView::movePos(r64_t pos, r64_t deltaX) const noexcept {

	r64_t newX = posToViewX(pos) + deltaX;
	r64_t newPos = 0;

	i32_t sectionIndex = getSectionIndexAtViewX(newX);

	if (sectionIndex == -1) {
		newPos = 0;
	}
//	else if (sectionIndex == -2) {	TODO: ...
//		GrMusicSection *section = mScore->getLastSection();
//		newPos = section->getPos() + section->getLength();
//	}
	else

		if (mSnap) {
		GrMusicSection *section = mScore->sectionAtIndex(sectionIndex);
		if (section) {

			if (mSnap) {
				r64_t startX = section->viewRectX();
				r64_t endX = section->viewRect().x2();
				r64_t f = (newX - startX) / (endX - startX);
				i32_t n = std::round(f * section->length() / getSnapGridStep());
				newPos = section->pos() + n * getSnapGridStep();
			}
			else {
				newPos = posFromViewX(newX);
			}
		}
	}
	else {
		return posDeltaFromViewDelta(deltaX);
	}


	return newPos - pos;
}



void GrMusicScoreView::zoom(r64_t factor) noexcept {
	
	if (factor > FLT_EPSILON) {
		r64_t range = mViewRightPos - mViewLeftPos;
		r64_t center = mViewLeftPos + range / 2;
	
		range /= factor;
		mViewLeftPos = center - range / 2;
		mViewRightPos = center + range / 2;
		_updateRange();
		needsDisplay();
	}
}



void GrMusicScoreView::zoomSelected() noexcept {

	if (mScore) {
		
		i32_t n = 0;

		r64_t min = DBL_MAX;	// All items
		r64_t max = -DBL_MAX;

		r64_t minS = DBL_MAX;	// Selected items
		r64_t maxS = -DBL_MAX;

		GrRefListIterator iter(mScore->itemsPtr());
        while (auto item = (GrMusicItem *)iter.next()) {
            if (item->isPart()) {
                auto part = (GrMusicPart *)item;
                r64_t x1 = part->getPos();
                r64_t x2 = x1 + part->getLength();
                if (part->isSelected()) {
                    if (x1 < minS)
                        minS = x1;
                    if (x2 > maxS)
                        maxS = x2;
                    n++;
                }
                if (x1 < min)
                    min = x1;
                if (x2 > max)
                    max = x2;
            }
        }

		if (n > 0) {
			min = minS;
			max = maxS;
		}

		mViewLeftPos = min - (max - min) / 40;
		mViewRightPos = max + (max - min) / 40;
		_updateRange();
		needsDisplay();
	}
}



void GrMusicScoreView::scroll(r64_t value) noexcept {

	r64_t range = mViewRightPos - mViewLeftPos;
	r64_t delta = range * value;
	
	mViewLeftPos -= delta;
	mViewRightPos -= delta;
	
	needsDisplay();
}



void GrMusicScoreView::setScore(GrMusicScore *score) noexcept {

	if (score != mScore) {
		GR_RELEASE(mScore);
		GR_RETAIN(score);
		mScore = score;
	}
}



void GrMusicScoreView::setTrackHeight(i32_t height) noexcept {
	
	GR_CLAMP(height, 20, 60);
	if (height != mTrackHeight) {
		mTrackHeight = height;
		needsDisplay();
	}
}



r64_t GrMusicScoreView::getPlayheadViewX() const noexcept {
	
	return mScore ? posToViewX(mScore->playheadPos()) : 0;
}



void GrMusicScoreView::setPlayheadByViewX(r64_t x) noexcept {

	if (mScore) {
		mScore->setPlayheadPos(posFromViewX(x));
		needsDisplay();
	}
}



/*
 *	Section
 *
 ********************************************************************************/


i32_t GrMusicScoreView::getSectionIndexAtViewX(r64_t x) const noexcept {

	if (mScore) {

		i32_t index = 0;
        GrRefListIterator iter(mScore->sectionsPtr());
		while (auto section = (GrMusicSection *)iter.next()) {
		
			if (section->hit(x) == true) {
				return index;
			}
			
			if (index == 0) {
                if (x < section->viewRectX()) {
                    return -1;	// Left
                }
			}
			
			index++;
		}

		return mScore->sectionCount() - 1;	// Last section index
	}
	
	return -3;	// Nothing
}



GrMusicSection *GrMusicScoreView::hitSection(GrVec2d pos) noexcept {
	
    auto  sections = getSectionsPtr();
	if (sections != nullptr) {

        GrRefListIterator iterator(sections, true);
		while (auto section = (GrMusicSection *)iterator.next()) {
			if (section->isVisible()) {
				if (section->hit(pos)) {
					return section;
				}
			}
		}
	}

	return nullptr;
}



void GrMusicScoreView::deselectAllSections() noexcept {

	if (mScore)
		mScore->deselectAllSections();
}



/*
 *	Item
 *
 ********************************************************************************/



i32_t GrMusicScoreView::getItemCount() const noexcept {

	return mScore ? mScore->itemCount() : 0;
}



GrMusicItem *GrMusicScoreView::getItemAtIndex(i32_t index) const noexcept  {
	
	return mScore ? mScore->itemAtIndex(index) : nullptr;
}



void GrMusicScoreView::updateItemViewRect(GrMusicItem *item) const noexcept {

	if (item) {

		r64_t x0 = posToViewX(item->mPos) + 1;
		r64_t x1 = posToViewX(item->mPos + item->mLength) - 1;
		r64_t w = x1 - x0;
		if (w < 2)
			w = 2;

		if (item->isTempo()) {
			item->mViewRect.set(x0, mPlayheadAreaRect.mY + 2, w, mPlayheadAreaRect.mHeight - 4);
			item->mVisibleRect = item->mViewRect;
			item->setVisible(item->hit(mPlayheadAreaRect));
		}
		else if (item->isPart()) {
			GrMusicPart *part = (GrMusicPart *)item;
			item->mViewRect.set(x0, mTrackAreaRect.mY - std::round(mTrackYOffs) + part->mTrackIndex * mTrackHeight + 4, w, mTrackHeight - 3);
			
			item->mVisibleRect = item->mViewRect;
			item->mVisibleRect.intersect(mTrackAreaRect);
			item->setVisible(item->hit(mTrackAreaRect));
		}
	}
}



GrMusicItem *GrMusicScoreView::hitItem(GrVec2d pos) noexcept {

    auto items = getItemsPtr();
    if (items == nullptr) {
        return nullptr;
    }
	
    GrRefListIterator iter(items, true);
	while (auto item = (GrMusicItem *)iter.next()) {
		if (item->isHitable()) {
			if (item->mVisibleRect.hit(pos) == true) {
				return item;
			}
		}
	}
	
	return nullptr;
}



void GrMusicScoreView::selectItemsInRect(const GrRectd &rect) noexcept {

    auto items = getItemsPtr();
	if (items != nullptr) {

        GrRefListIterator iterator(items, true);
		while (auto item = (GrMusicItem *)iterator.next()) {
			if (item->isHitable()) {
				item->setTouched(item->mVisibleRect.hit(rect));
			}
		}
	
		needsDisplay();
	}
}



void GrMusicScoreView::deselectAllItems() noexcept {

	if (mScore != nullptr) {
		mScore->deselectAllItems();
		needsDisplay();
	}
}



void GrMusicScoreView::rememberAllItems() noexcept {
	
    if (mScore != nullptr) {
        mScore->rememberAllItems();
    }
}



void GrMusicScoreView::dragSelectedItems(r64_t posDelta, i32_t trackDelta) noexcept {

    auto items = getItemsPtr();
	if (items != nullptr) {

		i32_t trackCount = getTrackCount();
	
        GrRefListIterator iter(items, true);
		while (auto item = (GrMusicItem *)iter.next()) {

			if (item->isSelected() && item->isLocked() == false) {
				item->mPos = item->mRememberedPos + posDelta;
				item->mTrackIndex = Gr::clampInt32(item->mRememberedTrackIndex + trackDelta, 0, trackCount - 1);
			}
		}
	}
}



void GrMusicScoreView::setLockedOfSelectedItems(bool locked) noexcept {

	if (mScore != nullptr) {
		mScore->setLockedOfSelectedItems(locked);
		needsDisplay();
	}
}



void GrMusicScoreView::toggleLockedSelectedItems() noexcept {
	
	if (mScore != nullptr) {
		mScore->toggleLockedSelectedItems();
		needsDisplay();
	}
}



void GrMusicScoreView::setColorOfSelectedItems(const GrRGB &color) noexcept {
	
	if (mScore != nullptr) {
		mScore->setColorOfSelectedItems(color);
		needsDisplay();
	}
}



void GrMusicScoreView::removeSelectedItems() noexcept {

	if (mScore != nullptr) {
		mScore->removeSelectedItems();
		needsDisplay();
	}
}



/*
 *	Tracks
 *
 ********************************************************************************/



i32_t GrMusicScoreView::getTrackCount() const noexcept {

	return mScore ? mScore->trackCount() : 0;
}



i32_t GrMusicScoreView::getSelectedTrackIndex() const noexcept {

	return mScore ? mScore->selectedTrackIndex() : 0;
}



GrRefList *GrMusicScoreView::getTracks() const noexcept {

	return mScore ? mScore->tracksPtr() : nullptr;
}



bool GrMusicScoreView::selectTrack(i32_t index) noexcept {

    if (mScore == nullptr) {
        return false;
    }
	
	if (mScore->setSelectedTrackIndex(index) == true) {
		needsDisplay();
	}
	
	return false;
}



/*
 *	Context menu
 *
 ********************************************************************************/


GrMenu *GrMusicScoreView::buildContextMenu() noexcept {

	GrMenu *menu = mContextMenu = new GrMenu();

    auto scoreMenu = menu->addSubMenu("Score", SUBMENU_SCORE);
    scoreMenu->addItem("New ...", MENU_ITEM_NEW_SCORE);
    scoreMenu->addItem("Open ...", MENU_ITEM_OPEN_SCORE);
    scoreMenu->addItem("Close", MENU_ITEM_CLOSE_SCORE);
    scoreMenu->addItem("Save", MENU_ITEM_SAVE_SCORE);
    scoreMenu->addItem("Save as ...", MENU_ITEM_SAVE_SCORE_AS);

	
    menu->addItem("Add Track ...", MENU_ITEM_ADD_TRACK);
	menu->addItem("Add Segment ...", MENU_ITEM_ADD_SEGMENT);
	
	GrMenu *snapMenu = menu->addSubMenu("Snap", SUBMENU_SNAP);
	snapMenu->addItem("OFF", MENU_ITEM_SNAP_OFF);
	snapMenu->addItem("1/1", MENU_ITEM_SNAP_1_1);
	snapMenu->addItem("1/2", MENU_ITEM_SNAP_1_2);
	snapMenu->addItem("1/4", MENU_ITEM_SNAP_1_4);
	snapMenu->addItem("1/8", MENU_ITEM_SNAP_1_8);
	snapMenu->addItem("1/16", MENU_ITEM_SNAP_1_16);
	snapMenu->addItem("1/32", MENU_ITEM_SNAP_1_32);
	snapMenu->addItem("1/64", MENU_ITEM_SNAP_1_64);
	snapMenu->setItemState(MENU_ITEM_SNAP_1_64, GrMenu::ItemState::On);


    menu->setAction(_menuAction, this);
    scoreMenu->setAction(_menuAction, this);
	snapMenu->setAction(_menuAction, this);
	

	_menuUpdateSnapState();

	return menu;
}



void GrMusicScoreView::_menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
	if (!infoPtr)
		return;
	
	auto view = (GrMusicScoreView *)infoPtr;
	if (!view)
		return;

    auto score = view->getScore();
    if (!score)
        return;
		
	switch (tag) {

		case MENU_ITEM_ADD_SEGMENT:
            score->addPartWithSegment(0, 64, 64, 4, 4, 4);
            view->needsDisplay();
            break;

        case MENU_ITEM_ADD_TRACK:
            score->addTrack();
            view->needsDisplay();
			break;
		
		case MENU_ITEM_SNAP_OFF: view->setSnapFactor(0); break;
		case MENU_ITEM_SNAP_1_1: view->setSnapFactor(1); break;
		case MENU_ITEM_SNAP_1_2: view->setSnapFactor(2); break;
		case MENU_ITEM_SNAP_1_4: view->setSnapFactor(4); break;
		case MENU_ITEM_SNAP_1_8: view->setSnapFactor(8); break;
		case MENU_ITEM_SNAP_1_16: view->setSnapFactor(16); break;
		case MENU_ITEM_SNAP_1_32: view->setSnapFactor(32); break;
		case MENU_ITEM_SNAP_1_64: view->setSnapFactor(64); break;
	}
}



void GrMusicScoreView::_menuUpdateSnapState() noexcept {
	
	if (mContextMenu) {
		GrMenu *snapMenu = mContextMenu->getSubMenu(SUBMENU_SNAP);
		if (snapMenu) {
			for (i32_t tag = MENU_ITEM_SNAP_OFF; tag <= MENU_ITEM_SNAP_1_64; tag++)
				snapMenu->setItemState(tag, GrMenu::ItemState::Off);
		}

		i32_t tag = MENU_ITEM_SNAP_OFF;
		if (mSnap) {
			switch (mSnapFactor) {
				case 1: tag = MENU_ITEM_SNAP_1_1; break;
				case 2: tag = MENU_ITEM_SNAP_1_2; break;
				case 4: tag = MENU_ITEM_SNAP_1_4; break;
				case 8: tag = MENU_ITEM_SNAP_1_8; break;
				case 16: tag = MENU_ITEM_SNAP_1_16; break;
				case 32: tag = MENU_ITEM_SNAP_1_32; break;
				case 64: tag = MENU_ITEM_SNAP_1_64; break;
			}
		}

		snapMenu->setItemState(tag, GrMenu::ItemState::On);
	}
}
