//
//  GrGraphicCompoundPath.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrGraphicCompoundPath.h"
#include "GrGraphicPath.h"
#include "GrGraphicPathPoint.h"
#include "GrGraphicContext.h"
#include "GrStrokeStyle.h"
#include "GrFont.h"
#include "GrString.h"
#include "GrArray.h"



GrGraphicCompoundPath::GrGraphicCompoundPath() noexcept {
	
	mPaths.reserve(16);
    mOffset.zero();
}



GrGraphicCompoundPath::~GrGraphicCompoundPath() noexcept {

	clear();
}



GrGraphicPath *GrGraphicCompoundPath::pathPtrAtIndex(i32_t index) noexcept {
	
	return index >= 0 && index < mPaths.size() ? &mPaths[index] : nullptr;
}



GrGraphicPath *GrGraphicCompoundPath::lastPathPtr() noexcept {
	
    auto index = mPaths.size() - 1;
	return index >= 0 ? &mPaths[index] : nullptr;
}



bool GrGraphicCompoundPath::bounds(GrRectd &outBounds) const noexcept {

	// TODO: Implement!

	return false;
}



void GrGraphicCompoundPath::clear() noexcept {

    mPaths.clear();
}



gr_err_t GrGraphicCompoundPath::addEmptyPath(i32_t pointCapacity) noexcept {

    gr_err_t result = Gr::SUCCESS;

    try {
        mPaths.push_back(GrGraphicPath());
        mMustAddPath = false;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        result = Gr::ERR_STD_EXCEPTION;
        std::cerr << "GrGraphicCompoundPath::addPath std::exception: " << e.what() << std::endl; // TODO:!!!!
    }

    return result;
}



void _CGPathEnumerationCallback(void *info, const CGPathElement *element) {

    if (info)
        ((GrGraphicCompoundPath *)info)->_addCGPathElement(element);
}



GrRectd GrGraphicCompoundPath::buildFromText(const GrFont &font, const char *text) noexcept {

    GrRectd bounds;

    if (text) {

        NSString *nsString = [NSString stringWithUTF8String:text];
        i32_t charCount = (i32_t)[nsString length];

        unichar chars[charCount];
        CGGlyph glyphs[charCount];
        CGSize advances[charCount];
        CGRect boundingRects[charCount];
        CTFontRef ctFont = font.getCTFont();

        [nsString getCharacters:chars range:NSMakeRange(0, charCount)];

        CTFontGetGlyphsForCharacters(ctFont, chars, glyphs, charCount);
        CTFontGetAdvancesForGlyphs(ctFont, kCTFontOrientationDefault, glyphs, advances, charCount);

        CGRect boundingBox = CTFontGetBoundingRectsForGlyphs(ctFont, kCTFontOrientationDefault, glyphs, boundingRects, charCount);

        r64_t minX = boundingRects[0].origin.x;
        r64_t maxX = minX;
        r64_t minY = 1000000.0;
        r64_t maxY = -1000000.0;

        bounds.mWidth = 0.0;
        mMustAddPath = true;
        for (i32_t i = 0; i < charCount; i++) {

            CGPathRef path = CTFontCreatePathForGlyph(ctFont, glyphs[i], NULL);
            CGPathApply(path, this, _CGPathEnumerationCallback);
            mOffset.translate(advances[i].width, advances[i].height);
            CGPathRelease(path);
            
            if (boundingRects[i].origin.y < minY)
                minY = boundingRects[i].origin.y;
            if (boundingRects[i].origin.y + boundingRects[i].size.height > maxY)
                maxY = boundingRects[i].origin.y + boundingRects[i].size.height;

            if (i < charCount - 1)
                maxX += advances[i].width;
            else
                maxX += boundingRects[i].size.width;
        }

        bounds.mX = minX;
        bounds.mY = minY - maxY - minY;
        bounds.mWidth = maxX - minX;
        bounds.mHeight = maxY - minY;

        finish();
    }
        
    return bounds;
}



GrRectd GrGraphicCompoundPath::buildFromText(const GrFont &font, const GrString &text) noexcept {

    return buildFromText(font, text.utf8());
}



void GrGraphicCompoundPath::_addCGPathElement(const CGPathElement *element) noexcept {

    if (mMustAddPath)
        addEmptyPath();

    auto p = lastPathPtr();
    if (!p)
        return;

    switch (element->type) {

        case kCGPathElementMoveToPoint:
        case kCGPathElementAddLineToPoint:
            p->addPoint(mOffset.mX + element->points[0].x, mOffset.mY - element->points[0].y);
            break;

        case kCGPathElementAddQuadCurveToPoint:
            {
                r64_t cx = mOffset.mX + element->points[0].x;
                r64_t cy = mOffset.mY - element->points[0].y;
                r64_t x = mOffset.mX + element->points[1].x;
                r64_t y = mOffset.mY - element->points[1].y;


                auto lp = (GrGraphicPathPoint *)p->lastPointPtr();

                r64_t c1x = lp->mAnchor.mX + 2.0 / 3.0 * (cx - lp->mAnchor.mX);
                r64_t c2x = x + 2.0 / 3.0 * (cx - x);
                r64_t c1y = lp->mAnchor.mY + 2.0 / 3.0 * (cy - lp->mAnchor.mY);
                r64_t c2y = y + 2.0 / 3.0 * (cy - y);

                lp->setRight(c1x, c1y);
                p->addPointLeft(x, y, c2x, c2y);
            }
            break;

        case kCGPathElementAddCurveToPoint:
            {
                auto lp = (GrGraphicPathPoint *)p->lastPointPtr();
                lp->setRight(mOffset.mX + element->points[0].x, mOffset.mY - element->points[0].y);
                p->addPointLeft(mOffset.mX + element->points[2].x, mOffset.mY - element->points[2].y,
                                mOffset.mX + element->points[1].x, mOffset.mY - element->points[1].y);
            }
            break;

        case kCGPathElementCloseSubpath:
            p->close();
            mMustAddPath = true;
            break;
            
        default: break;
    }
}



void GrGraphicCompoundPath::finish() noexcept {
    
    // TODO: ???
}



void GrGraphicCompoundPath::addAllPaths(GrGraphicContext &gc) const noexcept {

    for (auto &path : mPaths) {
        gc.addPath((GrGraphicPath *)&path);
    }
}



void GrGraphicCompoundPath::fill(GrGraphicContext &gc) const noexcept {

    addAllPaths(gc);
    gc.fillPath();
}



void GrGraphicCompoundPath::fillEvenOdd(GrGraphicContext &gc) const noexcept {
	
    addAllPaths(gc);
    gc.fillPathEvenOdd();
}



void GrGraphicCompoundPath::stroke(GrGraphicContext &gc, GrStrokeStyle *strokeStyle) const noexcept {

    addAllPaths(gc);
    gc.strokePath();
}



void GrGraphicCompoundPath::addClip(GrGraphicContext &gc) const noexcept {
    
    addAllPaths(gc);
    gc.clipPath();
}
