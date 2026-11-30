//
//  GrMetalView.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.06.21.
//

#include "GrMetalView.h"
#include "GrNSMetalView.h"
#include "GrMat4.h"



GrMetalView::GrMetalView(const GrRectd &rect, i32_t tag) noexcept {
    
    mComponentType = GrComponentType::MetalView;
    mNSView = mMetalView = [[GrNSMetalView alloc] initForUI:this rect:rect.cgRect()];

    setPaused(false);
    setNeedsDisplay(false);
}



GrMetalView::~GrMetalView() noexcept {
}



GrMetalView *GrMetalView::add(GrView *view, const GrRectd &rect) {
    
    GrMetalView *metalView = nullptr;
    if (view) {
        metalView = new GrMetalView(rect);
        if (metalView) {
            view->addComponent(metalView);
            if (view->hasSplitViewFlag())
                metalView->setEdgeAligned();
        }
    }

    return metalView;
}



void GrMetalView::setPaused(bool paused) noexcept {
    
    mMetalView.paused = paused;
}



void GrMetalView::setNeedsDisplay(bool needsDisplay) noexcept {
    
//    mMetalView.enableSetNeedsDisplay = true;
    [mMetalView setNeedsDisplay:needsDisplay];
}
