//
//  GrMusicSection.h
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#ifndef __GrMusicSection_h__
#define __GrMusicSection_h__

#include "GrMusicItem.h"
#include "GrRect.h"



/**
 *  @brief A Section in a Music Score.
 *
 *  Each section can have its own time signature and tempo information.
 */
class GrMusicSection {

protected:
	i32_t mPos = 0;			//!< Start position in score.
	i32_t mLength = 0;		//!< Section length.

    i32_t mBarCount = 0;    //!< Number of bars
	i16_t mBeatCount = 0;   //!< Number of beats in a bar, ie. 4 in a 4/4 time signature
	i16_t mBeatType = 2;    //!< Beat note type, possible values are 2, 4, 8, 16, 32 and 64

	bool mVisibility = false;
	bool mSelected = false;
	GrRectd mViewRect;


public:
	GrMusicSection(i32_t barCount, i16_t beatCount, i16_t beatType) noexcept;
	virtual ~GrMusicSection() noexcept {}
	
	i32_t pos() const noexcept { return mPos; }
	i32_t endPos() const noexcept { return mPos + mLength; }
	void setPos(i32_t pos) noexcept { mPos = pos; }
	i32_t length() const noexcept { return mLength; }
	
	i32_t barCount() const noexcept { return mBarCount; }
	i16_t beatCount() const noexcept { return mBeatCount; }
	i16_t beatType() const noexcept { return mBeatType; }
		
	void setVisibility(bool visibility) { mVisibility = visibility; }
	bool isVisible() const noexcept { return mVisibility; }
	bool isSelected() const noexcept { return mSelected; }
	
	void select() noexcept { mSelected = true; }
	void deselect() noexcept { mSelected = false; }

    void setViewRect(const GrRectd &rect) noexcept { mViewRect = rect; }
    GrRectd viewRect() const noexcept { return mViewRect; }
    r32_t viewRectX() const noexcept { return mViewRect.mX; }

	bool hit(const GrVec2d &pos) noexcept { return mVisibility ? mViewRect.hit(pos) : false; }
	bool hit(r32_t x) noexcept { return mVisibility ? x >= mViewRect.mX && x < mViewRect.x2() : false; }
};



#endif  /* __GrMusicSection_h__ */
