//
//  GrTableView.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.05.17.
//

#include "GrTableView.h"
#include "GrView.h"
#include "GrNSView.h"
#include "GrArray.h"
#include "GrScrollBar.h"



/*
 *	GrTableViewItem
 *
 ********************************************************************************/


bool GrTableViewItem::hit(const GrVec2d &pos) const noexcept {

	return mDrawingRect.hit(pos);
}



void GrTableViewItem::tableNeedsDisplay() const noexcept {
	
	if (mTableView)
		mTableView->needsDisplay();
}



bool GrTableViewItem::prepareDraw(GrView *view, GrGraphicContext &gc) noexcept {

	bool result = false;
	mDrawingRect = mFrameRect;

	if (view) {
		
		GrScrollView *scrollView = (GrScrollView *)view->parent();
		if (scrollView) {
			
			if (scrollView->componentType() == GrComponentType::TableView) {
			
				GrVec2d offset = scrollView->getContentOffset();
				mDrawingRect.translate(-offset.mX, -offset.mY);

				result = true;
			}
		}
	}
	
	return result;
}



void GrTableViewItem::execAction() noexcept {

	if (mTableView) {
		mTableView->_execItemAction(this);
	}
}



/*
 *	GrTableScrollAreaView
 *
 ********************************************************************************/


GrTableScrollAreaView::GrTableScrollAreaView(GrTableView *tableView) noexcept : GrScrollAreaView() {

	mComponentType = GrComponentType::TableScrollAreaView;
	mDelayed = true;
	
	mTableView = tableView;

	mPadding.set(3.0f);
	
	setEdgeAligned();
/*
	// TODO:!!!! Raus! This is a test.
	GrComponent::DraggedType dragTypes[] = { GrComponent::DraggedType::Filenames, GrComponent::DraggedType::Undefined };
	registerDraggedTypes(dragTypes);
*/
}



GrTableScrollAreaView::~GrTableScrollAreaView() noexcept {
}



bool GrTableScrollAreaView::update() noexcept {

	if (isUpdateNeeded()) {
/* Todo:!
		r32_t width = this->width();
		GrVec2d pos(0.0f, 0.0f);

		GrArrayIterator iterator(mTableView->getElements());
		while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
			if (GrTableViewItem *item = element->mItem) {
				item->updateFrame(pos, width);
				pos.mY += item->getFrameHeight();
			}
		}

		GrScrollView *scrollView = (GrScrollView *)parent();
		if (scrollView) {
			scrollView->setContentDimension(width, pos.mY);
		}

		updateDone();
*/	}

	return true;
}



void GrTableScrollAreaView::draw(const GrRectd &dirtyRect) noexcept {

	update();

	GrGraphicContext gc(this);
    gc.save();
	
	GrRectd boundsRect = this->boundsRect();
	GrRGB bgColor = uiViewColor();
	
    gc.setFillColor(bgColor);
    gc.fillRect(boundsRect);
/* Todo:!
	GrArrayIterator iterator(mTableView->getElements());
	while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
		if (GrTableViewItem *item = element->mItem) {
			item->draw(this, gc);
		}
	}
*/
	if (mTableView->shouldShowBorder()) {
		GrRGB lineColor = uiLineColor();
        gc.setFillColor(lineColor);
        gc.fillFrame(boundsRect, 1);
	}
	
	
    gc.restore();
}



void GrTableScrollAreaView::handleMouseDown(const GrEvent &event) noexcept {
	
	GrVec2d mousePos = event.getMousePos();

	mTableView->setHitItem(nullptr);

	forcedUpdate();
	update();

	/*Todo:!
	GrArrayIterator iterator(mTableView->getElements());
	while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
		if (GrTableViewItem *item = element->mItem) {

			if (item->hit(mousePos)) {
				
				mTableView->setHitItem(item);
				
				if (item->isActionButton()) {
					element->select();
					needsDisplay();
				}
				else {
					if (mTableView->allowsMultipleSelection() && event.isCommandPressedOnly()) {
						if (event.isCommandPressedOnly()) {
							element->toggleSelect();
						}
					}
					else {
						mTableView->deselectAll();
						element->select();
					}
					needsDisplay();
				}
				break;
			}
		}
	}
     */
}



void GrTableScrollAreaView::handleMouseUp(const GrEvent &event) noexcept {

	GrTableViewItem *item = mTableView->getHitItem();
	if (item) {
		if (item->isActionButton()) {
			item->execAction();
		}
	}
}



void GrTableScrollAreaView::filesDropped(const GrStringList &pathList) noexcept {

    GrStringListIterator paths(pathList);
    while (auto path = paths.next()) {
        std::cout << path << std::endl; // Todo: Implement!
    }
}



/*
 *	GrTableView
 *
 ********************************************************************************/


GrTableView::GrTableView(const GrRectd &rect) noexcept : GrScrollView(rect) {
	
	mComponentType = GrComponentType::TableView;
	
	mTableScrollAreaView = new GrTableScrollAreaView(this);
	mTableScrollAreaView->setEdgeAligned();
	setScrollAreaView((GrScrollAreaView *)mTableScrollAreaView);
}



GrTableView::~GrTableView() noexcept {
	
	delete mElements;
	delete mTableScrollAreaView;
}



GrTableView *GrTableView::add(GrView *view, const GrRectd &rect) {
    
    return (GrTableView *)GrComponent::addComponentToView((GrComponent *)new GrTableView(rect), view);
}



void GrTableView::clearItems() noexcept {
	
	if (mElements) {
		/*
         Todo:!
		GrArrayIterator iterator(mElements);
		while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
			delete element->mItem;
		}
		
		mElements->clear();
         */
		mustUpdate();
	}
}



void GrTableView::addItem(GrTableViewItem *item) noexcept {

	if (item) {
		item->mTableView = this;
	}	
	
	if (!mElements) {
		mElements = new GrArray<GrTableViewElement>(32, GrTableViewElement::_memFunc);
		if (mElements) {
			mElements->setSortCompareFunction(_sortCompareFunction);
		}
	}
	
	if (mElements) {
		auto element = mElements->addElement();
        if (element) {
            element->mItem = item;
        }
		mustUpdate();
	}
}



GrTableViewItem *GrTableView::getSelectedItem() const noexcept {
/*
Todo:!
    GrArrayIterator iterator(mElements);
	while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
		GrTableViewItem *item = element->getItem();
		if (item->isSelected())
			return item;
	}
	*/
	return nullptr;
}



void GrTableView::deselectAll() noexcept {
	/*
     Todo:!
	GrArrayIterator iterator(mElements);
	while (GrTableViewElement *element = (GrTableViewElement *)iterator.next()) {
		element->deselect();
	}
*/
    needsDisplay();
}



int GrTableView::_sortCompareFunction(const void *a, const void *b) {
	
	if (a && b) {
		GrTableViewElement *elementA = (GrTableViewElement *)a;
		GrTableViewElement *elementB = (GrTableViewElement *)b;
		return elementA->mItem->sortCompare(elementA->mItem, elementB->mItem);
	}
	return 0;
}



void GrTableView::_execItemAction(GrTableViewItem *item) noexcept {

	if (item && mItemAction) {
		mItemAction(mActionComponent, item->getTag(), mActionInfoPtr);
	}
}


