//
//  GrMusicItem.h
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#ifndef __GrMusicItem_h__
#define __GrMusicItem_h__

#include "Gr.h"
#include "GrRect.h"
#include "GrRGB.h"



class GrMusicScoreView;



/**
 *  @brief Building block in a score, placed on a track.
 *
 *  Its memory is managed by the score.
 */
class GrMusicItem  {

    
public:
	enum class Type : i16_t {
		Undefined = 0,
		Tempo,
		Part
	};

	enum {
		MAX_HANDLE_WIDTH = 8
	};
	
	enum {
		FLAG_VISIBLE = 0x1 << 0,
		FLAG_ENABLED = 0x1 << 1,
		FLAG_SELECTED = 0x1 << 2,
		FLAG_TOUCHED = 0x1 << 3,
		FLAG_HIGHLIGHTED = 0x1 << 4,
		FLAG_LOCKED = 0x1 << 5,
		FLAG_MUTED = 0x1 << 6
	};


public:
	i32_t mTrackIndex = 0;
	r64_t mPos = 0.0;		//!< Position in time, whole note = 64.
	r64_t mLength = 1.0;	//!< Length of item in time, whole note = 64.
	GrRGB mColor;           //!< Color, if one component is less than 0, global color will be used.

	GrRectd mViewRect;		//!< Rect in view.
	GrRectd mVisibleRect;	//!< Visible part of the rect.

	u32_t mFlags = FLAG_VISIBLE | FLAG_ENABLED;

	r64_t mRememberedPos = 0.0;		    //!< Used for dragging.
    i32_t mRememberedTrackIndex = 0;    //!< Used for dragging.


public:
	GrMusicItem(i32_t trackIndex, r64_t pos, r64_t length) noexcept;
	virtual ~GrMusicItem() noexcept;


	// Get
	
	virtual Type getType() const noexcept { return Type::Undefined; }
	r64_t getPos() const noexcept { return mPos; }
	r64_t getLength() const noexcept { return mLength; }
	r64_t getRememberedPos() const noexcept { return mRememberedPos; }
	i32_t getTrackIndex() const noexcept { return mTrackIndex; }

	bool isTempo() const noexcept { return getType() == Type::Tempo; }
	bool isPart() const noexcept { return getType() == Type::Part; }
	bool isDarkColor() const noexcept { return mColor.isDark(); }
	bool draws() const noexcept { return (mFlags & FLAG_VISIBLE) && mViewRect.mWidth > 1; }
	bool isHitable() const noexcept { return draws() && isEnabled(); }
	

	bool isVisible() const noexcept { return mFlags & FLAG_VISIBLE; }
	bool isEnabled() const noexcept { return mFlags & FLAG_ENABLED; }
	bool isSelected() const noexcept { return mFlags & FLAG_SELECTED; }
	bool isTouched() const noexcept { return mFlags & FLAG_TOUCHED; }
	bool isHighlighted() const noexcept { return mFlags & FLAG_HIGHLIGHTED; }
	bool isLocked() const noexcept { return mFlags & FLAG_LOCKED; }
	bool isMuted() const noexcept { return mFlags & FLAG_MUTED; }

	
	// Set

	void setPos(r64_t pos) noexcept { mPos = pos; }
	void setTrackIndex(i32_t index) noexcept { mTrackIndex = index; }
	void setColor(const GrRGB &color) noexcept { mColor = color; }
	
	void select() noexcept { mFlags |= FLAG_SELECTED; }
	void deselect() noexcept { mFlags &= ~FLAG_SELECTED; }
	void toggleSelection() noexcept { mFlags ^= FLAG_SELECTED; }
	void setSelected(bool state) noexcept { state ? mFlags |= FLAG_SELECTED : mFlags &= ~FLAG_SELECTED; }

	void setVisible(bool state) noexcept { state ? mFlags |= FLAG_VISIBLE : mFlags &= ~FLAG_VISIBLE; }

	void touch() noexcept { mFlags |= FLAG_TOUCHED; }
	void untouch() noexcept { mFlags &= ~FLAG_TOUCHED; }
	void setTouched(bool state) noexcept { state ? mFlags |= FLAG_TOUCHED : mFlags &= ~FLAG_TOUCHED; }

	void lock() noexcept { mFlags |= FLAG_LOCKED; }
	void unlock() noexcept { mFlags &= ~FLAG_LOCKED; }
	void setLocked(bool state) noexcept { state ? mFlags |= FLAG_LOCKED : mFlags &= ~FLAG_LOCKED; }
	void toggleLocked() noexcept { mFlags ^= FLAG_LOCKED; }



	//

	virtual void remember() noexcept;

	bool hit(const GrVec2d &pos) const noexcept;
	bool hit(const GrRectd &rect) const noexcept;
	virtual GrMusicScoreHitDetail hitDetail(GrVec2d &pos, GrMusicScoreView *scoreView) noexcept;
};



#endif  /* __GrMusicItem_h__ */
