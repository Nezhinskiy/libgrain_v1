//
//  GrPosRect.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief Positioning Rectangle class.
 *
 *  The `GrPosRect` class is designed for generating arrangements of rectangles. It provides
 *  methods to handle padding, spacing, and justification, making it convenient to create
 *  organized layouts of rectangles.
 *
 *  This class is especially useful in scenarios where you need to arrange multiple rectangles
 *  with specific spacing and alignment requirements.
 */

#ifndef __GrPosRect_h__
#define __GrPosRect_h__


#include "Gr.h"
#include "GrColor.h"
#include "GrVec2.h"
#include "GrRect.h"



class GrPosRect : public GrRectd {
	
public:
	r64_t mStartX = 0.0;
	r64_t mStartY = 0.0;
	r64_t mXSpacing = 2.0;
	r64_t mYSpacing = 2.0;
	
	enum class MoveMode {
		None = 0,
		Right,
		RightResetY,
		Down,
		DownResetX,
		DownResetXRestart
	};

	
public:
	GrPosRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {
		set(x, y, width, height);
	}

	
	GrPosRect& operator = (const GrRect &v);
	
	
	virtual void set(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void set(const GrRectd &rect) noexcept { set(rect.mX, rect.mY, rect.mWidth, rect.mHeight); }

	void setStart() noexcept { mStartX = mX; mStartY = mY; }
	void setSpacing(r64_t spacing) noexcept { mXSpacing = mYSpacing = spacing; }
	void setSpacing(r64_t xSpacing, r64_t ySpacing) noexcept { mXSpacing = xSpacing; mYSpacing = ySpacing; }
	void setXSpacing(r64_t spacing) noexcept { mXSpacing = spacing; }
	void setYSpacing(r64_t spacing) noexcept { mYSpacing = spacing; }

	void reset() noexcept { mX = mStartX; mY = mStartY; }
	void resetX() noexcept { mX = mStartX; }
	void resetY() noexcept { mY = mStartY; }

	void up(i32_t n = 1) noexcept { mY -= (mHeight + mYSpacing) * n; }
	void down(i32_t n = 1) noexcept { mY += (mHeight + mYSpacing) * n; }
	void left(i32_t n = 1) noexcept { mX -= (mWidth + mXSpacing) * n; }
	void right(i32_t n = 1) noexcept { mX += (mWidth + mXSpacing) * n; }
	void downResetX(i32_t n = 1) noexcept { down(n); resetX(); }
	void rightResetY(i32_t n = 1) noexcept { right(n); resetY(); }
	void rightAutoBreak(r64_t rightBound, i32_t n = 1) noexcept;
	
	void move(MoveMode mode, i32_t colums = 1, i32_t rows = 1) noexcept;
	
	r64_t columnXAtIndex(i32_t columnIndex) const noexcept { return mStartX + columnIndex * (mWidth + mXSpacing); }
	r64_t rowYAtIndex(i32_t rowIndex) const noexcept { return mStartY + rowIndex * (mHeight + mYSpacing); }

	r64_t columnsWidth(i32_t columns) const noexcept { return mWidth * columns + mXSpacing * (columns - 1); }
	r64_t rowsHeight(i32_t rows) const noexcept { return mHeight * rows + mYSpacing * (rows - 1); }

	GrRectd centeredRect(r64_t width, r64_t height, i32_t rows = 1, i32_t columns = 1) const noexcept;
	GrRectd centeredRectWithMargin(r64_t marginTop, r64_t marginRight, r64_t marginBottom, r64_t marginLeft, i32_t rows = 1, i32_t columns = 1) const noexcept;
	GrRectd horizontalCenteredRect(r64_t width, i32_t rows = 1, i32_t columns = 1) const noexcept;
	GrRectd verticalCenteredRect(r64_t height, i32_t rows = 1, i32_t columns = 1) const noexcept;
	GrRectd columnSpannedRect(i32_t columns) const noexcept;
	GrRectd spannedRect(i32_t rows, i32_t columns) const noexcept;
};



#endif  /* __GrPosRect_h__ */
