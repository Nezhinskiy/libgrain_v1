//
//  GrPartialsView.h
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrPartialsView_h__
#define __GrPartialsView_h__

#include "GrComponent.h"
#include "GrPartials.h"



class GrPartialsView : public GrComponent {

public:
	enum {
		DRAG_NOTHING = 0,
		DRAG_PARTIAL_VALUE,
		DRAG_PARTIAL_VALUE_PRECISE,
		DRAG_PARTIAL_PEN,
		DRAG_SCROLL_VIEW
	};

	
protected:
	i16_t mDisplayMode;
	i32_t mResolution;			// Number of partials
	
	i16_t mDragMode;

	GrRGB mPartialColor;
	GrRGB mPartialHighligthedColor;
	GrRGB mPartialPhaseColor;
	GrRGB mPartialPhaseHighlightedColor;

	i32_t mPartialOffset;			// Index of first visible partial
	r32_t mPartialWidth;			// Width of each partial
	r32_t mPartialSpacing;			// Space between partials
	
	bool mHighlightOctaves;

	i32_t mZoomFactor;
	i32_t mZoomReference;
	i32_t mZoomMax;

	
	GrPartials *mPartials;
	
	i32_t mActivePartialIndex;		// Index of active partial or -1
	i32_t mRememberedValue;
	r32_t mPrevChangedPartialIndex;	// Used for interpolation in pen mode

	
public:
	GrPartialsView(GrComponent *parent, const GrRectd &rect);
	~GrPartialsView();
	
	virtual const char *className() const noexcept override { return "GrPartialsView"; }
	
	
	void setPartials(GrPartials *partials);
	bool hasPartials() { return mPartials != nullptr; }

	bool hasPartial(i32_t index);

	void setPartialOffset(i32_t offset);
	i32_t getPartialOffset();
	i32_t getPartialCountInView();

	i32_t getPartialIndexAtPos(GrVec2d pos);
	r32_t getPartialAmplitudeAtPos(GrVec2d pos);
	r32_t getPartialPhaseAtPos(GrVec2d pos);
	r32_t getPartialX(i32_t index);
	
	r32_t getPartialValue(i32_t index);
	
	r32_t getYScale();
	
	
	void zoomIn();
	void zoomOut();
	void _updatePartialDimensions();
	void _updateActivePartialIndex();
	
	void drawAmplitudes();
	void drawPhases();
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;

	virtual void handleMouseEntered(const GrEvent &event) noexcept override;
	virtual void handleMouseExited(const GrEvent &event) noexcept override;
	virtual void handleMouseMoved(const GrEvent &event) noexcept override;
	
	virtual void handleKeyDown(const GrEvent &event) noexcept override;
};



#endif
