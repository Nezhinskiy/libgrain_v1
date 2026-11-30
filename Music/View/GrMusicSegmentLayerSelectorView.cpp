//
//  GrMusicSegmentLayerSelectorView.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.11.19.
//

#include "GrMusicSegmentLayerSelectorView.h"
#include "GrPosRect.h"
#include "GrCheckBox.h"



GrMusicSegmentLayerSelectorView::GrMusicSegmentLayerSelectorView(GrMusicSegmentView *musicSegmentView) noexcept : GrView(GrRectd()) {
	
	mMusicSegmentView = musicSegmentView;
	
	i32_t width = mLabelWidth + mSwitchSize * GrMusicSegment::LAYER_COUNT + mSpacing * (GrMusicSegment::LAYER_COUNT - 1) + mPadding * 2;
	i32_t height = mSwitchSize * 3 + mSpacing * 2 + mPadding * 2;

	setPosition(8, 8);
	setDimensions(width, height);
}



GrMusicSegmentLayerSelectorView::~GrMusicSegmentLayerSelectorView() noexcept {

}



void GrMusicSegmentLayerSelectorView::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);

	GrRectd boundsRect = this->boundsRect();

	GrRGB viewColor = uiViewColor();
	GrRGB fgColor = uiFGColor();
	GrRGB labelColor = uiColor(Gr::UI_COLOR_LABEL);

	context.setFillColor(viewColor, 0.8f);
	context.fillRect(boundsRect, mRadius);


	GrPosRect posRect(mPadding, mPadding, 100, mSwitchSize);
	posRect.setSpacing(mSpacing);

	GrFont *font = GrApp::smallUiFont();
	context.drawTextInRect("Active", posRect, GrAlignment::Left, font, labelColor);
	posRect.down();
	context.drawTextInRect("Visible", posRect, GrAlignment::Left, font, labelColor);
	posRect.down();
	context.drawTextInRect("Render", posRect, GrAlignment::Left, font, labelColor);


	if (GrMusicSegment *segment = getSegment()) {

		GrRectd rect;
		for (i32_t i = 0; i < GrMusicSegment::LAYER_COUNT; i++) {
			getSwitchRect(i, SwitchType::Select, rect);
			GrRGB bgColor = uiBGColor(segment->isLayerActive(i), false);
			context.setFillColor(bgColor);
			context.fillRect(rect);
			if (segment->getNoteCountOnLayer(i)) {
				if (segment->isLayerActive(i))
					context.setFillColor(fgColor);
				else
					context.setFillColor(uiBGColor(true, false));
				rect.scaleCentered(0.6);
				context.fillCircle(rect);
			}
		}

		for (i32_t i = 0; i < GrMusicSegment::LAYER_COUNT; i++) {
			getSwitchRect(i, SwitchType::Visible, rect);
			GrRGB bgColor = uiBGColor(segment->isLayerVisible(i), false);
			context.setFillColor(bgColor);
			context.fillRect(rect);
		}

		for (i32_t i = 0; i < GrMusicSegment::LAYER_COUNT; i++) {
			getSwitchRect(i, SwitchType::Render, rect);
			GrRGB bgColor = uiBGColor(segment->isLayerRender(i), false);
			context.setFillColor(bgColor);
			context.fillRect(rect);
		}
	}
}



void GrMusicSegmentLayerSelectorView::handleMouseDown(const GrEvent &event) noexcept {
	
	GrVec2d mouseDownPos = event.getMouseDownPos();
	
	if (GrMusicSegment *segment = getSegment()) {

		SwitchType switchType;
		i32_t layer;
		if (getSwitchAtPos(mouseDownPos, switchType, layer)) {
			switch (switchType) {
				case SwitchType::Select:
					segment->setActiveLayer(layer);
					displayNewState();
					mSwitchType = SwitchType::Select;
					break;
					
				case SwitchType::Visible:
					mMouseMode = segment->isLayerVisible(layer) ? MouseMode::Deselect : MouseMode::Select;
					if (segment->setLayerVisible(layer, mMouseMode == MouseMode::Select))
						displayNewState();
					mSwitchType = SwitchType::Visible;
					break;

				case SwitchType::Render:
					mMouseMode = segment->isLayerRender(layer) ? MouseMode::Deselect : MouseMode::Select;
					if (segment->setLayerRender(layer, mMouseMode == MouseMode::Select))
						displayNewState();
					mSwitchType = SwitchType::Render;
					break;
			}
		}
	}
}



void GrMusicSegmentLayerSelectorView::handleMouseDrag(const GrEvent &event) noexcept {
	
	GrVec2d mousePos = event.getMousePos();

	if (GrMusicSegment *segment = getSegment()) {
		
		SwitchType switchType;
		i32_t layer;
		if (getSwitchAtPos(mousePos, switchType, layer)) {
			if (switchType == mSwitchType) {
				if (mSwitchType == SwitchType::Visible) {
					if (segment->setLayerVisible(layer, mMouseMode == MouseMode::Select))
						displayNewState();
				}
				else if (mSwitchType == SwitchType::Render) {
					if (segment->setLayerRender(layer, mMouseMode == MouseMode::Select))
						displayNewState();
				}
			}
		}
	}
}



void GrMusicSegmentLayerSelectorView::getSwitchRect(i32_t layer, SwitchType switchType, GrRectd &outRect) noexcept {

	outRect.set(mPadding + mLabelWidth + layer * (mSwitchSize + mSpacing),
				mPadding + (i32_t)switchType * (mSwitchSize + mSpacing),
				mSwitchSize, mSwitchSize);
}
				
				
				
bool GrMusicSegmentLayerSelectorView::getSwitchAtPos(const GrVec2d &pos, SwitchType &switchType, i32_t &layer) noexcept {
				
	for (i32_t si = (i32_t)SwitchType::Select; si <= (i32_t)SwitchType::Render; si++) {
		for (i32_t li = 0; li < GrMusicSegment::LAYER_COUNT; li++) {
			GrRectd rect;
			getSwitchRect(li, (SwitchType)si, rect);
			if (rect.hit(pos)) {
				switchType = (SwitchType)si;
				layer = li;
				return true;
			}
		}
	}
				
	return false;
}

