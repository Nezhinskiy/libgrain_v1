//
//  GrAudioSampleMapView.cpp
//  GrLib
//
//  Created by Roald Christesen on 06.04.16.
//

#include "GrAudioSampleMapView.h"
#include "GrAudioSampleSound.h"
#include "GrAudioSampleMap.h"
#include "GrGraphicContext.h"
#include "GrNSView.h"
#include "GrView.h"
#include "GrAudio.h"
#include "GrMenu.h"
#include "GrImage.h"
#include "GrLine.h"



GrAudioSampleMapView::GrAudioSampleMapView(const GrRectd &rect) noexcept : GrViewport(rect) {

	mComponentType = GrComponentType::AudioSampleMapView;
	mDelayed = true;
	mFlippedView = false;
    mKeepProportions = false;

    mCanGetFocus = true;
	mPadding.set(3.0f);


	setRange(-1, 128, -1, 128);

	mDragMode = DragMode::Nothing;
	
	
	GrComponent::DraggedType dragTypes[] = { GrComponent::DraggedType::Filenames, GrComponent::DraggedType::Undefined };
	registerDraggedTypes(dragTypes);


	mContextMenu = _buildContextMenu();
}



GrAudioSampleMapView::~GrAudioSampleMapView() noexcept {
}



GrAudioSampleMapView *GrAudioSampleMapView::add(GrView *view, const GrRectd &rect) {
	
	GrAudioSampleMapView *audioSampleMapView = nullptr;
	if (view) {
		audioSampleMapView = new GrAudioSampleMapView(rect);
		view->addComponent(audioSampleMapView);
	}

	return audioSampleMapView;
}



void GrAudioSampleMapView::drawVerticalGrid(GrGraphicContext &gc) noexcept {

	r32_t alpha = 1.0f;
	r32_t pitchStepWidth = widthToView(1);
	if (pitchStepWidth < 6.0f) {
		alpha = std::pow(pitchStepWidth / 6.0f, 2.0f);
	}
	
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
	GrRGB gridColor = uiColor(Gr::UI_COLOR_GRID);

    gc.setStrokeColor(bgColor);
    gc.setFillColor(gridColor, alpha * 0.3f);
    gc.setStrokeSolid();
	r32_t strokeWitdh = widthToView(0.05);
	if (strokeWitdh < 1.0f)
		strokeWitdh = 1.0f;
    gc.setStrokeWidth(strokeWitdh);


	r32_t y1 = yToView(-8);
	r32_t y2 = yToView(128 + 8);
	r32_t x = xToView(0);
	r32_t xStep = widthToView(1);
	r32_t w = widthToView(1);
	r32_t h = heightToView(128 + 2 * 8);
	
	for (i32_t pitch = 0; pitch < 128; pitch++) {
		
		switch (pitch % 12) {
			case GrAudio::C:
			case GrAudio::F:
                gc.strokeLine(x, y1, x, y2);
			case GrAudio::D:
			case GrAudio::E:
			case GrAudio::G:
			case GrAudio::A:
			case GrAudio::B:
                gc.fillRect(x, y1, w, h);
				break;
		}
		
		x += xStep;
	}
	
    gc.strokeLine(x, y1, x, y2);
}



void GrAudioSampleMapView::drawHorizontalGrid(GrGraphicContext &gc) noexcept {
	
	GrRGB gridColor = uiColor(Gr::UI_COLOR_GRID);
    gc.setStrokeColor(gridColor);
    gc.setStrokeSolid();
    gc.setStrokeWidth(1);
	
	
	r32_t x1 = 0.0f;
	r32_t x2 = width();
	r32_t y = yToView(0);
	r32_t yStep = heightToView(16);
	
	GrLined line(xToView(0), 0, xToView(128), 0);
	for (i32_t velocity = 0; velocity <= 128; velocity += 16) {
        gc.strokeHorizontalLine(x1, x2, y);
		y += yStep;
	}
}



void GrAudioSampleMapView::drawItem(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept {
	
	if (item) {
		
		bool selected = item->isSelected();

		GrRGB bgColor = selected ? mSelectedItemColor : mItemColor;
		GrRGB fgColor = selected ? mSelectedPitchHandleColor : mPitchHandleColor;
		GrRGB overlapColor(1.0f, 0.1f, 0.1f);
		overlapColor.setBlend(bgColor, 0.6f);

		GrRectd itemRect, pitchRect;
		getItemRect(item, itemRect, pitchRect);
		itemRect.inset(1.0f);
		
		if (itemRect.usable()) {

			if (item == mDropDestinationItem && mDragEntered)
                gc.setFillColor(0.0f, 0.8f, 0.3f);	// TODO:!!!!!
			else
                gc.setFillColor(bgColor);

            gc.fillRect(itemRect);

            gc.setFillColor(overlapColor);
			for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
				GrAudioSampleItem *testItem = mSampleMap->getItem(i);
				if (testItem &&
					testItem->mGroupIndex == mGroupIndex &&
					testItem != item) {
					GrRectd testItemRect;
					getItemRect(testItem, testItemRect);
//					testItemRect.inset(1.0f);
					if (testItemRect.intersect(itemRect)) {
                        gc.fillRect(testItemRect);
					}
				}
			}
		}
	}
}



void GrAudioSampleMapView::drawItemBorder(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept {
	
	if (item) {
		
		GrRGB borderColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
		
		GrRectd itemRect, pitchRect;
		getItemRect(item, itemRect, pitchRect);
		itemRect.inset(1.0f);
		
		if (itemRect.usable()) {
			
            gc.setStrokeColor(borderColor);
            gc.strokeRect(itemRect, 1.0f);
		}
	}
}



void GrAudioSampleMapView::drawItemPitch(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept {
	
	if (item) {
		
		GrRectd itemRect, pitchRect;
		getItemRect(item, itemRect, pitchRect);

		if (pitchRect.usable()) {

			GrRGB fgColor = item->isSelected() ? mSelectedPitchHandleColor : mPitchHandleColor;
            gc.setFillColor(fgColor);
            gc.fillCircle(pitchRect, 1, 6);

            gc.save();
			
			GrRectd textRect = pitchRect;
			textRect.mY += textRect.mHeight * 2;
			GrRGB textColor = uiColor(Gr::UI_COLOR_EDITOR_FG);

            gc.scale(textRect.centerX(), textRect.mY, 0.1f / widthFromView(1));
			char text[100];
			snprintf(text, 100, "%d", item->getSoundCount());
            gc.drawTextInRect(text, textRect, GrAlignment::Bottom, GrApp::smallUiFont(), textColor);
			
            gc.restore();
		}
	}
}



void GrAudioSampleMapView::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext gc(this);
    gc.save();
	

	GrRectd boundsRect = this->boundsRect();

	GrRGB bgColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
	GrRGB fgColor = uiColor(Gr::UI_COLOR_EDITOR_FG);
	GrRGB infoBGColor = uiColor(Gr::UI_COLOR_BG_SELECTED);
	GrRGB infoFGColor = uiColor(Gr::UI_COLOR_FG_SELECTED);

	mItemColor = uiColor(Gr::UI_COLOR_BG);
	mSelectedItemColor = uiColor(Gr::UI_COLOR_FG);
	mPitchHandleColor.setBlend(mItemColor, uiColor(Gr::UI_COLOR_FG), 0.2f);
	mSelectedPitchHandleColor = uiColor(Gr::UI_COLOR_BG);


	// Draw the background
	
    gc.setFillColor(bgColor);
    gc.fillRect(boundsRect);
	
	
	if (mSampleMap) {
		
		drawVerticalGrid(gc);
		drawHorizontalGrid(gc);
		
        gc.setStrokeWidth(1);


		// Draw all items

		for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
			GrAudioSampleItem *item = mSampleMap->getItem(i);
			if (item && item != mHitItem) {
				if (!item->isSelected() && item->mGroupIndex == mGroupIndex)
					drawItem(gc, mSampleMap->getItem(i));
			}
		}

		mSelectedItemCount = 0;
		mSelectedItem = nullptr;
		
		for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
			GrAudioSampleItem *item = mSampleMap->getItem(i);
			if (item && item != mHitItem) {
				if (item->isSelected() && item->mGroupIndex == mGroupIndex) {
					drawItem(gc, mSampleMap->getItem(i));
					mSelectedItemCount++;
					mSelectedItem = item;
				}
			}
		}
		
		if (mHitItem) {
			if (mHitItem->isSelected()) {
				mSelectedItemCount++;
				mSelectedItem = mHitItem;
			}
			drawItem(gc, mHitItem);
		}

		
		//
		
		for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
			GrAudioSampleItem *item = mSampleMap->getItem(i);
			if (item->mGroupIndex == mGroupIndex) {
				drawItemBorder(gc, mSampleMap->getItem(i));
			}
		}
		
		
		//
		
		for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
			GrAudioSampleItem *item = mSampleMap->getItem(i);
			if (item->mGroupIndex == mGroupIndex) {
				drawItemPitch(gc, mSampleMap->getItem(i));
			}
		}

		
		
		if (mSelectedItemCount == 1 && mSelectedItem && mDragMode != DragMode::Select) {

			mHitItem = mSelectedItem;

			GrFont *font = this->font();
			GrRectd itemRect, pitchRect;
			getItemRect(mSelectedItem, itemRect, pitchRect);
			
			r32_t handleWidth = 34;
			r32_t handleHeight = 20;
			r32_t handleSpacing = 3;
			
			mHandleRects[HANDLE_CENTER].set(pitchRect.centerX() - handleWidth / 2.0f, pitchRect.y2() + handleSpacing, handleWidth, handleHeight);
			mHandleRects[HANDLE_LEFT].set(itemRect.mX - handleWidth - handleSpacing, itemRect.centerY() - handleHeight / 2.0f, handleWidth, handleHeight);
			mHandleRects[HANDLE_RIGHT].set(itemRect.x2() + handleSpacing, itemRect.centerY() - handleHeight / 2.0f, handleWidth, handleHeight);
			mHandleRects[HANDLE_BOTTOM].set(itemRect.centerX() - handleWidth / 2.0f, itemRect.mY - handleHeight - handleSpacing, handleWidth, handleHeight);
			mHandleRects[HANDLE_TOP].set(itemRect.centerX() - handleWidth / 2.0f, itemRect.y2() + handleSpacing, handleWidth, handleHeight);

			if (mHandleRects[HANDLE_CENTER].mY < mHandleRects[HANDLE_LEFT].y2() + handleSpacing)
				mHandleRects[HANDLE_CENTER].mY = mHandleRects[HANDLE_LEFT].y2() + handleSpacing;
			if (mHandleRects[HANDLE_TOP].mY < mHandleRects[HANDLE_CENTER].y2() + handleSpacing)
				mHandleRects[HANDLE_TOP].mY = mHandleRects[HANDLE_CENTER].y2() + handleSpacing;
			if (mHandleRects[HANDLE_BOTTOM].mY > mHandleRects[HANDLE_LEFT].mY - handleHeight - handleSpacing)
				mHandleRects[HANDLE_BOTTOM].mY = mHandleRects[HANDLE_LEFT].mY - handleHeight - handleSpacing;
			
			i32_t itemData[DATA_COUNT];
			getItemData(mSelectedItem, itemData);

			char textBuffer[100];

			if (mDragMode != DragMode::MoveHiVelocity) {
				GrAudio::getPitchString(itemData[DATA_PITCH], false, 100, textBuffer);
				drawInfoRectAtPos(gc, textBuffer, mHandleRects[HANDLE_CENTER], font, infoBGColor, infoFGColor, 0.9f);
			}
			
			GrAudio::getPitchString(itemData[DATA_LO_PITCH], false, 100, textBuffer);
			drawInfoRectAtPos(gc, textBuffer, mHandleRects[HANDLE_LEFT], font, fgColor, bgColor);

			GrAudio::getPitchString(itemData[DATA_HI_PITCH], false, 100, textBuffer);
			drawInfoRectAtPos(gc, textBuffer, mHandleRects[HANDLE_RIGHT], font, fgColor, bgColor);

			snprintf(textBuffer, 100, "%d", itemData[DATA_LO_VELOCITY]);
			drawInfoRectAtPos(gc, textBuffer, mHandleRects[HANDLE_BOTTOM], font, fgColor, bgColor);

			snprintf(textBuffer, 100, "%d", itemData[DATA_HI_VELOCITY]);
			drawInfoRectAtPos(gc, textBuffer, mHandleRects[HANDLE_TOP], font, fgColor, bgColor);
		}

	

		// Draw key labels

		static const char *labels[9] = { "C0", "C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8" };
		
		for (i32_t i = 0; i < 9; i++) {
			
            gc.save();

			r32_t pitch = GrAudio::PITCH_C0 + i * 12;
			GrRectd rect(pitch, 0, 1, 1);
			transformRectToView(rect);
			rect.mHeight = rect.mWidth;
			rect.mY -= rect.mWidth * 3.0f;
			GrRGB textColor = uiColor(Gr::UI_COLOR_EDITOR_FG);

            gc.scale(rect, rect.mWidth / 8.0f);
            gc.drawTextInRect(labels[i], rect, GrAlignment::Center, GrApp::smallUiFont(), textColor);
			
            gc.restore();
		}
 	}
	else {
		drawCenteredMessage(gc, "No Sample Map", nullptr, uiFGColor());
	}

	
	if (mDragMode == DragMode::Select)
		drawDragRect(gc, mDragRect);
		
	
	drawFocusFrame(gc);

    gc.restore();
}



void GrAudioSampleMapView::handleMouseDown(const GrEvent &event) noexcept {

	GrApp::sendMessageToObject("Test Receiver", "Hello object, here is a message for you", this);	// TODO:!!!!
//	GrAppObject *ao = GrApp::getObject("Test Receiver");		TODO:!!!!!
//	if (ao) {
//		ao->print();
//	}
//	else {
//		printf("No ao\n");
//	}
	
	if (mSampleMap) {
		
		GrVec2d mouseDownPos = event.getMouseDownPos();
		bool startDrag = true;


		if (event.isAltPressedOnly()) {
			
			// Zoom

			remember();
			mDragMode = DragMode::ZoomView;
			return;
		}

		
		if (mSelectedItemCount == 1 && mSelectedItem) {

			for (i32_t i = 0; i < HANDLE_COUNT; i++) {

				if (mHandleRects[i].hit(mouseDownPos)) {
					
					switch (i) {
						case HANDLE_CENTER:
							mRememberedHandleValue = mSelectedItem->mPitch;
							mDragMode = DragMode::MovePitch;
							break;

						case HANDLE_LEFT:
							mRememberedHandleValue = mSelectedItem->mLoPitch;
							mDragMode = DragMode::MoveLoPitch;
							break;
						
						case HANDLE_RIGHT:
							mRememberedHandleValue = mSelectedItem->mHiPitch;
							mDragMode = DragMode::MoveHiPitch;
							break;

						case HANDLE_BOTTOM:
							mRememberedHandleValue = mSelectedItem->mLoVelocity;
							mDragMode = DragMode::MoveLoVelocity;
							break;
							
						case HANDLE_TOP:
							mRememberedHandleValue = mSelectedItem->mHiVelocity;
							mDragMode = DragMode::MoveHiVelocity;
							break;
					}
					return;
				}
			}
		}

		
		GrAudioSampleItem *item = getItemAtPos(mouseDownPos);
		if (item) {

			if (event.isShiftPressedOnly()) {
				
				// Toggle selection
				
				item->toggleSelect();
				if (!item->isSelected())
					startDrag = false;
			}
			else {
				if (item->isSelected()) {
					
					// Move selected items
					
					mHitItem = item;
					mDragMode = DragMode::MoveItems;
				}
				else {
					
					// Select item and start moving item
					
					deselectAllItems();
					item->select();
					mHitItem = item;
					mDragMode = DragMode::MoveItems;
					mMinPitchDelta = -item->mLoPitch;
					mMaxPitchDelta = 127 - item->mHiPitch;
					mMinVelocityDelta = -item->mLoVelocity;
					mMaxVelocityDelta = 127 - item->mHiVelocity;
				}
			}
		}
		else {
			if (!event.isShiftPressedOnly())
				deselectAllItems();
		}


		if (startDrag && mDragMode == DragMode::Nothing) {
			startDragRect(event.getMouseDownPos());
			mDragMode = DragMode::Select;
		}
	}
}



void GrAudioSampleMapView::handleRightMouseDown(const GrEvent &event) noexcept {
	
	if (mContextMenu) {
		
		GrVec2d pos = mMouseDownPos = event.getMouseDownPos();
		
		GrAudioSampleItem *item = getItemAtPos(mMouseDownPos);
		i32_t pitch = getMouseDownPitch();
		i32_t velocity = getMouseDownVelocity();
		
		bool canAddSample = item == nullptr && pitch >= 0 && pitch < 128 && velocity >= 0 && velocity < 128;
		mContextMenu->setItemEnabled(MENU_ITEM_ADD_SAMPLE, canAddSample);
		mDropDestinationItem = item;
		needsDisplay();

		pos.translate(2, 8);
		mContextMenu->popUp(this, pos);
		event.rightMousePressedFinished();
	}
}



void GrAudioSampleMapView::handleMouseDrag(const GrEvent &event) noexcept {

	if (!mSampleMap)
		return;
	
	if (mDragMode == DragMode::ZoomView) {
		dragZoom(event);
	}
	else if (mDragMode == DragMode::Select) {

        updateDragRect(event.getMousePos());
		
		GrRectd selectRect = mDragRect;
		selectRect.makePositiveSize();

		i32_t itemCount = mSampleMap->getItemCount();
		for (i32_t itemIndex = 0; itemIndex < itemCount; itemIndex++) {
				
			GrAudioSampleItem *item = mSampleMap->getItem(itemIndex);
				
			if (item) {
				bool tempSelectFlag = false;
				if (hitItem(item, selectRect) > 0)
					tempSelectFlag = true;
				item->setTempSelected(tempSelectFlag);
			}
		}

		needsDisplay();
	}
	else if (mHitItem) {
		
		bool mustDisplay = false;
		mPitchDelta = std::roundf(widthFromView(event.getMouseDragDeltaX()));
		mVelocityDelta = std::roundf(heightFromView(event.getMouseDragDeltaY()));
		
		switch (mDragMode) {
			case DragMode::MoveItems:
				GR_CLAMP(mPitchDelta, mMinPitchDelta, mMaxPitchDelta);
				GR_CLAMP(mVelocityDelta, mMinVelocityDelta, mMaxVelocityDelta);
				switch (event.getDragDirection()) {
					case GrEvent::DragDirection::Horizontal: mVelocityDelta = 0; break;
					case GrEvent::DragDirection::Vertical: mPitchDelta = 0; break;
					default: break;
				}
				mustDisplay = true;
				break;

			case DragMode::MovePitch:
				mustDisplay = mHitItem->setPitch(mRememberedHandleValue + mPitchDelta);
				break;

			case DragMode::MoveLoPitch:
				mustDisplay = mHitItem->setLoPitch(mRememberedHandleValue + mPitchDelta);
				break;
				
			case DragMode::MoveHiPitch:
				mustDisplay = mHitItem->setHiPitch(mRememberedHandleValue + mPitchDelta);
				break;
				
			case DragMode::MoveLoVelocity:
				mustDisplay = mHitItem->setLoVelocity(mRememberedHandleValue + mVelocityDelta);
				break;
				
			case DragMode::MoveHiVelocity:
				mustDisplay = mHitItem->setHiVelocity(mRememberedHandleValue + mVelocityDelta);
				break;
				
			default:
				break;
		}

		if (mustDisplay)
			needsDisplay();
	}
}



void GrAudioSampleMapView::handleMouseUp(const GrEvent &event) noexcept {

	if (mSampleMap) {

		if (mDragMode == DragMode::Select) {
		
			mSampleMap->fixTempSelect();
			updateMoveItemsDeltaRange();
		}
		else if (mDragMode == DragMode::MoveItems) {

			mSampleMap->moveItems(mGroupIndex, mPitchDelta, mVelocityDelta, true);
			updateMoveItemsDeltaRange();
		}
		else if (mDragMode == DragMode::MoveLoPitch ||
				 mDragMode == DragMode::MoveHiPitch ||
				 mDragMode == DragMode::MoveLoVelocity ||
				 mDragMode == DragMode::MoveHiVelocity) {

			updateMoveItemsDeltaRange();
		}

		mSampleMap->mustUpdateCells();
	}

	mDragMode = DragMode::Nothing;
	mPitchDelta = 0;
	mVelocityDelta = 0;
	mHitItem = nullptr;

	needsDisplay();
}



void GrAudioSampleMapView::handleMouseEntered(const GrEvent &event) noexcept {

	if (mSampleMap) {
		needsDisplay();
	}
}



void GrAudioSampleMapView::handleMouseExited(const GrEvent &event) noexcept {

	if (mSampleMap) {
		needsDisplay();
	}
}



void GrAudioSampleMapView::handleMouseMoved(const GrEvent &event) noexcept {

	if (mSampleMap && mMouseInView && mDragMode == DragMode::Nothing) {
		needsDisplay();
	}
}



void GrAudioSampleMapView::handleKeyDown(const GrEvent &event) noexcept {
	
	if (!mSampleMap)
		return;
	
	if (event.isSingleKeyChar()) {
		switch (event.getKeyChar()) {
			case GrKeyCode::Backspace:
			case GrKeyCode::Delete:
				deleteSelected();
				break;
				
			case GrKeyCode::FunctionUpArrow:
				mRange.scrollUp();
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionDownArrow:
				mRange.scrollDown();
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionLeftArrow:
				mRange.scrollLeft();
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionRightArrow:
				mRange.scrollRight();
				fireAction();
				needsDisplay();
				break;
				
			case '+':
				mRange.zoomIn();
				fireAction();
				needsDisplay();
				break;
				
			case '-':
				mRange.zoomOut();
				fireAction();
				needsDisplay();
				break;
				
			case 'h':
				setRange(-4, 127 + 4, -8, 127 + 8);
				needsDisplay();
				break;

			case 'f':
				zoomSelected();
				break;
				
			case 'a':
				if (event.isCommandPressed()) {
					mSampleMap->selectItems(mGroupIndex, true);
					needsDisplay();
				}
				break;

			default:
				break;
		}
	}
}



void GrAudioSampleMapView::handleDraggingEntered() noexcept {

	needsDisplay();
}



void GrAudioSampleMapView::handleDraggingExited() noexcept {

	needsDisplay();
}



void GrAudioSampleMapView::handleDraggingUpdated() noexcept {
	
	GrVec2d mousePos = this->mousePos();
	GrAudioSampleItem *item = getItemAtPos(mousePos);
	if (item != mDropDestinationItem) {
		mDropDestinationItem = item;
		needsDisplay();
	}
}



void GrAudioSampleMapView::filesDropped(const GrStringList &pathList) noexcept {
	
	if (mDropDestinationItem) {

        GrStringListIterator paths(pathList);
        while (auto path = paths.next()) {
			mDropDestinationItem->addSound(48.0f, 0.0f, *path);
		
//		GrVec2d mousePos = getMousePos();
//		printf("%d: %s ... audio: %d\n   mouse: %f, %f\n",
//			   i, paths->getStringPtr(i), Gr::isAudioFile(paths->getStringPtr(i)),
//			   mousePos.mX, mousePos.mY);
		}

		mDropDestinationItem = nullptr;
		needsDisplay();
	}
}



void GrAudioSampleMapView::getItemRect(GrAudioSampleItem *item, GrRectd &outRect) const noexcept {
	
	if (item) {

		i32_t itemData[DATA_COUNT];
		getItemData(item, itemData);

		outRect.mX = itemData[DATA_LO_PITCH];
		outRect.mWidth = itemData[DATA_HI_PITCH] - itemData[DATA_LO_PITCH] + 1;
		outRect.mY = itemData[DATA_LO_VELOCITY];
		outRect.mHeight = itemData[DATA_HI_VELOCITY] - itemData[DATA_LO_VELOCITY] + 1;

		transformRectToView(outRect);
	}
}



void GrAudioSampleMapView::getItemRect(GrAudioSampleItem *item, GrRectd &outRect, GrRectd &outPitchRect) const noexcept {
	
	if (item) {
		
		i32_t itemData[DATA_COUNT];
		getItemData(item, itemData);
		
		outRect.mX = itemData[DATA_LO_PITCH];
		outRect.mWidth = itemData[DATA_HI_PITCH] - itemData[DATA_LO_PITCH] + 1;
		outRect.mY = itemData[DATA_LO_VELOCITY];
		outRect.mHeight = itemData[DATA_HI_VELOCITY] - itemData[DATA_LO_VELOCITY] + 1;

		transformRectToView(outRect);
		
		outPitchRect.mWidth = widthToView(0.5f);
		outPitchRect.mHeight = GR_MIN(outPitchRect.mWidth, outRect.mHeight / 2.0f);
		outPitchRect.mX = xToView(0.25f + itemData[DATA_PITCH]);
		outPitchRect.mY = outRect.centerY() - outPitchRect.mHeight / 2.0f;
	}
}



void GrAudioSampleMapView::getItemData(GrAudioSampleItem *item, i32_t *outData) const noexcept {

	if (item && outData) {
	
		outData[DATA_PITCH] = item->mPitch;
		outData[DATA_LO_PITCH] = item->mLoPitch;
		outData[DATA_HI_PITCH] = item->mHiPitch;
		outData[DATA_LO_VELOCITY] = item->mLoVelocity;
		outData[DATA_HI_VELOCITY] = item->mHiVelocity;

		if (mDragMode == DragMode::MoveItems && item->isSelected()) {
			
			outData[DATA_PITCH] = Gr::clampInt32(outData[DATA_PITCH] + mPitchDelta, 0, 127);
			outData[DATA_LO_PITCH] = Gr::clampInt32(outData[DATA_LO_PITCH] + mPitchDelta, 0, outData[DATA_PITCH]);
			outData[DATA_HI_PITCH] = Gr::clampInt32(outData[DATA_HI_PITCH] + mPitchDelta, outData[DATA_PITCH], 127);
			outData[DATA_LO_VELOCITY] = Gr::clampInt32(outData[DATA_LO_VELOCITY] + mVelocityDelta, 0, 127);
			outData[DATA_HI_VELOCITY] = Gr::clampInt32(outData[DATA_HI_VELOCITY] + mVelocityDelta, outData[DATA_LO_VELOCITY], 127);
		}
	}
}



i32_t GrAudioSampleMapView::hitItem(GrAudioSampleItem *item, GrVec2d &pos) noexcept {
	
	if (item) {

		if (item->mGroupIndex == mGroupIndex) {
			GrRectd itemRect, pitchRect;
			getItemRect(item, itemRect, pitchRect);
		
			if (pitchRect.hit(pos))
				return 2;
		
			if (itemRect.hit(pos))
				return 1;
		}
	}
	
	return 0;
}



i32_t GrAudioSampleMapView::hitItem(GrAudioSampleItem *item, GrRectd &rect) noexcept {
	
	if (item) {
		
		if (item->mGroupIndex == mGroupIndex) {
			GrRectd itemRect, pitchRect;
			getItemRect(item, itemRect, pitchRect);
		
			if (pitchRect.hit(rect))
				return 2;
		
			if (itemRect.hit(rect))
				return 1;
		}
	}
	
	return 0;
}



GrAudioSampleItem *GrAudioSampleMapView::getItemAtPos(GrVec2d &pos) noexcept {
	
	if (mSampleMap) {
		
		i32_t itemCount = mSampleMap->getItemCount();
		
		for (i32_t itemIndex = itemCount - 1; itemIndex >= 0; itemIndex--) {
			
			GrAudioSampleItem *item = mSampleMap->getItem(itemIndex);
			
			if (item) {
				if (hitItem(item, pos) > 0)
					return item;
			}
		}
	}
	
	return nullptr;
}



void GrAudioSampleMapView::setGroup(i32_t groupIndex) noexcept {
	
	
	if (GrAudioSampleMap::isGroupIndex(groupIndex) && groupIndex != mGroupIndex) {
		mGroupIndex = groupIndex;
		mHitItem = nullptr;
		deselectAllItems();
		needsDisplay();
	}
}



void GrAudioSampleMapView::zoomSelected() noexcept {

	if (mSampleMap) {
		
		i32_t n = 0;
		i32_t minX = 127;
		i32_t maxX = 0;
		i32_t minY = 127;
		i32_t maxY = 0;

		i32_t itemCount = mSampleMap->getItemCount();
		for (i32_t itemIndex = 0; itemIndex < itemCount; itemIndex++) {
			if (GrAudioSampleItem *item = mSampleMap->getItem(itemIndex)) {
				if (item->mGroupIndex == mGroupIndex && item->isSelected()) {
					if (item->mLoPitch < minX)
						minX = item->mLoPitch;
					if (item->mHiPitch > maxX)
						maxX = item->mHiPitch;
					if (item->mLoVelocity < minY)
						minY = item->mLoVelocity;
					if (item->mHiVelocity > maxY)
						maxY = item->mHiVelocity;
					n++;
				}
			}
		}
		
		if (n > 0) {
			setRange(minX - 8, maxX + 8, minY - 8, maxY + 8);
			needsDisplay();
		}
	}
}



void GrAudioSampleMapView::deleteSelected() noexcept {
	
	if (mSampleMap) {
		if (mSampleMap->removeSelectedItems(mGroupIndex)) {
			mHitItem = nullptr;
			needsDisplay();
		}
	}
}



void GrAudioSampleMapView::deselectAllItems() noexcept {
	
	if (mSampleMap) {
		mSampleMap->deselectAllItems();
		needsDisplay();
	}
}



void GrAudioSampleMapView::setSampleMap(GrAudioSampleMap *sampleMap) noexcept {
	
	if (mSampleMap != sampleMap) {

        if (mSampleMap != nullptr) {
            GR_RELEASE(mSampleMap);
        }
	
		if (sampleMap)
			GR_RETAIN(sampleMap);

		mSampleMap = sampleMap;
		needsDisplay();
	}
}



GrAudioSampleSound *GrAudioSampleMapView::getSampleSoundViewPos(i32_t index, GrVec2d &outPos) noexcept {
	/*	TODO:!!!!!
	if (mSampleMap && outPos) {

		GrAudioSampleSound *sampleSound = mSampleMap->getSampleSound(index);
		if (sampleSound) {
			GrVec2d samplePos;
			sampleSound->getPos(&samplePos);
			posToView(&samplePos, outPos);
			return sampleSound;
		}
	}
	*/
	return nullptr;
}



void GrAudioSampleMapView::updateMoveItemsDeltaRange() noexcept {
	
	// Find min and max
	
	i32_t minX = 127, maxX = 0;
	i32_t minY = 127, maxY = 0;
	for (i32_t i = 0; i < mSampleMap->getItemCount(); i++) {
		GrAudioSampleItem *item = mSampleMap->getItem(i);
		if (item) {
			if (item->isSelected()) {
				if (item->mLoPitch < minX)
					minX = item->mLoPitch;
				if (item->mHiPitch > maxX)
					maxX = item->mHiPitch;
				if (item->mLoVelocity < minY)
					minY = item->mLoVelocity;
				if (item->mHiVelocity > maxY)
					maxY = item->mHiVelocity;
			}
		}
	}
	
	mMinPitchDelta = -minX;
	mMaxPitchDelta = 127 - maxX;
	mMinVelocityDelta = -minY;
	mMaxVelocityDelta = 127 - maxY;
}



/*
 *	Context menu
 *
 ********************************************************************************/



GrMenu *GrAudioSampleMapView::_buildContextMenu() noexcept {
	
	GrMenu *menu = new GrMenu();
	menu->setAction(_menuAction, this);
	
	GrMenu *subMenu = menu->addSubMenu("Group");
	subMenu->setAction(_menuAction, this);

	subMenu->addItem("1", MENU_ITEM_GROUP_1);
	subMenu->addItem("2", MENU_ITEM_GROUP_2);
	subMenu->addItem("3", MENU_ITEM_GROUP_3);
	subMenu->addItem("4", MENU_ITEM_GROUP_4);
	subMenu->addItem("5", MENU_ITEM_GROUP_5);
	subMenu->addItem("6", MENU_ITEM_GROUP_6);
	subMenu->addItem("7", MENU_ITEM_GROUP_7);
	subMenu->addItem("8", MENU_ITEM_GROUP_8);

	subMenu = menu->addSubMenu("Edit mode");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("Map", MENU_ITEM_MODE_MAP);
	subMenu->addItem("Loop", MENU_ITEM_MODE_LOOP);
	subMenu->addItem("Reverse", MENU_ITEM_MODE_REVERSE);
	subMenu->addItem("Position", MENU_ITEM_MODE_POSITION);

	menu->addSeparator();

	menu->addItem("Add sample", MENU_ITEM_ADD_SAMPLE);
	menu->addItem("Delete", MENU_ITEM_DELETE_SAMPLE);

	return menu;
}



void GrAudioSampleMapView::_menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
	if (!infoPtr)
		return;
	
	GrAudioSampleMapView *view = (GrAudioSampleMapView *)infoPtr;
	GrAudioSampleMap *sampleMap = view->getSampleMap();
	
	bool needsDisplayFlag = false;
	
	

	switch (tag) {
		case MENU_ITEM_GROUP_1:
		case MENU_ITEM_GROUP_2:
		case MENU_ITEM_GROUP_3:
		case MENU_ITEM_GROUP_4:
		case MENU_ITEM_GROUP_5:
		case MENU_ITEM_GROUP_6:
		case MENU_ITEM_GROUP_7:
		case MENU_ITEM_GROUP_8:
			view->setGroup(tag - MENU_ITEM_GROUP_1);
			break;

		case MENU_ITEM_ADD_SAMPLE:
			if (sampleMap) {
				i32_t pitch = view->getMouseDownPitch();
				i32_t velocity = view->getMouseDownVelocity();
				if (pitch >= 0 && pitch < 128)
					sampleMap->addItem(view->getGroupIndex(), pitch, velocity);
			}
			break;

		case MENU_ITEM_DELETE_SAMPLE:
			view->deleteSelected();
			break;
	}
	

	if (needsDisplayFlag) {
		view->needsDisplay();
	}
}


