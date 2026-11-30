//
//  GrGraphicContext.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.05.16.
//

#include "GrGraphicContext.h"
#include "GrArray.h"
#include "GrVec2.h"
#include "GrMat3.h"
#include "GrRGB.h"
#include "GrRGBA.h"
#include "GrString.h"
#include "GrFont.h"
#include "GrIcon.h"
#include "GrImage.h"
#include "GrGradient.h"
#include "GrGraphicPath.h"
#include "GrGraphicPathPoint.h"
#include "GrComponent.h"
#include "GrView.h"
#include "GrLine.h"
#include "GrBezier.h"
#include "GrCatmullRomCurve.h"
#include "GrAudio.h"



GrGraphicContext::GrGraphicContext(GrComponent *component) noexcept {
	
    _init();

    mNSGraphicsContext = [NSGraphicsContext currentContext];
	mCGContext = [mNSGraphicsContext CGContext];

    mCGColorSpace = CGColorSpaceCreateDeviceRGB();
    // mCGColorSpace = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);  // Todo: An alternative?

	if (component) {
		mFlipped = component->isFlippedView();
		mWidth = component->width();
		mHeight = component->height();
        mComponent = component;
	}
    
}



GrGraphicContext::GrGraphicContext(GrImage *image) noexcept {

    _init();

    if (image) {

        image->graphicContext(this);

        mWidth = image->width();
		mHeight = image->height();

        switch (image->colorModel()) {
            case GrColorModel::Lumina:
            case GrColorModel::LuminaAlpha:
                mCGColorSpace = CGColorSpaceCreateDeviceGray();
                break;

            case GrColorModel::CMYK:
                mCGColorSpace = CGColorSpaceCreateDeviceCMYK();

            case GrColorModel::RGB:
            case GrColorModel::RGBA:
            default:
                mCGColorSpace = CGColorSpaceCreateDeviceRGB();
                break;
        }

        // mCGColorSpace = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);    // TODO: Should this be configurable?

        if (mCGContext)
        
        CGContextSetAllowsAntialiasing(mCGContext, true);
        CGContextSetShouldAntialias(mCGContext, true);
        
        CGContextSetAllowsFontSmoothing(mCGContext, true);
        CGContextSetShouldSmoothFonts(mCGContext, true);
        
        CGContextSetAllowsFontSubpixelPositioning(mCGContext, true);
        CGContextSetShouldSubpixelPositionFonts(mCGContext, true);
        
        CGContextSetAllowsFontSubpixelQuantization(mCGContext, false);
        CGContextSetShouldSubpixelQuantizeFonts(mCGContext, false);
        
        GR_RETAIN(image);
        mImage = image;
	}
}



GrGraphicContext *GrGraphicContext::beginDrawing(GrView *view, GrImage *image, GrDimensiond &outDimension) noexcept {
    
    GrGraphicContext *gc = nullptr;

    if (view != nullptr) {
        gc = new GrGraphicContext(view);
        gc->mBeginEndMode = true;
        outDimension = view->dimension();
    }
    else if (image != nullptr) {
        gc = new GrGraphicContext(image);
        gc->mBeginEndMode = true;
        outDimension = image->dimension();

        GR_RETAIN(image);
        gc->mImage = image;

        image->clear();
        image->beginDrawing();
    }
    
    return gc;
}



void GrGraphicContext::endDrawing() noexcept {
    
    if (mBeginEndMode) {

        if (mImage != nullptr) {
            mImage->endDrawing();
            GR_RELEASE(mImage);
        }
        
        mBeginEndMode = false;
    }
}



GrGraphicContext::~GrGraphicContext() noexcept {

	CGColorSpaceRelease(mCGColorSpace);
    GR_RELEASE(mImage);
}



void GrGraphicContext::_init() noexcept {
    
    mFillColor.white();
    mStrokeColor.black();
}



void GrGraphicContext::setFillColor(const GrRGB &color, r32_t alpha) noexcept {

    mFillColor.set(color, alpha);

    CGContextSetRGBFillColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], alpha);
}



void GrGraphicContext::setFillColor(const GrRGBA &color) noexcept {
	
    mFillColor = color;

    CGContextSetRGBFillColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], color.mAlpha);
}



void GrGraphicContext::setFillColor(r32_t r, r32_t g, r32_t b, r32_t alpha) noexcept {

    mFillColor.set(r, g, b, alpha);

    CGContextSetRGBFillColor(mCGContext, r, g, b, alpha);
}



void GrGraphicContext::setStrokeColor(const GrRGB &color, r32_t alpha) noexcept {
	
    mStrokeColor.set(color, alpha);

    CGContextSetRGBStrokeColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], alpha);
}



void GrGraphicContext::setStrokeColor(const GrRGBA &color) noexcept {
	
    mStrokeColor = color;

    CGContextSetRGBStrokeColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], color.mAlpha);
}



void GrGraphicContext::setStrokeColor(r32_t r, r32_t g, r32_t b, r32_t alpha) noexcept {
	
    mStrokeColor.set(r, g, b, alpha);

    CGContextSetRGBStrokeColor(mCGContext, r, g, b, alpha);
}



void GrGraphicContext::setDrawColor(const GrRGB &color, r32_t alpha) noexcept {
	
    mFillColor.set(color, alpha);
    mStrokeColor.set(color, alpha);

    CGContextSetRGBFillColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], alpha);
	CGContextSetRGBStrokeColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], alpha);
}



void GrGraphicContext::setDrawColor(const GrRGBA &color) noexcept {
	
    mFillColor = color;
    mStrokeColor = color;

    CGContextSetRGBFillColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], color.mAlpha);
	CGContextSetRGBStrokeColor(mCGContext, color.mData[0], color.mData[1], color.mData[2], color.mAlpha);
}



void GrGraphicContext::setDrawColor(r32_t r, r32_t g, r32_t b, r32_t alpha) noexcept {

    mFillColor.set(r, g, b, alpha);
    mStrokeColor.set(r, g, b, alpha);

    CGContextSetRGBFillColor(mCGContext, r, g, b, alpha);
	CGContextSetRGBStrokeColor(mCGContext, r, g, b, alpha);
}



//

void GrGraphicContext::setTextMatrix(r64_t a, r64_t b, r64_t c, r64_t d, r64_t tx, r64_t ty) const noexcept {
	
	if (!mFlipped)
		d = -d;
	CGContextSetTextMatrix(mCGContext, CGAffineTransformMake(a, b, c, d, tx, ty));
}



void GrGraphicContext::scale(r64_t originX, r64_t originY, r64_t scale) const noexcept {
	
	CGContextTranslateCTM(mCGContext, originX, originY);
	CGContextScaleCTM(mCGContext, scale, scale);
	CGContextTranslateCTM(mCGContext, -originX, -originY);
}



void GrGraphicContext::scale(const GrVec2d &origin, r64_t scale) const noexcept {

	this->scale(origin.mX, origin.mY, scale);
}



void GrGraphicContext::scale(const GrRectd &rect, r64_t scale) const noexcept {
	
	this->scale(rect.centerX(), rect.centerY(), scale);
}



//


void GrGraphicContext::moveToPoint(r64_t x, r64_t y) noexcept {

	CGContextMoveToPoint(mCGContext, x, y);
    mLastX = x;
    mLastY = y;
}



void GrGraphicContext::moveToPoint(const GrVec2d &point) noexcept {
 
	CGContextMoveToPoint(mCGContext, point.mX, point.mY);
    mLastX = point.mX;
    mLastY = point.mY;
}



void GrGraphicContext::lineToPoint(r64_t x, r64_t y) noexcept {

	CGContextAddLineToPoint(mCGContext, x, y);
    mLastX = x;
    mLastY = y;
}



void GrGraphicContext::lineToPoint(const GrVec2d &point) noexcept {
	
	CGContextAddLineToPoint(mCGContext, point.mX, point.mY);
    mLastX = point.mX;
    mLastY = point.mY;
}



void GrGraphicContext::curveToPoint(r64_t c1x, r64_t c1y, r64_t c2x, r64_t c2y, r64_t x, r64_t y) noexcept {

	CGContextAddCurveToPoint(mCGContext, c1x, c1y, c2x, c2y, x, y);
    mLastX = x;
    mLastY = y;
}



void GrGraphicContext::curveToPoint(const GrVec2d &control1, const GrVec2d &control2, const GrVec2d &point) noexcept {

	CGContextAddCurveToPoint(mCGContext, control1.mX, control1.mY, control2.mX, control2.mY, point.mX, point.mY);
    mLastX = point.mX;
    mLastY = point.mY;
}



void GrGraphicContext::curveToPoint(r64_t cx, r64_t cy, r64_t x, r64_t y) noexcept {

    r64_t c1x = mLastX + 2.0 / 3.0 * (cx - mLastX);
    r64_t c2x = x + 2.0 / 3.0 * (cx - x);
    r64_t c1y = mLastY + 2.0 / 3.0 * (cy - mLastY);
    r64_t c2y = y + 2.0 / 3.0 * (cy - y);

    CGContextAddCurveToPoint(mCGContext, c1x, c1y, c2x, c2y, x, y);
    mLastX = x;
    mLastY = y;
}



void GrGraphicContext::addPath(GrGraphicPath *path) noexcept {
	
	if (path) {

		GrGraphicPathPoint *prevPoint = nullptr;
		GrGraphicPathPoint *firstPoint = nullptr;
		
        for (i32_t pointIndex = 0; pointIndex < path->pointCount(); pointIndex++) {
            
            auto point = path->pointPtrAtIndex(pointIndex);

			if (!prevPoint) {
				firstPoint = point;
				moveToPoint(point->mAnchor);
			}
			else {
				if (prevPoint->mRightFlag && point->mLeftFlag) {
					curveToPoint(prevPoint->mRight, point->mLeft, point->mAnchor);
				}
				else if (prevPoint->mRightFlag) {
					curveToPoint(prevPoint->mRight, point->mAnchor, point->mAnchor);
				}
				else if (point->mLeftFlag) {
					curveToPoint(prevPoint->mAnchor, point->mLeft, point->mAnchor);
				}
				else {
					lineToPoint(point->mAnchor);
				}
			}
			
			prevPoint = point;
		}
		
		if (path->mClosed)
			closePath();
	}
}



void GrGraphicContext::addPath(GrGraphicPath *path, const GrGraphicPathSplitParam &splitParam) noexcept {
	
	if (path) {

		r64_t ts = 0.0;
		r64_t te = 1.0;

		ts = splitParam.mT0;
		for (i32_t i = splitParam.mStartIndex; i <= splitParam.mEndIndex; i++) {

			GrBezier bezier;
			path->bezierAtIndex(i, bezier);

			if (i == splitParam.mStartIndex) {
				ts = splitParam.mT0;
			}
			else
				ts = 0.0;

			if (i == splitParam.mEndIndex)
				te = splitParam.mT1;
			else
				te = 1.0;

			if (bezier.truncate(ts, te, bezier)) {

				if (i == splitParam.mStartIndex)
					moveToPoint(bezier.mPoints[0]);
				curveToPoint(bezier.mPoints[1], bezier.mPoints[2], bezier.mPoints[3]);
			}

//			if (path->mClosed)
//				closePath();
		}
	}
}



void GrGraphicContext::addRectPath(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	CGContextAddRect(mCGContext, CGRectMake(x, y, width, height));
}



void GrGraphicContext::addRectPath(const GrRectd &rect) noexcept {

	CGContextAddRect(mCGContext, CGRectMake(rect.mX, rect.mY, rect.mWidth, rect.mHeight));
}



bool GrGraphicContext::addFramePath(const GrRectd &rect, r64_t top, r64_t right, r64_t bottom, r64_t left) noexcept {

	i32_t mode = 0x0;
	if (top > FLT_EPSILON)
		mode |= 0x1;
	if (right > FLT_EPSILON)
		mode |= 0x2;
	if (bottom > FLT_EPSILON)
		mode |= 0x4;
	if (left > FLT_EPSILON)
		mode |= 0x8;
						
	if (mode == 0x0)
		return false;

	GR_CLAMP_MIN(top, 0);
	GR_CLAMP_MIN(right, 0);
	GR_CLAMP_MIN(bottom, 0);
	GR_CLAMP_MIN(left, 0);
		
	r64_t w = rect.mWidth;
	r64_t h = rect.mHeight;
	r64_t x0 = rect.mX;
	r64_t x3 = rect.x2();
	r64_t x1 = x0 + left;
	r64_t x2 = x3 - right;
		
	r64_t y0, y1, y2, y3;
	if (mFlipped) {
		y0 = rect.mY;
		y3 = rect.y2();
		y1 = y0 + top;
		y2 = y3 - bottom;
	}
	else {
		y0 = rect.y2();
		y3 = rect.mY;
		y1 = y0 - top;
		y2 = y3 + bottom;
	}

	if (top + bottom > h || right + left > w) {
		moveToPoint(x0, y0);
		lineToPoint(x3, y0);
		lineToPoint(x3, y3);
		lineToPoint(x0, y3);
		closePath();
	}
	else {
			
		bool topFlag = false;
		bool rightFlag = false;
		bool bottomFlag = false;
		bool leftFlag = false;
			
		if (mode == 0x1) {
			topFlag = true;
		}
		else if (mode == 0x2) {
			rightFlag = true;
		}
		else if (mode == 0x3) {
			moveToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x2, y3);
			lineToPoint(x2, y1);
			lineToPoint(x0, y1);
			closePath();
		}
		else if (mode == 0x4) {
			bottomFlag = true;
		}
		else if (mode == 0x5) {
			topFlag = bottomFlag = true;
		}
		else if (mode == 0x6) {
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			lineToPoint(x0, y2);
			lineToPoint(x2, y2);
			lineToPoint(x2, y0);
			closePath();
		}
		else if (mode == 0x7) {
			lineToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			lineToPoint(x0, y2);
			lineToPoint(x2, y2);
			lineToPoint(x2, y1);
			lineToPoint(x0, y1);
			closePath();
		}
		else if (mode == 0x8) {
			leftFlag = true;
		}
		else if (mode == 0x9) {
			lineToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y1);
			lineToPoint(x1, y1);
			lineToPoint(x1, y3);
			lineToPoint(x0, y3);
			closePath();
		}
		else if (mode == 0xA) {
			rightFlag = leftFlag = true;
		}
		else if (mode == 0xB) {
			lineToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x2, y3);
			lineToPoint(x2, y1);
			lineToPoint(x1, y1);
			lineToPoint(x1, y3);
			lineToPoint(x0, y3);
			closePath();
		}
		else if (mode == 0xC) {
			lineToPoint(x0, y0);
			lineToPoint(x1, y0);
			lineToPoint(x1, y2);
			lineToPoint(x3, y2);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			closePath();
		}
		else if (mode == 0xD) {
			lineToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y1);
			lineToPoint(x1, y1);
			lineToPoint(x1, y2);
			lineToPoint(x3, y2);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			closePath();
		}
		else if (mode == 0xE) {
			lineToPoint(x0, y0);
			lineToPoint(x1, y0);
			lineToPoint(x1, y2);
			lineToPoint(x2, y2);
			lineToPoint(x2, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			closePath();
		}
		else if (mode == 0xF) {
			moveToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x0, y3);
			closePath();
			moveToPoint(x1, y1);
			lineToPoint(x2, y1);
			lineToPoint(x2, y2);
			lineToPoint(x1, y2);
			closePath();
		}

		if (topFlag) {
			moveToPoint(x0, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y1);
			lineToPoint(x3, y1);
			closePath();
		}
			
		if (rightFlag) {
			moveToPoint(x2, y0);
			lineToPoint(x3, y0);
			lineToPoint(x3, y3);
			lineToPoint(x2, y3);
			closePath();
		}
			
		if (bottomFlag) {
			moveToPoint(x0, y2);
			lineToPoint(x3, y2);
			lineToPoint(x3, y3);
			lineToPoint(x3, y3);
			closePath();
		}
			
		if (leftFlag) {
			moveToPoint(x0, y0);
			lineToPoint(x1, y0);
			lineToPoint(x1, y3);
			lineToPoint(x0, y3);
			closePath();
		}
	}

	return true;
}




void GrGraphicContext::addOvalPath(const GrRectd &rect) noexcept {
	
	CGContextAddEllipseInRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::addCirclePath(r64_t x, r64_t y, r64_t radius) noexcept {

	r64_t d = radius + radius;
	CGContextAddEllipseInRect(mCGContext, CGRectMake(x - radius, y - radius, d, d));
}



void GrGraphicContext::addCirclePath(const GrVec2d &center, r64_t radius) noexcept {

	r64_t d = radius + radius;
	CGContextAddEllipseInRect(mCGContext, CGRectMake(center.mX - radius, center.mY - radius, d, d));
}



void GrGraphicContext::addRoundBarPath(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	if (std::fabs(width - height) <= 0) {
		
		// Draw as circle
		
		CGContextAddEllipseInRect(mCGContext, CGRectMake(x, y, width, height));
	}
	else {
		bool horizontal = width > height;
		r64_t radius = horizontal ? height / 2.0 : width / 2.0;
		r64_t a = radius * 0.55228475;
		
		r64_t x1 = x;
		r64_t x2 = x + radius - a;
		r64_t x3 = x + radius;
		r64_t x6 = x + width;
		r64_t x5 = x6 - radius + a;
		r64_t x4 = x6 - radius;

		r64_t y1 = y;
		r64_t y2 = y + radius - a;
		r64_t y3 = y + radius;
		r64_t y6 = y + height;
		r64_t y5 = y6 - radius + a;
		r64_t y4 = y6 - radius;

		moveToPoint(x4, y1);
		curveToPoint(x5, y1, x6, y2, x6, y3);
		if (!horizontal)
			lineToPoint(x6, y4);
		curveToPoint(x6, y5, x5, y6, x4, y6);
		if (horizontal)
			lineToPoint(x3, y6);
		curveToPoint(x2, y6, x1, y5, x1, y4);
		if (!horizontal)
			lineToPoint(x1, y3);
		curveToPoint(x1, y2, x2, y1, x3, y1);
		if (horizontal)
			lineToPoint(x4, y1);
		closePath();
	}
}



void GrGraphicContext::addRoundBarPath(const GrRectd &rect) noexcept {
	
	addRoundBarPath(rect.mX, rect.mY, rect.mWidth, rect.mHeight);
}



void GrGraphicContext::addRoundRectPath(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept {
	
	r64_t a = radius * 0.3907;
	r64_t b = radius * 0.5944;
	r64_t c = radius * 0.7854;
	r64_t d = radius * 0.9764;
	
	r64_t x0 = x;
	r64_t x1 = x + radius;
	r64_t x1a = x1 - a;
	r64_t x1b = x1 - b;
	r64_t x1c = x1 - c;
	r64_t x1d = x1 - d;
	r64_t x2 = x + width - radius;
	r64_t x2a = x2 + a;
	r64_t x2b = x2 + b;
	r64_t x2c = x2 + c;
	r64_t x2d = x2 + d;
	r64_t x3 = x + width;
	
	r64_t y0 = y;
	r64_t y1 = y + radius;
	r64_t y1a = y1 - a;
	r64_t y1b = y1 - b;
	r64_t y1c = y1 - c;
	r64_t y1d = y1 - d;
	r64_t y2 = y + height - radius;
	r64_t y2a = y2 + a;
	r64_t y2b = y2 + b;
	r64_t y2c = y2 + c;
	r64_t y2d = y2 + d;
	r64_t y3 = y + height;
	
	moveToPoint(x2, y0);
	curveToPoint(x2a, y0, x2b, y1d, x2c, y1c);
	curveToPoint(x2 + d, y1 - b, x3, y1 - a, x3, y1);
	lineToPoint(x3, y2);
	curveToPoint(x3, y2a, x2d, y2b, x2c, y2c);
	curveToPoint(x2b, y2d, x2a, y3, x2, y3);
	lineToPoint(x1, y3);
	curveToPoint(x1a, y3, x1b, y2d, x1c, y2c);
	curveToPoint(x1d, y2b, x0, y2a, x0, y2);
	lineToPoint(x0, y1);
	curveToPoint(x0, y1a, x1d, y1b, x1c, y1c);
	curveToPoint(x1b, y1d, x1a, y0, x1, y0);
	closePath();
}



void GrGraphicContext::addRoundRectPath(const GrRectd &rect, r64_t radius) noexcept {
	
	addRoundRectPath(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius);
}



void GrGraphicContext::addRoundRectPath(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {
	
	r64_t a = 0.55228475;
	r64_t b = 1.0 - a;

	r64_t x2 = x + width;
	r64_t y2 = y + height;

	if (radius1 < FLT_MIN)
		moveToPoint(x2, y);
	else {
		moveToPoint(x2 - radius1, y);
		curveToPoint(x2 - b * radius1, y, x2, y + b * radius1, x2, y + radius1);
	}
		
	if (radius2 < FLT_MIN)
		lineToPoint(x2, y2);
	else {
		lineToPoint(x2, y2 - radius2);
		curveToPoint(x2, y2 - b * radius2, x2 - b * radius2, y2, x2 - radius2, y2);
	}

	if (radius3 < FLT_MIN)
		lineToPoint(x, y2);
	else {
		lineToPoint(x + radius3, y2);
		curveToPoint(x + b * radius3, y2, x, y2 - b * radius3, x, y2 - radius3);
	}

	if (radius4 < FLT_MIN)
		lineToPoint(x, y);
	else {
		lineToPoint(x, y + radius4);
		curveToPoint(x, y + b * radius4, x + b * radius4, y, x + radius4, y);
	}

	closePath();
}



void GrGraphicContext::addRoundRectPath(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {

	addRoundRectPath(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius1, radius2, radius3, radius4);
}




void GrGraphicContext::addRingPath(const GrVec2d &center, r64_t innerRadius, r64_t outerRadius, r64_t angle, r64_t span) noexcept {
	
	if (span > 0.0) {

		angle = Gr::degtorad(angle);
		span = Gr::degtorad(span);
		r64_t endAngle = angle + span;
		
		CGContextAddArc(mCGContext, center.mX, center.mY, outerRadius, angle, endAngle, false);
		CGContextAddArc(mCGContext, center.mX, center.mY, innerRadius, endAngle, angle, true);
		closePath();
	}
}



void GrGraphicContext::addTrianglePath(r64_t x, r64_t y, r64_t width, r64_t height, GrDirection direction) noexcept {

	switch (direction) {
			
		case GrDirection::LeftToRight:
			moveToPoint(x + width, y + height * 0.5);
			lineToPoint(x, y + height);
			lineToPoint(x, y);
			closePath();
			break;

		case GrDirection::RightToLeft:
			moveToPoint(x, y + height * 0.5f);
			lineToPoint(x + width, y);
			lineToPoint(x + width, y + height);
			closePath();
			break;

		case GrDirection::BottomToTop:
			moveToPoint(x + width * 0.5f, y);
			lineToPoint(x + width, y + height);
			lineToPoint(x, y + height);
			closePath();
			break;

		case GrDirection::TopToBottom:
			moveToPoint(x + width * 0.5f, y + height);
			lineToPoint(x, y);
			lineToPoint(x + width, y);
			closePath();
			break;
			
		default:
			break;
	}
}



void GrGraphicContext::addTrianglePath(const GrRectd &rect, GrDirection direction) noexcept {
	
	addTrianglePath(rect.mX, rect.mY, rect.mWidth, rect.mHeight, direction);
}



void GrGraphicContext::addPolygonPath(i32_t pointCount, const GrVec2d *points) noexcept {
    
    if (points && pointCount > 2) {

        const GrVec2d *p = points;
        moveToPoint(*p);

        for (i32_t i = 1; i < pointCount; i++) {

            p++;
            lineToPoint(*p);
        }

        closePath();
    }
}



/*
 *	Line
 *
 ********************************************************************************/


void GrGraphicContext::strokeLine(r64_t x1, r64_t y1, r64_t x2, r64_t y2) noexcept {

	beginPath();
	moveToPoint(x1, y1);
	lineToPoint(x2, y2);
	strokePath();
}



void GrGraphicContext::strokeLine(const GrVec2d &point1, const GrVec2d &point2) noexcept {

	beginPath();
	moveToPoint(point1);
	lineToPoint(point2);
	strokePath();
}



void GrGraphicContext::strokeLineXZ(const GrVec3d &point1, const GrVec3d &point2) noexcept {

    beginPath();
    moveToPoint(point1.mX, point1.mZ);
    lineToPoint(point2.mX, point2.mZ);
    strokePath();
}



void GrGraphicContext::strokeLineXY(const GrVec3d &point1, const GrVec3d &point2) noexcept {

    beginPath();
    moveToPoint(point1.mX, point1.mY);
    lineToPoint(point2.mX, point2.mY);
    strokePath();
}



void GrGraphicContext::strokeLine(const GrLined &line) noexcept {

	beginPath();
	moveToPoint(line.mP1);
	lineToPoint(line.mP2);
	strokePath();
}



void GrGraphicContext::strokeHorizontalLine(r64_t x1, r64_t x2, r64_t y) noexcept {
	
	beginPath();
	moveToPoint(x1, y);
	lineToPoint(x2, y);
	strokePath();
}



void GrGraphicContext::strokeVerticalLine(r64_t x, r64_t y1, r64_t y2) noexcept {
    
    beginPath();
    moveToPoint(x, y1);
    lineToPoint(x, y2);
    strokePath();
}



void GrGraphicContext::strokeHorizontalConnection(const GrVec2d &startPoint, const GrVec2d &endPoint) noexcept {
	
	r64_t a = std::fabs(endPoint.mX - startPoint.mX) / 2.0;
	if (a < 8.0)
		a = 8.0;

	beginPath();
	moveToPoint(startPoint);
	curveToPoint(startPoint.mX + a, startPoint.mY, endPoint.mX - a, endPoint.mY, endPoint.mX, endPoint.mY);
	strokePath();
}



/*
 *	Bezier
 *
 ********************************************************************************/


void GrGraphicContext::strokeBezier(const GrBezier &bezier) noexcept {
	
	beginPath();
	moveToPoint(bezier.mPoints[0]);
	curveToPoint(bezier.mPoints[1], bezier.mPoints[2], bezier.mPoints[3]);
	strokePath();
}



/**
 *  @brief Stroke a Catmull Rom curve
 *
 */
void GrGraphicContext::strokeCatmullRomCurve(const GrCatmullRomCurve &catmullRomCurve, i32_t resolution) noexcept {
    
    beginPath();

    GR_CLAMP(resolution, 1, 10000);    // TODO: Set max

    GrVec2d point;
    catmullRomCurve.pointOnCurve(0.0, point);
    moveToPoint(point);
    for (i32_t i = 1; i < resolution; i++) {
        catmullRomCurve.pointOnCurve((r64_t)i / resolution, point);
        lineToPoint(point);
        printf("%d: %f, %f\n", i, point.mX, point.mY);
    }

    strokePath();
}



/*
 *	Rect
 *
 ********************************************************************************/


void GrGraphicContext::fillRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	if (width > 0 && height > 0)
		CGContextFillRect(mCGContext,CGRectMake(x, y, width, height));
}



void GrGraphicContext::fillRect(const GrRectd &rect) noexcept {

	CGContextFillRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::fillRect(const GrRectd &rect, r64_t radius) noexcept {
	
	if (radius < FLT_EPSILON)
		fillRect(rect);
	else
		fillRoundRect(rect, radius);
}



void GrGraphicContext::fillRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept {

	beginPath();
	addRoundRectPath(x, y, width, height, radius);
	fillPath();
}



void GrGraphicContext::fillRoundRect(const GrRectd &rect, r64_t radius) noexcept {
	
	fillRoundRect(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius);
}



void GrGraphicContext::fillRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {
	
	beginPath();
	addRoundRectPath(x, y, width, height, radius1, radius2, radius3, radius4);
	fillPath();
}



void GrGraphicContext::fillRoundRect(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {
	
	fillRoundRect(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius1, radius2, radius3, radius4);
}



void GrGraphicContext::fillRoundBar(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {
	
	beginPath();
	addRoundBarPath(x, y, width, height);
	fillPath();
}



void GrGraphicContext::fillRoundBar(const GrRectd &rect) noexcept {

	fillRoundBar(rect.mX, rect.mY, rect.mWidth, rect.mHeight);
}



void GrGraphicContext::fillFrame(const GrRectd &rect, r64_t size) noexcept {
	
	beginPath();
	addRectPath(rect);
	addRectPath(rect.mX + size, rect.mY + size, rect.mWidth - size * 2, rect.mHeight - size * 2);
	fillPathEvenOdd();
}



void GrGraphicContext::fillFrame(const GrRectd &rect, r64_t width, r64_t height) noexcept {
	
	beginPath();
	addRectPath(rect);
	addRectPath(rect.mX + width, rect.mY + height, rect.mWidth - width * 2, rect.mHeight - height * 2);
	fillPathEvenOdd();
}



void GrGraphicContext::fillFrame(const GrRectd &rect, r64_t top, r64_t right, r64_t bottom, r64_t left) noexcept {
	
	beginPath();
	addFramePath(rect, top, right, bottom, left);
	fillPathEvenOdd();
}



void GrGraphicContext::strokeRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	CGContextStrokeRect(mCGContext, CGRectMake(x, y, width, height));
}



void GrGraphicContext::strokeRect(const GrRectd &rect) noexcept {
	
	CGContextStrokeRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::strokeRect(const GrRectd &rect, r64_t offset) noexcept {
	
	CGContextStrokeRect(mCGContext, CGRectMake(rect.mX - offset, rect.mY - offset, rect.mWidth + offset * 2, rect.mHeight + offset * 2));
}



void GrGraphicContext::strokeRoundBar(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {
	
	beginPath();
	addRoundBarPath(x, y, width, height);
	strokePath();
}



void GrGraphicContext::strokeRoundBar(const GrRectd &rect) noexcept {
	
	strokeRoundBar(rect.mX, rect.mY, rect.mWidth, rect.mHeight);
}



void GrGraphicContext::strokeRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept {

	beginPath();
	addRoundRectPath(x, y, width, height, radius);
	strokePath();
}



void GrGraphicContext::strokeRoundRect(const GrRectd &rect, r64_t radius) noexcept {
	
	strokeRoundRect(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius);
}



void GrGraphicContext::strokeRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {
	
	beginPath();
	addRoundRectPath(x, y, width, height, radius1, radius2, radius3, radius4);
	strokePath();
}



void GrGraphicContext::strokeRoundRect(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept {
	
	strokeRoundRect(rect.mX, rect.mY, rect.mWidth, rect.mHeight, radius1, radius2, radius3, radius4);
}



/*
 *	Triangle
 *
 ********************************************************************************/


void GrGraphicContext::fillTriangle(const GrRectd &rect, GrDirection direction) noexcept {

	beginPath();
	addTrianglePath(rect, direction);
	fillPath();
}



/*
 *    Polygon
 *
 ********************************************************************************/


void GrGraphicContext::fillPolygon(i32_t pointCount, const GrVec2d *points) noexcept {

    beginPath();
    addPolygonPath(pointCount, points);
    fillPath();
}


/*
 *	Oval/Circle
 *
 ********************************************************************************/


void GrGraphicContext::fillOval(const GrRectd &rect) noexcept {
	
	CGContextFillEllipseInRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::strokeOval(const GrRectd &rect) noexcept {
	
	CGContextStrokeEllipseInRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::fillCircle(const GrRectd &rect) noexcept {
	
	fillCircle(rect.centerX(), rect.centerY(), rect.shortSide() / 2);
}



void GrGraphicContext::fillCircle(const GrRectd &rect, r64_t minRadius, r64_t maxRadius) noexcept {
	
	r64_t radius = Gr::clampReal64(rect.shortSide() / 2.0, minRadius, maxRadius);
	fillCircle(rect.centerX(), rect.centerY(), radius);
}



void GrGraphicContext::fillCircle(r64_t x, r64_t y, r64_t radius) noexcept {
	
	if (radius > FLT_EPSILON) {
		r64_t diameter = radius + radius;
		CGContextFillEllipseInRect(mCGContext, CGRectMake(x - radius, y - radius, diameter, diameter));
	}
}



void GrGraphicContext::fillCircle(const GrVec2d &center, r64_t radius) noexcept {
	
	fillCircle(center.mX, center.mY, radius);
}



void GrGraphicContext::strokeCircle(r64_t x, r64_t y, r64_t radius) noexcept {
	
	r64_t diameter = radius + radius;
	CGContextStrokeEllipseInRect(mCGContext, CGRectMake(x - radius, y - radius, diameter, diameter));
}



void GrGraphicContext::strokeCircle(const GrVec2d &center, r64_t radius) noexcept {
	
	strokeCircle(center.mX, center.mY, radius);
}



void GrGraphicContext::fillRing(const GrVec2d &center, r64_t innerRadius, r64_t outerRadius, r64_t angle, r64_t span) noexcept {
	
	beginPath();
	addRingPath(center, innerRadius, outerRadius, angle, span);
	fillPath();
}



void GrGraphicContext::fillColorWheel(const GrVec2d &center, r64_t outerRadius, r64_t innerRadius) noexcept {

	GrImage *colorWheelImage = GrApp::colorWheelImage();
	if (colorWheelImage) {
			
		CGImageRef cgImage = colorWheelImage->cgImageRef();

		if (cgImage) {

			CGContextSaveGState(mCGContext);

			GrRectd outerRect(center.mX - outerRadius, center.mY - outerRadius, outerRadius * 2, outerRadius * 2);
			GrRectd innerRect(outerRect, outerRadius - innerRadius);
				
			beginPath();
			CGContextAddEllipseInRect(mCGContext, outerRect.cgRect());
			CGContextAddEllipseInRect(mCGContext, innerRect.cgRect());
			clipPathEvenOdd();
			
			CGContextDrawImage(mCGContext, outerRect.cgRect(), cgImage);

			CGContextRestoreGState(mCGContext);
		}
	}
}



void GrGraphicContext::fillAudioLocationControl(const GrVec2d &center, r64_t radius) noexcept {
	
	GrImage *AudioLocationImage = GrApp::audioLocationImage();
	if (AudioLocationImage) {
			
		CGImageRef cgImage = AudioLocationImage->cgImageRef();
			
		if (cgImage) {
				
			CGContextSaveGState(mCGContext);
				
			GrRectd rect(center.mX - radius, center.mY - radius, radius * 2, radius * 2);
				
			beginPath();
			addOvalPath(rect);
			clipPath();

			CGContextDrawImage(mCGContext, rect.cgRect(), cgImage);
				
			CGContextRestoreGState(mCGContext);
		}
	}
}



/*
 *	Image
 *
 ********************************************************************************/


void GrGraphicContext::drawImage(GrImage *image, const GrRectd &rect, r32_t alpha) noexcept {
	
	if (image) {
		
		if (CGImageRef cgImage = image->cgImageRef()) {

			CGContextSaveGState(mCGContext);

			if (mFlipped) {
				CGContextTranslateCTM(mCGContext, 0, rect.centerY());
				CGContextScaleCTM(mCGContext, 1, -1);
				CGContextTranslateCTM(mCGContext, 0, -rect.centerY());
			}

			CGContextSetAlpha(mCGContext, alpha);
			CGContextSetInterpolationQuality(mCGContext, kCGInterpolationMedium);
			CGContextDrawImage(mCGContext, rect.cgRect(), cgImage);

			CGContextRestoreGState(mCGContext);
		}
	}
}



/*
 *	Icon
 *
 ********************************************************************************/


void GrGraphicContext::drawIcon(const GrIcon *icon, const GrRectd &rect, r32_t alpha) noexcept {
	
	if (icon) {

		CGContextSaveGState(mCGContext);
		
//		CGContextTranslateCTM(mCGContext, 0.0, mHeight);
		CGContextScaleCTM(mCGContext, 1.0, -1.0);
		CGContextTranslateCTM(mCGContext, 0.0, - rect.mY * 2 - rect.mHeight);
		
		setAlpha(alpha);
		CGContextDrawImage(mCGContext, rect.cgRect(), icon->mImage);
		
		CGContextRestoreGState(mCGContext);
	}
}



void GrGraphicContext::drawIcon(const GrIcon *icon, const GrRectd &rect, const GrRGB &color, r32_t alpha) noexcept {
	
	if (icon) {
	
		CGContextSaveGState(mCGContext);

//		CGContextTranslateCTM(mCGContext, 0.0, mHeight);
		CGContextScaleCTM(mCGContext, 1, -1);
		CGContextTranslateCTM(mCGContext, 0, -rect.mHeight - rect.mY * 2 );
		
//		CGContextDrawImage(mCGContext, rect.getCGRect(), icon->mImage);
		CGContextClipToMask(mCGContext, rect.cgRect(), icon->mImage);
		setFillColor(color, alpha);
		fillRect(rect);

		CGContextRestoreGState(mCGContext);
	}
}



void GrGraphicContext::drawIconInCircle(const GrIcon *icon, const GrVec2d &center, r64_t radius, const GrRGB &bgColor, const GrRGB &iconColor, const GrRGB &borderColor, r64_t borderWidth, r32_t bgAlpha, r32_t borderAlpha, r32_t iconAlpha) noexcept {

	GrRectd rect(center.mX - radius, center.mY - radius, radius * 2, radius * 2);
	
	if (bgAlpha > 0) {

		setFillColor(bgColor, bgAlpha);
		fillOval(rect);

		if (borderWidth > 0) {
			rect.inset(borderWidth * 0.5f);
			setStrokeWidth(borderWidth);
			setStrokeColor(borderColor, borderAlpha);
			strokeOval(rect);
		}
	}
		
	if (icon) {
			
		drawIcon(icon, icon->getCenteredRect(rect), iconColor, iconAlpha);
	}
}



void GrGraphicContext::drawIconInRoundRect(const GrIcon *icon, const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4, const GrRGB &bgColor, const GrRGB &iconColor, const GrRGB &borderColor, r64_t borderWidth, r32_t bgAlpha, r32_t borderAlpha, r32_t iconAlpha) noexcept {
	
	GrRectd roundRect = rect;
	if (bgAlpha > 0) {

		setFillColor(bgColor, bgAlpha);
		fillRoundRect(roundRect, radius1, radius2, radius3, radius4);

		if (borderWidth > 0) {

			roundRect.inset(borderWidth * 0.5f);
			setStrokeWidth(borderWidth);
			setStrokeColor(borderColor, borderAlpha);
			strokeRoundRect(roundRect, radius1, radius2, radius3, radius4);
		}
	}
		
	if (icon) {
			
		drawIcon(icon, icon->getCenteredRect(rect), iconColor, iconAlpha);
	}
}



/*
 *	Text
 *
 ********************************************************************************/


GrRectd GrGraphicContext::textBounds(const GrString &string, const GrFont *font) const noexcept {
	
	return textBounds(string.utf8(), font);
}



GrRectd GrGraphicContext::textBounds(const char *text, const GrFont *font) const noexcept {
	
    GrRectd bounds;
    bounds.zero();

	if (text != nullptr) {

		setTextMatrix(1.0, 0.0, 0.0, -1.0, 0.0, 0.0);

        CTFontRef ctFont = font->getCTFont();
        CFDictionaryRef cfStrAttr = CFDictionaryCreate(
                    kCFAllocatorDefault,
                    (const void **)&kCTFontAttributeName,
                    (const void **)&ctFont,
                    1,
                    &kCFTypeDictionaryKeyCallBacks,
                    &kCFTypeDictionaryValueCallBacks);
        	
		CFStringRef cfStr = CFStringCreateWithCString(NULL, text, kCFStringEncodingUTF8);
		CFAttributedStringRef cfAttrStr = CFAttributedStringCreate(kCFAllocatorDefault, cfStr, cfStrAttr);
	
		CTLineRef line = CTLineCreateWithAttributedString(cfAttrStr);
	
		CGRect lineBounds = CTLineGetImageBounds(line, mCGContext);
		bounds.set(0, 0, lineBounds.size.width, lineBounds.size.height);
	
		CFRelease(cfStr);
		CFRelease(cfStrAttr);
		CFRelease(cfAttrStr);
		CFRelease(line);
	}
    
    return bounds;
}



void GrGraphicContext::drawText(const GrString &string, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {
	
	drawText(string.utf8(), pos, font, color, alpha);
}



void GrGraphicContext::drawText(const char *text, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {

	if (!font)
		font = GrApp::defaultUiFont();

	if (text) {
		
		setTextMatrix(1.0, 0.0, 0.0, -1.0, 0.0, 0.0);
	
		CGColorRef cgTextColor = color.createCGColor(alpha);
	
		CFStringRef keys[] = { kCTFontAttributeName, kCTForegroundColorAttributeName };
		CFTypeRef values[] = { font->getCTFont(), cgTextColor };
	
		CFDictionaryRef cfStrAttr =
			CFDictionaryCreate(kCFAllocatorDefault, (const void **)&keys,
							   (const void **)&values, sizeof(keys) / sizeof(keys[0]),
							   &kCFTypeDictionaryKeyCallBacks,
							   &kCFTypeDictionaryValueCallBacks);
	
	
		CFStringRef cfStr = CFStringCreateWithCString(NULL, text, kCFStringEncodingUTF8);
		CFAttributedStringRef cfAttrStr = CFAttributedStringCreate(kCFAllocatorDefault, cfStr, cfStrAttr);

	
		CTLineRef line = CTLineCreateWithAttributedString(cfAttrStr);
	
		CGContextSetTextPosition(mCGContext, pos.mX, pos.mY);
		CTLineDraw(line, mCGContext);

		CFRelease(cfStr);
		CFRelease(cfStrAttr);
		CFRelease(cfAttrStr);
		CFRelease(line);
		CGColorRelease(cgTextColor);
	}
}



void GrGraphicContext::drawTextInt(i32_t value, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {

    char buffer[100];
    snprintf(buffer, 100, "%d", value);
    drawText(buffer, pos, font, color, alpha);
}



r64_t GrGraphicContext::drawTextInRect(const GrString &string, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {
	
	return drawTextInRect(string.utf8(), rect, alignment, font, color, alpha);
}



r64_t GrGraphicContext::drawTextInRect(const char *text, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {
	
	if (!text)
		return 0;
	
	if (!font)
		font = GrApp::defaultUiFont();

	setTextMatrix(1.0, 0.0, 0.0, -1.0, 0.0, 0.0);

	CGColorRef cgTextColor = color.createCGColor(alpha);

	CFStringRef keys[] = { kCTFontAttributeName, kCTForegroundColorAttributeName };
	CFTypeRef values[] = { font->getCTFont(), cgTextColor };

	CFDictionaryRef cfStrAttr =
		CFDictionaryCreate(kCFAllocatorDefault,
						   (const void **)&keys,
						   (const void **)&values,
						   2, // sizeof(keys) / sizeof(keys[0]),
						   &kCFTypeDictionaryKeyCallBacks,
						   &kCFTypeDictionaryValueCallBacks);
	

	CFStringRef cfStr = CFStringCreateWithCString(NULL, text, kCFStringEncodingUTF8);
	CFAttributedStringRef cfAttrStr = CFAttributedStringCreate(kCFAllocatorDefault, cfStr, cfStrAttr);
		
	CTLineRef line = CTLineCreateWithAttributedString(cfAttrStr);

	CGFloat ascent, descent, leading;
	r64_t textWidth = CTLineGetTypographicBounds(line, &ascent, &descent, &leading);
	r64_t textX, textY;
	
	
	// Horizontal alignment
	
	switch (alignment) {
		case GrAlignment::Center:
		case GrAlignment::Top:
		case GrAlignment::Bottom:
			textX = rect.mX + rect.mWidth / 2 - textWidth / 2;
			break;
			
		case GrAlignment::Right:
		case GrAlignment::TopRight:
		case GrAlignment::BottomRight:
			textX = rect.mX + rect.mWidth - textWidth;
			break;
			
		default:
			textX = rect.mX;
			break;
	}
	

	// Vertical alignment
	
	switch (alignment) {
		case GrAlignment::Center:
		case GrAlignment::Left:
		case GrAlignment::Right:
			if (mFlipped)
				textY = rect.mY + rect.mHeight / 2 + (ascent - descent) / 2;
			else
				textY = rect.mY + rect.mHeight / 2 - (ascent - descent) / 2;
			break;

		case GrAlignment::BottomLeft:
		case GrAlignment::Bottom:
		case GrAlignment::BottomRight:
			if (mFlipped)
				textY = rect.mY + rect.mHeight - descent;
			else
				textY = rect.mY + descent;
			break;
			
		default:
			if (mFlipped)
				textY = rect.mY + ascent;
			else
				textY = rect.mY + rect.mHeight - ascent;
			break;
	}
	
	CGContextSetTextPosition(mCGContext, textX, textY);
	CTLineDraw(line, mCGContext);
	
	CGRect lineBounds = CTLineGetImageBounds(line, mCGContext);
	
	CFRelease(cfStr);
	CFRelease(cfStrAttr);
	CFRelease(cfAttrStr);
	CFRelease(line);
	CGColorRelease(cgTextColor);

	return lineBounds.size.width;
}



r64_t GrGraphicContext::drawTextIntInRect(i32_t value, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha) const noexcept {
	
	char buffer[100];
	snprintf(buffer, 100, "%d", value);
	return drawTextInRect(buffer, rect, alignment, font, color, alpha);
}



void GrGraphicContext::drawDebugText(const char *text, GrVec2d &pos, i32_t spacing) noexcept {
	
	if (text) {

		GrRectd textRect = textBounds(text, GrApp::defaultUiFont());
		textRect.mX = pos.mX;
		textRect.mY = pos.mY;
		textRect.mWidth += 10;
		textRect.mHeight = std::round(textRect.mHeight * 1.4f);
		
		setFillColor(1, 0.8f);
		fillRect(textRect);
		
		textRect.insetLeft(5);
		drawTextInRect(text, textRect, GrAlignment::Left, GrApp::defaultUiFont(), GrRGB());

		pos.mY += textRect.mHeight + spacing;
	}
}



void GrGraphicContext::drawDebugInt32(const char *label, i32_t value, GrVec2d &pos, i32_t spacing) noexcept {
	
	if (label) {
		char buffer[256];
		snprintf(buffer, 256, "%s: %d", label, value);
		drawDebugText(buffer, pos, spacing);
	}
}



void GrGraphicContext::drawDebugReal32(const char *label, r32_t value, GrVec2d &pos, i32_t spacing) noexcept {

	if (label) {
		char buffer[256];
		snprintf(buffer, 256, "%s: %f", label, value);
		drawDebugText(buffer, pos, spacing);
	}
}



void GrGraphicContext::addTextPath(const char *text, const GrFont *font) const noexcept {
	
	if (!text)
		return;

	if (!font)
		font = GrApp::defaultUiFont();

	NSString *nsString = [NSString stringWithUTF8String:text];
	i32_t length = (i32_t)nsString.length;
	if (length < 1)
		return;
	
	unichar chars[length];
	CGGlyph glyphs[length];
	CGPoint positions[length];
	CGSize advances[length];
//	GrRectd textBounds = getTextBounds(text, font);

	CGRect textRect = CGRectMake(0, 0, 1000, 1000);

	[nsString getCharacters:chars range:NSMakeRange(0, length)];
	CTFontRef ctFont = font->getCTFont();

	CTFontGetGlyphsForCharacters(ctFont, chars, glyphs, length);
	CTFontGetAdvancesForGlyphs(ctFont, kCTFontOrientationDefault, glyphs, advances, length);

	CGPoint position = CGPointMake(0, 0);
	for (i32_t i = 0; i < length; i++) {
		positions[i] = CGPointMake(position.x, position.y);
		CGSize advance = advances[i];
		position.x += advance.width;
		position.y += advance.height;
	}
	
	CGRect boundingBox = CTFontGetBoundingRectsForGlyphs(ctFont, kCTFontOrientationDefault, glyphs, NULL, length);
/*	for (i32_t i = 0; i < length; i++) {    TODO:!!!!
		positions[i].x -= width / 2;
		positions[i].y += boundingBox.size.height / 2;
	}
*/

	CGContextTranslateCTM(mCGContext, 0.0, textRect.origin.y);
	CGContextTranslateCTM(mCGContext, 0.0, boundingBox.size.height);
	CGContextScaleCTM(mCGContext, 1.0, -1.0);
	CGContextTranslateCTM(mCGContext, 0.0, -textRect.origin.y);


	for (i32_t i = 0; i < length; i++) {
		CGPoint position = positions[i];
		CGAffineTransform tt = CGAffineTransformMakeTranslation(position.x, position.y);
		CGPathRef path = CTFontCreatePathForGlyph(ctFont, glyphs[i], &tt);
		CGContextAddPath(mCGContext, path);
		CGPathRelease(path);
	}
}



/*
 *	Clip
 *
 ********************************************************************************/



void GrGraphicContext::clipRect(const GrRectd &rect) noexcept {
	
	CGContextClipToRect(mCGContext, rect.cgRect());
}



void GrGraphicContext::clipOval(const GrRectd &rect) noexcept {
	
	addOvalPath(rect);
	clipPath();
}



void GrGraphicContext::clipCircle(r64_t x, r64_t y, r64_t radius) noexcept {
	
	addCirclePath(x, y, radius);
	clipPath();
}



void GrGraphicContext::clipCircle(const GrVec2d &center, r64_t radius) noexcept {
	
	addCirclePath(center, radius);
	clipPath();
}



GrRectd GrGraphicContext::clipBounds() noexcept {
	
	return GrRectd(CGContextGetClipBoundingBox(mCGContext));
}



/*
 *	Transformation
 *
 ********************************************************************************/



void GrGraphicContext::affineTransform(const GrMat3d &matrix) noexcept {

	CGAffineTransform m;
	const r64_t *p = matrix.immutableDataPtr();
		
	m.a = p[0];
	m.b = p[1];
	m.c = p[3];
	m.d = p[4];
	m.tx = p[6];
	m.ty = p[7];
		
	CGContextConcatCTM(mCGContext, m);
}



/*
 *
 *
 ********************************************************************************/



void GrGraphicContext::drawHorizontalKeyboard(i16_t lowPitch, i16_t highPitch, i16_t markedPitch, r64_t beginFreq, r64_t endFreq, r64_t minX, r64_t maxX, r64_t y0, r64_t y1, const GrRGB &lightColor, const GrRGB &darkColor, const GrRGB &bgColor, const GrRGB &markColor, r32_t alpha) noexcept {
	
	
    lowPitch = Gr::clampInt16(lowPitch, 1, 255);
    highPitch = Gr::clampInt16(highPitch, lowPitch, 255);
	
	save();
	setDrawColor(0, 0.06f);
	
	for (i32_t i = lowPitch; i <= highPitch; i++) {
		
		r64_t freq = GrAudio::freqFromPitch(i);
		r64_t lowFreq = GrAudio::shiftetFreqByCent(freq, -50.0);
		r64_t highFreq = GrAudio::shiftetFreqByCent(freq, 50.0);
		r64_t x0 = Gr::freqToPos(lowFreq, beginFreq, endFreq, minX, maxX);
		r64_t x1 = Gr::freqToPos(highFreq, beginFreq, endFreq, minX, maxX);
		r64_t w = x1 - x0;
		
		if (i == markedPitch)
			setFillColor(markColor,  alpha + (1.0f - alpha) / 3);
		else if (GrAudio::pitchIsBlackKey(i))
			setFillColor(darkColor, alpha);
		else
			setFillColor(lightColor, alpha);
		fillRect(x0, y0, w, y1 - y0);
				
		setFillColor(bgColor);
		fillRect(x0 - w / 24, y0, w / 12, y1 - y0);
	}

	restore();
}



