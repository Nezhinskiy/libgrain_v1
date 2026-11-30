//
//  GrRect.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrRect_h__
#define __GrRect_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrBorder.h"
#include "GrFix.h"



/**
 *  @brief Rectangle.
 *
 *  The `GrRect` class represents a two-dimensional rectangle.
 *  It is defined by its position (x and y), width, and height. The class provides essential
 *  functionalities for working with rectangular areas, including calculating area, checking
 *  for intersections with other rectangles, and more.
 *
 *  This templated class supports various data types and can be used for different numerical representations.
 *  Predefined specialized versions include datatypes i32_t, i64_t, r32_t, and r64_t, named as GrRecti, GrRectl, GrRectf, and GrRectd respectively.
 *
 *  @note This class is often used in graphics applications to represent regions on a screen
 *  or within an image.
 */
template <class T> class GrRect {
    
public:
    T mX = 0;
    T mY = 0;
    T mWidth = 1;
    T mHeight = 1;
    
public:
    GrRect() noexcept {}
    GrRect(T size) noexcept : mWidth(size), mHeight(size) {}
    GrRect(T width, T height) noexcept : mWidth(width), mHeight(height) {}
    GrRect(T x, T y, T width, T height) noexcept : mX(x), mY(y), mWidth(width), mHeight(height) {}
    GrRect(const GrRect<i32_t> &r) noexcept { mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; }
    GrRect(const GrRect<i64_t> &r) noexcept { mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; }
    GrRect(const GrRect<r32_t> &r) noexcept { mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; }
    GrRect(const GrRect<r64_t> &r) noexcept { mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; }
    GrRect(const GrRect &r, T insetSize) noexcept { *this = r; inset(insetSize); }
    GrRect(const CGRect &r) noexcept { mX = r.origin.x; mY = r.origin.y; mWidth = r.size.width; mHeight = r.size.height; }
    
    virtual const char *className() const noexcept { return "GrRect"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) { fprintf(stream, "GrRecti: %d, %d - %d x %d\n", mX, mY, mWidth, mHeight); }
        else if (std::is_same<T, i64_t>::value) { fprintf(stream, "GrRectl: %ld, %ld - %ld x %ld\n", mX, mY, mWidth, mHeight); }
        else if (std::is_same<T, r32_t>::value) { fprintf(stream, "GrRectf: %f, %f - %f x %f\n", mX, mY, mWidth, mHeight); }
        else if (std::is_same<T, r64_t>::value) { fprintf(stream, "GrRectd: %f, %f - %f x %f\n", mX, mY, mWidth, mHeight); }
        else { fprintf(stream, "GrRect of type: %s\n", typeid(T).name()); }
    }
    
    
    // Operator overloading
    
    GrRect& operator = (const GrRect<i32_t> &r) {
        mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; return *this;
    }
    
    GrRect& operator = (const GrRect<i64_t> &r) {
        mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; return *this;
    }
    
    GrRect& operator = (const GrRect<r32_t> &r) {
        mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; return *this;
    }
    
    GrRect& operator = (const GrRect<r64_t> &r) {
        mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; return *this;
    }
    
    GrRect& operator = (const CGRect &r) {
        mX = r.origin.x; mY = r.origin.y; mWidth = r.size.width; mHeight = r.size.height; return *this;
    }
    
    
    
    bool operator == (const GrRect &r) const {
        return mX == r.mX && mY == r.mY && mWidth == r.mWidth && mHeight == r.mHeight;
    }
    
    bool operator != (const GrRect &r) const {
        return mX != r.mX || mY != r.mY || mWidth != r.mWidth || mHeight != r.mHeight;
    }
    
    GrRect operator + (const GrVec2<T> &v) const { return GrRect(mX + v.mX, mY + v.mY, mWidth, mHeight); }
    GrRect operator - (const GrVec2<T> &v) const { return GrRect(mX - v.mX, mY - v.mY, mWidth, mHeight); }
    GrRect operator * (const GrVec2<T> &v) const { return GrRect(mX * v.mX, mY * v.mY, mWidth, mHeight); }
    
    GrRect& operator += (const GrVec2<T> &v) { mX += v.mX; mY += v.mY; return *this; }
    GrRect& operator -= (const GrVec2<T> &v) { mX -= v.mX; mY -= v.mY; return *this; }
    GrRect& operator *= (const GrVec2<T> &v) { mX *= v.mX; mY *= v.mY; return *this; }
    
    GrRect& operator += (const GrRect<T> &r) {
        GrRect<T> result;
        T minX = mX < r.mX ? mX : r.mX;
        T minY = mY < r.mY ? mY : r.mY;
        T maxX = x2() > r.x2() ? x2() : r.x2();
        T maxY = y2() > r.y2() ? y2() : r.y2();
        mX = minX; mY = minY; mWidth = maxX - minX; mHeight = maxY - minY;
        return *this;
    }

    
    // Get
    
    T x() const noexcept { return mX; }
    T y() const noexcept { return mY; }
    T x2() const noexcept { return mX + mWidth; }
    T y2() const noexcept { return mY + mHeight; }
    T mapX(r64_t t) const noexcept { return mX + mWidth * t; }
    T mapY(r64_t t) const noexcept { return mY + mHeight * t; }
    T width() const noexcept { return mWidth; }
    T height() const noexcept { return mHeight; }
    T shortSide() const noexcept { return mWidth < mHeight ? mWidth : mHeight; }
    T longSide() const noexcept { return mWidth > mHeight ? mWidth : mHeight; }

    bool usable() const noexcept { return mWidth > 0 && mHeight > 0; }
    bool isHorizontal() const noexcept { return mWidth > mHeight; }
    bool isVertical() const noexcept { return mHeight > mWidth; }
    
    T centerX() const noexcept { return mX + mWidth / 2; }
    T centerY() const noexcept { return mY + mHeight / 2; }
    GrVec2<T> center() const noexcept { return GrVec2<T>(mX + mWidth / 2, mY + mHeight / 2); }
    GrVec2<T> sizeCenter() const noexcept { return GrVec2<T>(mWidth / 2, mHeight / 2); }
    T radius() const noexcept { return shortSide() / 2; }
    T circumcircleRadius() { return std::sqrt(mWidth * mWidth + mHeight * mHeight) / 2; }

    GrVec2<T> randomPos() const noexcept { return GrVec2<T>(mX + Gr::random(mWidth), mY + Gr::random(mHeight)); }
    GrRect<T> randomRect(T minWidth, T maxWidth, T minHeight, T maxHeight) const noexcept {
        T w = Gr::random(minWidth, maxWidth);
        T h = Gr::random(minHeight, maxHeight);
        T x = Gr::random(mWidth - w);
        T y = Gr::random(mHeight - h);
        return GrRect<T>(x, y, w, h);
    }

    GrRect centeredSquare() const noexcept {
        GrRect result;
        T length = shortSide();
        if (mWidth > mHeight) {
            result.mX = centerX() - length / 2;
            result.mY = mY;
        }
        else {
            result.mX = mX;
            result.mY = centerY() - length / 2;
        }
        result.mWidth = result.mHeight = length;
        return result;
    }
    
    GrRect paddedRect(T top, T right, T bottom, T left) const noexcept {
        return GrRect(mX + left, mY + right, mWidth - left - right, mHeight - top - bottom);
    }
    
    GrVec2<T> alignedPos(GrAlignment alignment) const noexcept {
        GrVec2<T> pos;
        
        switch (alignment) {
                
            case GrAlignment::TopLeft:
                pos.mX = mX;
                pos.mY = mY;
                break;
                
            case GrAlignment::Left:
                pos.mX = mX;
                pos.mY = mY + mHeight / 2;
                break;
                
            case GrAlignment::BottomLeft:
                pos.mX = mX;
                pos.mY = mY + mHeight;
                break;
                
            case GrAlignment::Top:
                pos.mX = mX + mWidth / 2;
                pos.mY = mY;
                break;
                
            case GrAlignment::Center:
                pos.mX = mX + mWidth / 2;
                pos.mY = mY + mHeight / 2;
                break;
                
            case GrAlignment::Bottom:
                pos.mX = mX + mWidth / 2;
                pos.mY = mY + mHeight;
                break;
                
            case GrAlignment::TopRight:
                pos.mX = mX + mWidth;
                pos.mY = mY;
                break;
                
            case GrAlignment::Right:
                pos.mX = mX + mWidth;
                pos.mY = mY + mHeight / 2;
                break;
                
            case GrAlignment::BottomRight:
                pos.mX = mX + mWidth;
                pos.mY = mY + mHeight;
                break;
                
            default:
                pos.mX = mX;
                pos.mY = mY;
                break;
        }
        
        return pos;
    }
    
    GrRect cellRect(i32_t columnCount, i32_t rowCount, T columnSpacing, T rowSpacing, i32_t columnIndex, i32_t rowIndex, i32_t columnSpan = 1, i32_t rowSpan = 1, bool roundFlag = false) const noexcept {
        
        GrRect<T> rect;
        
        GR_CLAMP_MIN(columnCount, 1);
        GR_CLAMP_MIN(rowCount, 1);
        GR_CLAMP_MIN(columnSpan, 1);
        GR_CLAMP_MIN(rowSpan, 1);
        
        T totalColumnsWidth = mWidth - columnSpacing * (columnCount - 1);
        T totalRowsHeight = mHeight - rowSpacing * (rowCount - 1);
        T columnWidth = totalColumnsWidth / columnCount;
        T rowHeight = totalRowsHeight / rowCount;
        
        rect.mX = mX + (columnWidth + columnSpacing) * columnIndex;
        rect.mY = mY + (rowHeight + rowSpacing) * rowIndex;
        rect.mWidth = columnSpacing * (columnSpan - 1) + columnWidth * columnSpan;
        rect.mHeight = rowSpacing * (rowSpan - 1) + rowHeight * rowSpan;
        
        if (roundFlag)
            rect.roundValues();
        
        return rect;
    }
    
    void points(GrVec2<T> *outPoints) const noexcept {
        if (outPoints) {
            outPoints[0].set(mX, mY);
            outPoints[1].set(mX + mWidth, mY);
            outPoints[2].set(mX + mWidth, mY + mHeight);
            outPoints[3].set(mX, mY + mHeight);
        }
    }
    
    void glVertices(T *vertices) const noexcept {
        if (vertices) {
            vertices[0] = vertices[6] = mX;
            vertices[1] = vertices[3] = mY;
            vertices[2] = vertices[4] = mX + mWidth;
            vertices[5] = vertices[7] = mY + mHeight;
        }
    }
    
    NSRect nsRect() const noexcept {
        r64_t rx = mWidth < 0 ? mX + mWidth : mX;
        r64_t ry = mHeight < 0 ? mY + mHeight : mY;
        return NSMakeRect(rx, ry, std::fabs(mWidth), std::fabs(mHeight));
    }
    
    CGRect cgRect() const noexcept {
        r64_t rx = mWidth < 0 ? mX + mWidth : mX;
        r64_t ry = mHeight < 0 ? mY + mHeight : mY;
        return CGRectMake(rx, ry, std::fabs(mWidth), std::fabs(mHeight));
    }
    
    GrRect intersection(const GrRect &rect) const noexcept {
        GrRect result = *this;
        result.intersect(rect);
        return result;
    }
    
    GrRect edgeAlignedRect(GrAlignment aligment, T top, T right, T bottom, T left) const noexcept {
        
        GrRect result;
        i32_t h = 0;
        i32_t v = 0;
        
        switch (aligment) {
            case GrAlignment::Left: h = -1; break;
            case GrAlignment::Right: h = 1; break;
            case GrAlignment::Top: v = -1; break;
            case GrAlignment::Bottom: v = 1; break;
            case GrAlignment::TopLeft: h = -1; v = -1; break;
            case GrAlignment::TopRight: h = 1; v = -1; break;
            case GrAlignment::BottomLeft: h = -1; v = 1; break;
            case GrAlignment::BottomRight: h = 1; v = 1; break;
            default: break;
        }
        
        switch (h) {
            case -1: result.mX = left; result.mWidth = right - left; break;
            case 0: result.mX = left; result.mWidth = mWidth - left - right; break;
            case 1: result.mX = mWidth - right; result.mWidth = right - left; break;
        }
        
        switch (v) {
            case -1: result.mY = top; result.mHeight = bottom - top; break;
            case 0: result.mY = top; result.mHeight = mHeight - top - bottom; break;
            case 1: result.mY = mHeight - bottom; result.mHeight = bottom - top; break;
        }
        
        if (result.mWidth < 0) result.mWidth = 0;
        if (result.mHeight < 0) result.mHeight = 0;
        
        return result;
    }
    
    
    GrRect insideRect(T padding, T aspectRatio) const noexcept {

        GrRect rect;

        rect.mX = padding;
        rect.mWidth = mWidth - padding * 2;
        rect.mHeight = rect.mWidth * aspectRatio;
        rect.mY = -(rect.mHeight - mHeight) / 2;

        if (rect.mY < padding && aspectRatio != 0) {
            rect.mY = padding;
            rect.mHeight = mHeight - padding * 2;
            rect.mWidth = rect.mHeight / aspectRatio;
            rect.mX = -(rect.mWidth - mWidth) / 2;
        }
        
        return rect;
    }
    
    // Set
    
    void zero() noexcept { mX = mY = mWidth = mHeight = 0; }
    
    void set(T x, T y, T width, T height) noexcept { mX = x; mY = y; mWidth = width; mHeight = height; }
    void set(T x, T y, T size) noexcept { mX = x; mY = y; mWidth = mHeight = size;}
    void set(const GrRect &r) noexcept { mX = r.mX; mY = r.mY; mWidth = r.mWidth; mHeight = r.mHeight; }
    void set(T width, T height) noexcept { mX = mY = 0; mWidth = width; mHeight = height; }
    
    void set(const GrVec2<T> &center, T radius) noexcept {
        mX = center.mX - radius;
        mY = center.mY - radius;
        mWidth = mHeight = radius * 2;
    }
    
    void setWidth(T width) noexcept { mWidth = width; }
    void setWidthFromCenter(T width) noexcept { mX += (mWidth - width) * 0.5; mWidth = width; }
    void setWidthFromMax(T width) noexcept { mX += mWidth - width; mWidth = width; }
    
    void setHeight(T height) noexcept { mHeight = height; }
    void setHeightFromCenter(T height) noexcept { mY += (mHeight - height) * 0.5; mHeight = height; }
    void setHeightFromMax(T height) noexcept { mY += mHeight - height; mHeight = height; }
    
    void setPos(const GrVec2<T> &pos) noexcept { mX = pos.mX; mY = pos.mY; }
    void setPos(T x, T y) noexcept { mX = x; mY = y; }
    void setPos2(const GrVec2<T> &pos) { mWidth = pos.mX - mX; mHeight = pos.mY - mY; }
    void setPos2(T x, T y) noexcept { mWidth = x - mX; mHeight = y - mY; }
    
    void setSize(T size) noexcept { mWidth = size; mHeight = size; }
    void setSize(T width, T height) noexcept { mWidth = width; mHeight = height; }
    void setSizeFromCenter(T width, T height) noexcept { setWidthFromCenter(width); setHeightFromCenter(height); }
    
    
    // Modify
    
    void moveLeft() noexcept { mX -= mWidth; }
    void moveRight() noexcept { mX += mWidth; }
    void moveUp() noexcept { mY -= mHeight; }
    void moveDown() noexcept { mY += mHeight; }
    
    void inset(T size) noexcept {
        mX += size;
        mY += size;
        mWidth -= size * 2;
        mHeight -= size * 2;
    }
    
    void inset(T top, T right, T bottom, T left) noexcept {
        mX += left;
        mY += top;
        mWidth -= left + right;
        mHeight -= top + bottom;
    }
    
    void inset(GrBorder<T> border) noexcept {
        mX += border.mLeft;
        mY += border.mTop;
        mWidth -= border.mLeft + border.mRight;
        mHeight -= border.mTop + border.mBottom;
    }
    
    void insetLeft(T size) noexcept { mX += size; mWidth -= size; }
    void insetRight(T size) noexcept { mWidth -= size; }
    void insetTop(T size) noexcept { mY += size; mHeight -= size; }
    void insetBottom(T size) noexcept { mHeight -= size; }

    void insetFromCenter(T xSize, T ySize) noexcept {
        mX += xSize; mWidth -= xSize * 2;
        mY += ySize; mHeight -= ySize * 2;
    }

    void insetHorizontalFromCenter(T size) noexcept { mX += size; mWidth -= size * 2; }
    void insetVerticalFromCenter(T size) noexcept { mY += size; mHeight -= size * 2; }
    
    void expand(T size) noexcept {
        mX -= size;
        mY -= size;
        mWidth += size * 2;
        mHeight += size * 2;
        
    }
    
    void expandToFit(const GrRect &rect) noexcept {
        if (rect.x2() > mWidth)
            mWidth = rect.x2();
        if (rect.y2() > mHeight)
            mHeight = rect.y2();
    }
    
    void addWidthFromMax(T width) noexcept {
        T newWidth = mWidth + width;
        mX += mWidth - newWidth;
        mWidth = newWidth;
    }
    
    void addHeightFromMax(T height) noexcept {
        T newHeight = mHeight + height;
        mY += mHeight - newHeight;
        mHeight = newHeight;
    }
    
    void roundValues() noexcept {
        mX = std::round(mX);
        mY = std::round(mY);
        mWidth = std::round(mWidth);
        mHeight = std::round(mHeight);
    }
    
    void translateX(T tx) noexcept { mX += tx; }
    void translateY(T ty) noexcept { mY += ty; }
    void translate(T tx, T ty) noexcept { mX += tx; mY += ty; }
    void translate(GrVec2<T> t) noexcept { mX += t.mX; mY += t.mY; }
    
    void flipVertical() noexcept { mY = -mY - mHeight; }
    
    void scale(T scale) noexcept { mWidth *= scale; mHeight *= scale; }
    void scaleWidth(T scale) noexcept { mWidth *= scale; }
    void scaleHeight(T scale) noexcept { mHeight *= scale; }
    
    void scaleCentered(T scale) noexcept {
        r64_t newWidth = mWidth * scale;
        r64_t newHeight = mHeight * scale;
        mX -= (newWidth - mWidth) / 2;
        mY -= (newHeight - mHeight) / 2;
        mWidth = newWidth;
        mHeight = newHeight;
    }
    
    void alignInRect(const GrRect &rect, GrAlignment alignment) noexcept {
        
        switch (alignment) {
            case GrAlignment::Left:
            case GrAlignment::TopLeft:
            case GrAlignment::BottomLeft:
                mX = rect.mX;
                break;
                
            case GrAlignment::Right:
            case GrAlignment::TopRight:
            case GrAlignment::BottomRight:
                mX = rect.x2() - mWidth;
                break;
                
            default:
                mX = rect.centerX() - mWidth / 2;
                break;
        }
        
        switch (alignment) {
            case GrAlignment::Top:
            case GrAlignment::TopLeft:
            case GrAlignment::TopRight:
                mY = rect.mY;
                break;
                
            case GrAlignment::Bottom:
            case GrAlignment::BottomLeft:
            case GrAlignment::BottomRight:
                mY = rect.y2() - mHeight;
                break;
                
            default:
                mY = rect.centerY() - mHeight / 2;
                break;
        }
    }
    
    void makePositiveSize() noexcept {
        if (mWidth < 0) {
            mX += mWidth;
            mWidth = -mWidth;
        }
        if (mHeight < 0) {
            mY += mHeight;
            mHeight = -mHeight;
        }
    }
    
    void avoidNegativeSize() noexcept { if (mWidth < 0) mWidth = 0; if (mHeight < 0) mHeight = 0; }
    
    
    //
    
    bool hit(const GrVec2<T> &pos) const noexcept {
        return (pos.mX >= mX && pos.mX < mX + mWidth && pos.mY >= mY && pos.mY < mY + mHeight);
    }
    
    bool hit(const GrRect &rect) const noexcept {
        
        T ax0 = mX;
        T ay0 = mY;
        T ax1 = mX + mWidth;
        T ay1 = mY + mHeight;
        
        if (ax1 < ax0) {
            T temp = ax0; ax0 = ax1; ax1 = temp;
        }
        if (ay1 < ay0) {
            T temp = ay0; ay0 = ay1; ay1 = temp;
        }
        
        T bx0 = rect.mX;
        T by0 = rect.mY;
        T bx1 = rect.mX + rect.mWidth;
        T by1 = rect.mY + rect.mHeight;
        
        if (bx1 < bx0) {
            T temp = bx0; bx0 = bx1; bx1 = temp;
        }
        if (by1 < by0) {
            T temp = by0; by0 = by1; by1 = temp;
        }
        
        return (((ax1 >= bx0) && (ax0 <= bx1)) && ((ay1 >= by0) && (ay0 <= by1)));
    }
    
    bool hitCircle(const GrVec2<T> &center, T radius) const noexcept {
        
        // Find the closest point to the circle within the rectangle
        T closestX = GR_IN_RANGE(center.mX, mX, x2());
        T closestY = GR_IN_RANGE(center.mY, mY, y2());
        
        // Calculate the distance between the circle's center and this closest point
        T distanceX = center.mX - closestX;
        T distanceY = center.mY - closestY;
        
        // If the distance is less than the circle's radius, an intersection occurs
        T distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);
        
        return distanceSquared < (radius * radius);
    }
    
    bool intersect(const GrRect &rect) noexcept {
        
        T x2 = this->x2();
        T y2 = this->y2();
        T rx2 = rect.x2();
        T ry2 = rect.y2();
        
        if (rect.mX > mX)
            mX = rect.mX;
        if (rx2 < x2)
            x2 = rx2;
        if (rect.mY > mY)
            mY = rect.mY;
        if (ry2 < y2)
            y2 = ry2;
        
        mWidth = x2 - mX;
        mHeight = y2 - mY;
        
        return mWidth > 0 && mHeight > 0;
    }
    
    void clipVec2(GrVec2<T> &v) const noexcept {
        // Todo ... test!
        T x2 = x2(); if (v.mX < mX) v.mX = mX; else if (v.mX > x2) v.mX = x2;
        T y2 = y2(); if (v.mY < mY) v.mY = mY; else if (v.mY > y2) v.mY = y2;
    }
    
    void makeValidForArea(T width, T height) noexcept {
        // TODO: Test!!!!!
        if (mX < 0) { width += mX; mX = 0; }
        if (mY < 0) { height += mY; mY = 0; }
        if (mX >= width) width = 0;
        if (mY >= height) height = 0;
        if (mX > 0) width -= mX;
        if (mY > 0) height -= mY;
    }
};


// Standard types

typedef GrRect<i32_t> GrRecti;		// 32 bit integer
typedef GrRect<i64_t> GrRectl;		// 64 bit integer
typedef GrRect<r32_t> GrRectf;		// 32 bit floating point
typedef GrRect<r64_t> GrRectd;		// 64 bit floating point



template <class T> class GrRemapRect {
    
protected:
    T mSrcX;
    T mSrcY;
    T mSrcWidth;
    T mSrcHeight;
    T mDesX;
    T mDesY;
    T mDesWidth;
    T mDesHeight;
    T mSrcX_a;
    T mSrcY_a;

public:
    GrRemapRect() noexcept {
    }
    
    GrRemapRect(const GrRect<T> &srcRect, const GrRect<T> &desRect) noexcept {
        mSrcX = srcRect.mX;
        mSrcY = srcRect.mY;
        mSrcWidth = srcRect.mWidth;
        mSrcHeight = srcRect.mHeight;
        mDesX = desRect.mX;
        mDesY = desRect.mY;
        mDesWidth = desRect.mWidth;
        mDesHeight = desRect.mHeight;
        mSrcX_a = mSrcWidth != 0.0 ? 1.0 / mSrcWidth : 1.0;
        mSrcY_a = mSrcHeight != 0.0 ? 1.0 / mSrcHeight : 1.0;
    }

    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "GrRemapRect\n");
        fprintf(stream, "    srcRect: %f, %f - %f x %f\n", mSrcX, mSrcY, mSrcWidth, mSrcHeight);
        fprintf(stream, "    desRect: %f, %f - %f x %f\n", mDesX, mDesY, mDesWidth, mDesHeight);
        fprintf(stream, "    aspect ratio mSrcX_a: %f, mSrcY_a: %f\n", mSrcX_a, mSrcY_a);
    }

    void remapVec2(GrVec2<T>&v) const noexcept {
        v.mX = ((v.mX - mSrcX) * mSrcX_a) * mDesWidth + mDesX;
        v.mY = (1.0 - (v.mY - mSrcY) * mSrcY_a) * mDesHeight + mDesY;
    }

    void remapVec2(GrVec2<T> *v) const noexcept {
        if (v) {
            v->mX = ((v->mX - mSrcX) * mSrcX_a) * mDesWidth + mDesX;
            v->mY = (1.0 - (v->mY - mSrcY) * mSrcY_a) * mDesHeight + mDesY;
        }
    }
};


// Standard types

typedef GrRemapRect<r32_t> GrRemapRectf;        // 32 bit floating point
typedef GrRemapRect<r64_t> GrRemapRectd;        // 64 bit floating point


#endif  /* __GrRect_h__ */
