//
//  GrAudioSampleItemSoundTable.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.03.18.
//

#include "GrAudioSampleSoundsTable.h"



/*
 *	GrAudioSampleSoundsTableListView
 *
 ********************************************************************************/


void GrAudioSampleSoundsTableListView::setTable(GrAudioSampleSoundsTable *table) noexcept {
	
	if (table != mTable) {
		mTable = table;
		needsDisplay();
	}
}



void GrAudioSampleSoundsTableListView::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	context.save();
	
	mTable->setContentDimension(mTable->getScrollAreaWidth(), 600);
	
	GrRGB viewColor = uiColor(Gr::UI_COLOR_VIEW);
	GrRGB fgColor = uiColor(Gr::UI_COLOR_FG);

	context.setFillColor(viewColor);
	context.fillRect(dirtyRect);

	if (mTable->mSampleMapItem) {

		mTable->setContentDimension(mTable->getScrollAreaWidth(), 600);

		context.drawTextInRect("OK", boundsRect(), GrAlignment::Center, GrApp::defaultUiFont(), fgColor);
	}
	else {
		context.drawTextInRect("MIST!", boundsRect(), GrAlignment::Center, GrApp::defaultUiFont(), fgColor);

	}
	
	context.restore();
}



/*
 *	GrAudioSampleSoundsTable
 *
 ********************************************************************************/


GrAudioSampleSoundsTable::GrAudioSampleSoundsTable(const GrRectd &rect) noexcept : GrScrollView(rect) {
	
	mListView = new GrAudioSampleSoundsTableListView();
	setContentView(mListView);
	setCanScrollHorizontal(false);
	setContentDimension(200, 600);
	
	mListView->setTable(this);
}



GrAudioSampleSoundsTable::~GrAudioSampleSoundsTable() noexcept {
	
	delete mListView;
}



void GrAudioSampleSoundsTable::setSampleMapItem(GrAudioSampleItem *sampleMapItem) noexcept {
	
	if (sampleMapItem != mSampleMapItem) {
		mSampleMapItem = sampleMapItem;
		needsDisplay();
	}
}


