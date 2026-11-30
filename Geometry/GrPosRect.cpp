//
//  GrPosRect.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrPosRect.h"



GrPosRect& GrPosRect::operator = (const GrRectd &v) {
	
	mStartX = mStartY = 0.0f;
	mXSpacing = mYSpacing = 2.0f;

	mX = v.mX;
	mY = v.mY;
	mWidth = v.mWidth;
	mHeight = v.mHeight;
	
	return *this;
}



void GrPosRect::set(r64_t x, r64_t y, r64_t width, r64_t height) noexcept {

	mStartX = mX = x;
	mStartY = mY = y;
	mWidth = width;
	mHeight = height;
}



void GrPosRect::rightAutoBreak(r64_t rightBound, i32_t n) noexcept {

	mX += (mWidth + mXSpacing) * n;
	if (mX > rightBound)
		downResetX();
}



void GrPosRect::move(MoveMode mode, i32_t colums, i32_t rows) noexcept {
	
	switch (mode) {
		case MoveMode::Right: right(colums); break;
		case MoveMode::RightResetY: rightResetY(colums); break;
		case MoveMode::Down: down(rows); break;
		case MoveMode::DownResetX: downResetX(rows); break;
		case MoveMode::DownResetXRestart: downResetX(rows); setStart(); break;

		default:
			break;
	}
}



GrRectd GrPosRect::centeredRect(r64_t width, r64_t height, i32_t rows, i32_t columns) const noexcept {

	if (width < 1)
		width = columnsWidth(columns);
	
	if (height < 1)
		height = rowsHeight(rows);
	
	GrRectd r = spannedRect(rows, columns);
	return GrRectd(mX + (r.mWidth - width) / 2.0f, mY + (r.mHeight - height) / 2.0f, width, height);
}



GrRectd GrPosRect::centeredRectWithMargin(r64_t marginTop, r64_t marginRight, r64_t marginBottom, r64_t marginLeft, i32_t rows, i32_t columns) const noexcept {

	GrRectd r = spannedRect(rows, columns);
	return GrRectd(mX + marginLeft, mY + marginTop, r.mWidth - marginLeft - marginRight, r.mHeight - marginTop + marginBottom);
}



GrRectd GrPosRect::horizontalCenteredRect(r64_t width, i32_t rows, i32_t columns) const noexcept {

	GrRectd r = spannedRect(rows, columns);
	return GrRectd(mX + (r.mWidth - width) / 2.0f, mY, width, r.mHeight);
}



GrRectd GrPosRect::verticalCenteredRect(r64_t height, i32_t rows, i32_t columns) const noexcept {

	GrRectd r = spannedRect(rows, columns);
	return GrRectd(mX, mY + (r.mHeight - height) / 2.0f, r.mWidth, height);
}



GrRectd GrPosRect::columnSpannedRect(i32_t columns) const noexcept {
	
	return GrRectd(mX, mY, mWidth * columns + mXSpacing * (columns - 1), mHeight);
}



GrRectd GrPosRect::spannedRect(i32_t rows, i32_t columns) const noexcept {

	return GrRectd(mX, mY, mWidth * columns + mXSpacing * (columns - 1), mHeight * rows + mYSpacing * (rows - 1));
}
