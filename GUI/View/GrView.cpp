//
//  GrView.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrView.h"



GrView::GrView(i32_t tag) noexcept : GrComponent(tag) {
	
	_init(GrRectd(0, 0, 100, 100));
}



GrView::GrView(const GrRectd &rect, i32_t tag) noexcept : GrComponent(rect, tag) {

	_init(rect);
}



GrView::~GrView() noexcept {

	// Release all objects
	
    GrRefListIterator iter(mComponents);
	while (auto component = (GrComponent *)iter.next()) {
		delete component;
	}

	
	if (mNSView != nil) {
		[mNSView removeFromSuperviewWithoutNeedingDisplay];
		[mNSView release];
	}
}



GrView *GrView::add(GrView *view, const GrRectd &rect) {
    
    return (GrView *)GrComponent::addComponentToView((GrComponent *)new GrView(rect), view);
}



void GrView::_init(const GrRectd &rect) noexcept {
	
	mComponentType = GrComponentType::View;
	mNSView = [[GrNSView alloc] initForUI:(GrComponent *)this rect:rect];
}



void GrView::deselectRadioGroup(i32_t radioGroup) noexcept {

	if (radioGroup > 0) {
        GrRefListIterator iter(mComponents);
		while (auto component = (GrComponent *)iter.next()) {
            if (component->radioGroup() == radioGroup) {
                component->deselectWithoutChecking();
            }
		}
	}
}



i32_t GrView::getRadioValue(i32_t radioGroup) const noexcept {
	
	if (radioGroup > 0) {
        GrRefListIterator iter(mComponents);
		while (auto component = (GrComponent *)iter.next()) {
            if (component->radioGroup() == radioGroup && component->isSelected()) {
                return component->radioValue();
            }
		}
	}
	
	return -1;
}



void GrView::addView(GrView *view) noexcept {
	
	if (view) {
        if (hasSplitViewFlag()) {
            view->setEdgeAligned();
        }
        
        addComponent(view);
		view->_setParent(this);
	}
}



void GrView::removeView(GrView *view) noexcept {
	
	if (view)
		removeComponent(view);
}



GrView *GrView::addView(const GrRectd &rect) noexcept {

	GrView *view = new GrView(rect);
	addComponent(view);
	return view;
}



/*
 *	Components
 *
 ********************************************************************************/


GrComponent *GrView::addComponent(GrComponent *component) noexcept {
	
	if (component != nullptr) {
        component->_setParent(this);
		mComponents.addRef(component);

		if (component->canGetFocus()) {

			if (!mFirstKeyComponent) {
				mFirstKeyComponent = component;
			}
			
			if (mCurrKeyComponent) {
				mCurrKeyComponent->setNextKeyComponent(component);
				component->setNextKeyComponent(mFirstKeyComponent);
			}
			
			mCurrKeyComponent = component;
            
            if (mSplitViewFlag)
                component->setEdgeAligned();
		}
	
		[mNSView addSubview:component->nsView()];
	}

	return component;
}



void GrView::removeComponent(GrComponent *component) noexcept {

	if (component) {
	
		i32_t index = 0;

        GrRefListIterator iter(mComponents);
		while (auto c = (GrComponent *)iter.next()) {
			if (c == component) {

                // Todo:!!!!! Check mFirstKeyComponent and mCurrKeyComponent ...
                // if (c == mFirstKeyComponent)
                // if (c == mCurrKeyComponent)
			
				mComponents.removeRefAtIndex(index);
				break;
			}
			index++;
		}

		[component->nsView() removeFromSuperview];
	}
}



void GrView::geometryChanged() noexcept {

    GrRefListIterator iter(mComponents);
	while (auto component = (GrComponent *)iter.next()) {
		component->parentGeometryChanged();
	}
}



void GrView::autoSizeByComponents(r32_t rightSpacing, r32_t bottomSpacing) noexcept {
	
	r32_t width = 0.0f;
	r32_t height = 0.0f;

    GrRefListIterator iter(mComponents);
	while (auto component = (GrComponent *)iter.next()) {
		if (component->isVisible()) {
			GrRectd rect = component->rect();
            if (rect.x2() > width) {
                width = rect.x2();
            }
            if (rect.y2() > height) {
                height = rect.y2();
            }
		}
	}
	
	setDimensions(width + rightSpacing, height + bottomSpacing);
}



void GrView::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);

	GrRectd boundsRect = this->boundsRect();

	if (mFillBGFlag) {
		GrRGB bgColor = uiViewColor();
		context.setFillColor(bgColor);
		context.fillRect(boundsRect, mRadius);
	}
	else {
		context.setFillClearColor();
		context.fillRect(boundsRect);
	}

	callDrawFunction();
}



void GrView::startDragRect(const GrEvent &event) noexcept {

	mDragRect.setSize(0);
	mDragRect.setPos(event.getMouseDownPos());
	needsDisplay();
}



i32_t GrView::printChildComponents(i32_t counter) noexcept {
    
    GrRefListIterator iter(mComponents);
    while (auto component = (GrComponent *)iter.next()) {
        printf("Component %d: Class = %s, %f, %f - %f x %f\n", counter++, component->className(), component->x(), component->y(), component->width(), component->height());
        counter = component->printChildComponents(counter);
    }
    
    return counter;
}



bool GrView::hasDescendant(const GrComponent *component) const noexcept {
    
    GrRefListIterator iter(mComponents);
    while (auto c = (GrComponent *)iter.next()) {
        if (c == component) {
            return true;
        }
        if (c->hasDescendant(component)) {
            return true;
        }
    }

    return false;
}
