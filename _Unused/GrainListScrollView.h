//
//  GrainScrollContentController.h
//  
//
//  Created by Roald Christesen on 10.04.16.
//
//

#ifndef __GrainScrollContentController_h__
#define __GrainScrollContentController_h__



#include "GrainView.h"
#include "GrainRect.h"
#include "GrainRefArray.h"
#include "GrainArray.h"
#include "GrainPtrList.h"
#include "GrainScrollView.h"



class GrainList;



class GrainListScrollViewItem {

private:
	void *ivPtr;
	GrainRect ivRect;
	bool ivSelected;
	
public:
	GrainListScrollViewItem();
	~GrainListScrollViewItem();
	

	void *getPtr() { return ivPtr; }
	void setPtr(void *ptr) { ivPtr = ptr; }
	
	GrainRect getRect() { return ivRect; }
	void setRect(GrainRect rect) { ivRect = rect; }

	bool isSelected() { return ivSelected; }
	void select() { ivSelected = true; }
	void deselect() { ivSelected = false; }
};



class GrainListScrollView : public GrainView {
	
private:
	GrainList *ivList;
	GrainArray *ivListItems;
	GrainPtrList *ivPtrList;
	uint64_t ivListVersion;
	
	GrainBorder ivBorder;
	real32_t ivItemHeight;
	real32_t ivItemSpacing;

public:
	GrainListScrollView();
	~GrainListScrollView();

	virtual const char *getClassName() const noexcept { return "GrainListScrollView"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainListScrollView; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	virtual void draw(GrainRect dirtyRect) noexcept;
	virtual void handleMouseDown(const GrainEvent *event) noexcept;
	virtual void handleMouseDrag(const GrainEvent *event) noexcept;
	virtual void handleMouseUp(const GrainEvent *event) noexcept;

	int32_t getItemCount();
	GrainRect getItemRect(int32_t index);
	int32_t getItemIndexAtPos(GrainVec2 pos);
	void drawItem(GrainGraphicContext *context, int32_t index, GrainRect dirtyRect) noexcept;
	virtual void drawItem(GrainGraphicContext *context, GrainListScrollViewItem *item, GrainRect dirtyRect) noexcept {}

	void setList(GrainList *list);
	GrainList *getList() { return ivList; }
	
	void deselectAll();
	virtual void updateViewItems();

	GrainScrollView *getScrollView() { return (GrainScrollView *)getParent(); }

	void scrollViewNeedsDisplay() {
		GrainScrollView *scrollView = getScrollView();
		if (scrollView) {
			geometryChanged();
			scrollView->needsDisplay();
		}
	}
	
	void setBorder(GrainBorder border) { ivBorder = border; scrollViewNeedsDisplay(); }
	void setItemHeight(real32_t height) { ivItemHeight = height; scrollViewNeedsDisplay(); }
	void setItemSpacing(real32_t spacing) { ivItemSpacing = spacing; scrollViewNeedsDisplay(); }
	
	void setSortCompareFunction(GrainSortCompareFunction func);
};



#endif
