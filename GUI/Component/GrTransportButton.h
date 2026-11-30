//
//  GrTransportButton.h
//  GrLib
//
//  Created by Roald Christesen on 26.04.15.
//

#ifndef __GrTransportButton_h__
#define __GrTransportButton_h__

#include "GrButton.h"



class GrAudioPlayer;



class GrTransportButton : public GrButton {

public:
	enum class Type {
		Play = 0,
		Pause,
		ToStart,
		ToEnd,
		Rewind,
		FastForward,
		Rec,
		Next,
		Previous
	};
	
protected:
	Type mType = Type::Play;
	GrAudioPlayer *mAudioPlayer = nullptr;

	bool mPlayButtonGoesStop = false;
	bool mPlaying = false;
	
	
public:
	GrTransportButton(const GrRectd &rect, i32_t tag = 0) noexcept;
	virtual ~GrTransportButton() noexcept;
	
	virtual const char *className() const noexcept override { return "GrTransportButton"; }

	static GrTransportButton *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void fireAction() noexcept override;

	
	Type type() const noexcept { return mType; }
	bool isPlaying() const noexcept { return mPlaying; }
	bool isPlayButtonGoesStop() const noexcept { return mPlayButtonGoesStop; }

	void setType(Type type) noexcept { mType = type; needsDisplay(); }
	void setAudioPlayer(GrAudioPlayer *audioPlayer) noexcept;
	
	void setPlaying(bool playing) noexcept;
	void start() noexcept { setPlaying(true); }
	void stop() noexcept { setPlaying(false); }
};



#endif  /* __GrTransportButton_h__ */
