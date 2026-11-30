//
//  GrMetalView.h
//  GrLib
//
//  Created by Roald Christesen on 16.06.21.
//

#ifndef __GrMetalView_h__
#define __GrMetalView_h__

#include "Gr.h"
#include "GrView.h"
#include "GrNSMetalView.h"


#import <MetalKit/MetalKit.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#import <GLKit/GLKMath.h>



class GrMetalView : public GrView {

protected:
    GrNSMetalView *mMetalView = nil;
    MTLRenderPassDescriptor *_mRenderPassDescriptor = nullptr;
    i64_t _mDrawCounter = 0;
    
    id<MTLDevice> _mMetalDevice;
    id<MTLCommandQueue> _mMetalCommandQueue;
    MTLPixelFormat _mDepthAttachmentPixelFormat;
    

public:
    GrMetalView(const GrRectd &rect, i32_t tag = 0) noexcept;
    ~GrMetalView() noexcept;

    virtual const char *className() const noexcept override { return "GrMetalView"; }
    
    static GrMetalView *add(GrView *view) { return add(view, GrRectd()); }
    static GrMetalView *add(GrView *view, const GrRectd &rect);


    void setPaused(bool paused) noexcept;
    void setNeedsDisplay(bool needsDisplay) noexcept;

    void _setMetalDevice(id<MTLDevice> device) { _mMetalDevice = device; }
    id<MTLDevice> _getMetalDevice() { return _mMetalDevice; }

    void _setMetalCommandQueue(id<MTLCommandQueue> queue) { _mMetalCommandQueue = queue; }
    id<MTLCommandQueue> _getMetalCommandQueue() { return _mMetalCommandQueue; }

    void _setDepthAttachmentPixelFormat(MTLPixelFormat pixelFormat) { _mDepthAttachmentPixelFormat = pixelFormat; }
    MTLPixelFormat _getDepthAttachmentPixelFormat() { return _mDepthAttachmentPixelFormat; }
    
//    virtual void makeBuffers() noexcept {}    TODO!!!!
//    virtual void makePipeline() noexcept {}   TODO!!!!
    virtual void metalDraw(const GrRectd &dirtyRect) noexcept {}
};



#endif  /* __GrMetalView_h__ */
