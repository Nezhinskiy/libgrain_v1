//
//  GrTableView.h
//  GrLib
//
//  Created by Roald Christesen on 30.05.17.
//

#ifndef __GrTableView_h__
#define __GrTableView_h__

#include "GrScrollView.h"
#include "GrFlags.h"


class GrTableView;


class GrTableViewItem {
	
	friend class GrTableView;
	friend class GrTableScrollAreaView;
	
public:
	enum {
		FLAG_SELECTED = 0x1 << 0,
		FLAG_ALLOWS_MULTIPLE_SELECTION = 0x1 << 1,
		FLAG_IS_ACTION_BUTTON = 0x1 << 2
	};

	
protected:
	GrFlags mFlags = 0x0;
	i32_t mTag = 0;
	GrRectd mFrameRect;
	GrRectd mDrawingRect;
	GrTableView *mTableView = nullptr;

public:
	r32_t getFrameWidth() const noexcept { return mFrameRect.mWidth; }
	r32_t getFrameHeight() const noexcept { return mFrameRect.mHeight; }
	
	virtual void updateFrame(const GrVec2d &pos, r32_t maxWidth) noexcept {}
	virtual void draw(GrView *view, GrGraphicContext &gc) noexcept {}
	virtual int sortCompare(GrTableViewItem *a, GrTableViewItem *b) noexcept { return 0; }
	
	virtual bool hit(const GrVec2d &pos) const noexcept;
	virtual bool handleMouseDown(const GrEvent &event) noexcept { return true; }

	void tableNeedsDisplay() const noexcept;

	void setActionButton(bool value) noexcept { mFlags.changeFlags(FLAG_IS_ACTION_BUTTON, value); }
	bool isActionButton() const noexcept { return mFlags.hasFlag(FLAG_IS_ACTION_BUTTON); }

	bool isSelected() const noexcept { return mFlags.hasFlag(FLAG_SELECTED); }
	void select() noexcept { mFlags.setFlags(FLAG_SELECTED); tableNeedsDisplay(); }
	void deselect() noexcept { mFlags.removeFlags(FLAG_SELECTED); tableNeedsDisplay(); }
	void toggleSelect() noexcept { mFlags.toggleFlags(FLAG_SELECTED); tableNeedsDisplay(); }
	
	void setTag(i32_t tag) noexcept { mTag = tag; }
	i32_t getTag() const noexcept { return mTag; }

	bool prepareDraw(GrView *view, GrGraphicContext &gc) noexcept;
	
	void execAction() noexcept;
};



class GrTableViewElement {

	friend class GrTableView;
	friend class GrTableScrollAreaView;
	

protected:
	GrTableViewItem *mItem = nullptr;
	

public:

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrTableViewElement();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    bool isSelected() const noexcept { return mItem->isSelected(); }
	void select() noexcept { mItem->select(); }
	void deselect() noexcept { mItem->deselect(); }
	void toggleSelect() noexcept { mItem->toggleSelect(); }

	GrTableViewItem *getItem() noexcept { return mItem; }
};



class GrTableScrollAreaView : public GrScrollAreaView {

protected:
	GrTableView *mTableView = nullptr;
	
public:
	GrTableScrollAreaView(GrTableView *tableView) noexcept;
	~GrTableScrollAreaView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrTableScrollAreaView"; }

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;

	virtual void geometryChanged() noexcept override { mustUpdate(); }
	virtual bool update() noexcept override;

	virtual void filesDropped(const GrStringList &pathList) noexcept override;
};

	
	
class GrTableView : public GrScrollView {
	
	friend class GrTableViewItem;

protected:
	GrArray<GrTableViewElement> *mElements = nullptr;
	bool mShowBorder = false;
	bool mAllowsMultipleSelection = false;
	GrTableViewItem *mHitItem = nullptr;
	GrTableScrollAreaView *mTableScrollAreaView = nullptr;

	GrComponentAction mItemAction = nullptr;
	GrComponent *mActionComponent = nullptr;
	void *mActionInfoPtr = nullptr;

public:
	GrTableView(const GrRectd &rect) noexcept;
	~GrTableView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrTableView"; }
	
    
    static GrTableView *add(GrView *view, const GrRectd &rect);
	
	void showBorder() noexcept { mShowBorder = true; }
	void hideBorder() noexcept { mShowBorder = false; }
	
	void setAllowsMultipleSelection(bool value) noexcept { mAllowsMultipleSelection = value; }
	bool allowsMultipleSelection() const noexcept { return mAllowsMultipleSelection; }
	

	GrArray<GrTableViewElement> *getElements() const noexcept { return mElements; }

	GrTableViewElement *getElement(i32_t index) const noexcept {
		return mElements ? mElements->elementPtrAtIndex(index) : nullptr;
	}

	void clearItems() noexcept;
	void addItem(GrTableViewItem *item) noexcept;
	i32_t getItemCount() const noexcept { return mElements ? mElements->length() : 0; }
		
	GrTableViewItem *getItem(i32_t index) const noexcept {
		GrTableViewElement *element = getElement(index);
		return element ? element->mItem : nullptr;
	}

	GrTableViewItem *getSelectedItem() const noexcept;
		
		
	GrTableViewItem *getHitItem() const noexcept { return mHitItem; }
	void setHitItem(GrTableViewItem *item) noexcept { mHitItem = item; }
		
		
	bool shouldShowBorder() const noexcept { return mShowBorder; }

		
	void setSortCompareFunction(GrSortCompareFunction function) noexcept {
		if (mElements) {
			mElements->setSortCompareFunction(function);
		}
	}
		
	void sort() noexcept {
		if (mElements) {
			mElements->sort();
			mustUpdate();
		}

	}
		
	void deselectAll() noexcept;
	
	void mustUpdate() noexcept {
		if (mScrollAreaView)
			mScrollAreaView->mustUpdate();
	}
		
	static int _sortCompareFunction(const void *a, const void *b);
		
	GrComponentAction getItemAction() const noexcept { return mItemAction; }
		
	void setItemAction(GrComponentAction action, GrComponent *component, void *infoPtr) noexcept {
		mItemAction = action;
		mActionComponent = component;
		mActionInfoPtr = infoPtr;
	}
		
	void _execItemAction(GrTableViewItem *item) noexcept;
};

	

#endif  /* __GrTableView_h__ */
