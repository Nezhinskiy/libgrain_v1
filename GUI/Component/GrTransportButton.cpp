//
//  GrTransportButton.cpp
//  GrLib
//
//  Created by Roald Christesen on 26.04.15.
//

#include "GrTransportButton.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrAudioPlayer.h"



GrTransportButton::GrTransportButton(const GrRectd &rect, i32_t tag) noexcept : GrButton(rect, nullptr, tag) {
	
	mComponentType = GrComponentType::TransportButton;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mRadius = GrApp::defaultCornerRadius();
}



GrTransportButton::~GrTransportButton() noexcept {
	
}



GrTransportButton *GrTransportButton::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	return (GrTransportButton *)GrComponent::addComponentToView((GrComponent *)new GrTransportButton(rect, tag), view);
}



void GrTransportButton::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawTransportButton(context, this);
}



void GrTransportButton::fireAction() noexcept {
	
	if (mAudioPlayer) {
		mAudioPlayer->changePlaying();
	}
}



void GrTransportButton::setAudioPlayer(GrAudioPlayer *audioPlayer) noexcept {
	
	mAudioPlayer = audioPlayer;
}



void GrTransportButton::setPlaying(bool playing) noexcept {

	if (mType == Type::Play && mPlaying != playing) {
		mPlaying = playing;
		forcedDisplay();
	}
}

