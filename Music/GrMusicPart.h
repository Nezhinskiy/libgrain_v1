//
//  GrMusicPart.h
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#ifndef __GrMusicPart_h__
#define __GrMusicPart_h__

#include "GrMusicItem.h"
#include "GrString.h"



class GrMusicScoreView;
class GrMusicScore;
class GrMusicSegment;
class GrAudioInstrument;



class GrMusicPartRenderState {
	
public:
	i32_t mEditVersion = -1;
	i32_t mSegmentEditVersion = -1;
	i32_t mSegmentUID = -1;
	u16_t mSegmentLayerRenderMask = 0x0;

	i32_t mInstrumentUID = -1;
	i32_t mInstrumentEditVersion = -1;
};



class GrMusicPart : public GrMusicItem {

public:
	i32_t mUid = -1;

	GrMusicSegment *mSegment = nullptr;
	GrMusicScore *mScore = nullptr;

	r64_t mLoopPos = -1;
	r64_t mRememberedLoopPos = 0.0;		// Used for dragging
	GrString mName = "";

	i32_t mEditVersion = 0;
	
	GrMusicPartRenderState mRenderState;


public:
	GrMusicPart(i32_t trackIndex, r64_t pos, r32_t length) noexcept;
	virtual ~GrMusicPart() noexcept;
	
	virtual Type getType() const noexcept { return Type::Part; }
	GrMusicSegment *getSegment() const noexcept { return mSegment; }
	r32_t getLoopViewX(GrMusicScoreView *scoreView) const noexcept;
	i32_t getNoteCount() const noexcept;
	
	bool isOnUnmutedTrack() const noexcept;
	i32_t getRenderNoteCount() const noexcept;

	void setSegment(GrMusicSegment *segment) noexcept;
	void disableLoop() noexcept { mLoopPos = -1; }
	
	virtual GrMusicScoreHitDetail hitDetail(GrVec2d &pos, GrMusicScoreView *scoreView) noexcept;
	virtual void remember() noexcept;
	
	bool mustRender(const GrAudioInstrument *instrument) noexcept;
	void renderDone() noexcept;
};



#endif  /* __GrMusicPart_h__ */
