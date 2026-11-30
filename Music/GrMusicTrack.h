//
//  GrMusicTrack.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrMusicTrack_h__
#define __GrMusicTrack_h__

#include "Gr.h"
#include "GrColor.h"
#include "GrRGB.h"
#include "GrRect.h"



class GrMusicSegment;
class GrAudioInstrument;



class GrMusicTrack {

	friend class GrMusicScore;
	friend class GrMusicScoreView;
	
public:
	
	enum {
		FLAG_MUTED = 0x1,
		FLAG_LOCKED = 0x2,
		FLAG_HIDDEN = 0x4
	};


private:
	char *mName = nullptr;
	u16_t mFlags = 0x0;
	GrRGB mColor;

	GrAudioInstrument *mInstrument = nullptr;
	
	i32_t mIndex = -1;
	GrRectd mViewRect;
	

public:
	GrMusicTrack() noexcept;
	~GrMusicTrack() noexcept;


	const char *getName() const noexcept { return mName ? mName : "Untitled"; }
	GrAudioInstrument *getInstrument() const noexcept;

	bool isMuted() const noexcept { return mFlags & FLAG_MUTED; }
	bool isLocked() const noexcept { return mFlags & FLAG_LOCKED; }
	bool isHidden() const noexcept { return mFlags & FLAG_HIDDEN; }
	bool isVisible() const noexcept { return !(mFlags & FLAG_HIDDEN); }

	void setName(const char *name) noexcept;
	void setInstrument(GrAudioInstrument *instrument) noexcept;
};



#endif  /* __GrMusicTrack_h__ */
