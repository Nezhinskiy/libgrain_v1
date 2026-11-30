//
//  GrBezierValueCurveView.h
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//

#ifndef __GrBezierValueCurveView_h__
#define __GrBezierValueCurveView_h__

#include "GrViewport.h"
#include "GrMenu.h"
#include "GrBezier.h"



class GrBezierValueCurveView : public GrViewport {

public:
	enum class DragMode : i16_t {
		Nothing = 0,
		ZoomView,
		Point,
		Select
	};


protected:
	bool mShowKeyboard = false;
	

public:
	GrBezierValueCurveView(const GrRectd &rect, i32_t tag = 0);
	~GrBezierValueCurveView();

	virtual const char *className() const noexcept override { return "GrBezierValueCurveView"; }		
	
	
	static GrBezierValueCurveView *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	
	void setShowKeyboard(bool flag) noexcept { mShowKeyboard = flag; needsDisplay(); }

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;
    
    virtual void geometryChanged() noexcept override;


	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrBezierValueCurveView_h__ */
