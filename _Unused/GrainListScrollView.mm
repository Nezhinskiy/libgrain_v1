//
//  GrainScrollContentController.mm
//  
//
//  Created by Roald Christesen on 10.04.16.
//
//

#include "GrainListScrollView.h"
#include "GrainGraphicContext.h"
#include "GrainList.h"
#include "GrainScrollView.h"
#include "GrainLog.h"



GrainListScrollViewItem::GrainListScrollViewItem() {

	ivRect.zero();
	ivPtr = nullptr;
}



GrainListScrollViewItem::~GrainListScrollViewItem() {
	
}



GrainListScrollView::GrainListScrollView() : GrainView(GrainRect(0, 0, 100, 100)) {
	
	ivList = nullptr;
	ivListItems = new GrainArray((int32_t)sizeof(GrainListScrollViewItem), 32);
	ivPtrList = new GrainPtrList(32);
	ivListVersion = 0;
	ivBorder.set(4, 4, 4, 4);
	ivItemHeight = 20;
	ivItemSpacing = 0;
}



GrainListScrollView::~GrainListScrollView() {
	
	delete ivListItems;
	delete ivPtrList;
}



void GrainListScrollView::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainView::writeLog(name ? name : getClassName(), indent, stream);
	
	GrainLog log(stream, indent);

	log.booleanYesNo("has ivList", ivList);
	log.booleanYesNo("has ivListItems", ivListItems);

	log.uint64("ivListVersion", ivListVersion);

	ivBorder.writeLog("ivBorder", indent + 1, stream);

	log.real32("ivItemHeight", ivItemHeight);
	log.real32("ivItemSpacing", ivItemSpacing);
}



void GrainListScrollView::draw(GrainRect dirtyRect) noexcept {

	GrainGraphicContext context(this);
	
	context.save();

	if (ivList) {

		updateViewItems();

		int32_t n = ivList->getItemCount();
		for (int32_t i = 0; i < n; i++) {
			drawItem(&context, i, dirtyRect);
		}
	}
	else {
		drawCenteredMessage(&context, "Empty");
	}
	
	context.restore();
}



void GrainListScrollView::handleMouseDown(const GrainEvent *event) noexcept {

	int32_t itemIndex = getItemIndexAtPos(event->getMouseDownPos());
	if (itemIndex >= 0) {

		GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->getElementPtr(itemIndex);
		if (item) {
			if (item->isSelected()) {
				if (event->isShiftPressedOnly())
					item->deselect();
			}
			else {
				if (!event->isShiftPressedOnly())
					deselectAll();
				item->select();
			}
			needsDisplay();
		}
	}
	else
		deselectAll();
}



void GrainListScrollView::handleMouseDrag(const GrainEvent *event) noexcept {
}



void GrainListScrollView::handleMouseUp(const GrainEvent *event) noexcept {
}



int32_t GrainListScrollView::getItemCount() {
	
	return ivList ? ivList->getItemCount() : 0;
}



GrainRect GrainListScrollView::getItemRect(int32_t index) {

	if (ivListItems) {

		GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->getElementPtr(index);
		if (item) {
			return item->getRect();
		}

	}

	return GrainRect();
}




int32_t GrainListScrollView::getItemIndexAtPos(GrainVec2 pos) {
	
	if (ivList) {

		GrainScrollView *scrollView = (GrainScrollView *)getParent();
		
		pos.add(scrollView->getContentXOffset(), scrollView->getContentYOffset());

		int32_t n = ivListItems->getLength();
		for (int32_t i = 0; i < n; i++) {
			GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->getElementPtr(i);
			if (item) {
				GrainRect rect = item->getRect();
				if (rect.hit(&pos))
					return i;
			}
		}
	}
	
	return -1;
}



void GrainListScrollView::drawItem(GrainGraphicContext *context, int32_t index, GrainRect dirtyRect) noexcept {
	
	if (ivListItems) {
		GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->getElementPtr(index);
		drawItem(context, item, dirtyRect);
	}
}



void GrainListScrollView::setList(GrainList *list) {

	if (list != ivList) {
	
		if (ivList)
			GRAIN_RELEASE(ivList);

		if (list)
			GRAIN_RETAIN(list);

		ivList = list;
		ivListVersion = 0;

		needsDisplay();
	}
}



void GrainListScrollView::deselectAll() {
	
	if (ivList) {

		bool changed = false;

		int32_t n = ivList->getItemCount();
		for (int32_t i = 0; i < n; i++) {

			GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->getElementPtr(i);
			if (item) {
				if (item->isSelected()) {
					item->deselect();
					changed = true;
				}
			}
		}
		
		if (changed)
			needsDisplay();
	}
}



void GrainListScrollView::updateViewItems() {
	
	if (ivList && ivListItems && ivPtrList) {

		if (ivListVersion != ivList->getVersion()) {
		
			int32_t n = ivList->getItemCount();

			ivListItems->clear();
			ivPtrList->clear();

			
			// Sort
			
			for (int32_t i = 0; i < n; i++) {
				ivPtrList->addPtr(ivList->getItem(i));
			}
			
			ivPtrList->sort();
			
			//

			GrainRect rect(ivBorder.ivLeft, ivBorder.ivTop, 10000, ivItemHeight);
			real32_t height = 0;
			real32_t width = 0;

			for (int32_t i = 0; i < n; i++) {
			
				GrainListScrollViewItem *item = (GrainListScrollViewItem *)ivListItems->addElement();

				item->setPtr(ivPtrList->getPtr(i));
				item->setRect(rect);
				item->deselect();

				rect.ivY += ivItemHeight + ivItemSpacing;
				height += ivItemHeight + ivItemSpacing;
				width = MAX(width, rect.ivWidth);
			}

			//

			GrainScrollView *scrollView = (GrainScrollView *)getParent();
			scrollView->setContentDimension(width + ivBorder.getWidth(), height + ivBorder.getHeight());
			scrollView->needsDisplay();

			ivListVersion = ivList->getVersion();
		}
	}
}



void GrainListScrollView::setSortCompareFunction(GrainSortCompareFunction func) {

	if (ivPtrList) {
		ivPtrList->setSortCompareFunction(func);
	}
}


