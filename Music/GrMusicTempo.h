//
//  GrMusicTempo.h
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#ifndef __GrMusicTempo_h__
#define __GrMusicTempo_h__

#include "GrMusicItem.h"
#include "GrFix.h"


// TODO: Implement Tempo in another way!


class GrMusicTempo : public GrMusicItem {

public:
	GrFix mBPM = 120;
	r32_t mSmoothness = 1.0f;
	r32_t mCenter = 0.5f;
	
	i32_t mTimingLUTResolution = 0;
	i32_t mTimingLUTStartIndex = 0;
	i32_t mTimingLUTEndIndex = 0;
	
public:
	GrMusicTempo(r64_t pos, r32_t length, GrFix bpm) noexcept;
	virtual ~GrMusicTempo() noexcept;
	
	virtual Type getType() const noexcept { return Type::Tempo; }
	GrFix getBPM() const noexcept { return mBPM; }
	r32_t getItemRelativePosFromTimingLUTIndex(i32_t timingLUTIndex) const noexcept;
	
	void setBPM(GrFix bpm) noexcept { mBPM = bpm; }
	
	void updateTimingLUTValues(i32_t timingLUTResolution) noexcept;
};



#endif  /* __GrMusicTempo_h__ */
