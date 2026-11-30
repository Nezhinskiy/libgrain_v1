//
//  GrAudioSampleSoundsTable
//  GrLib
//
//  Created by Roald Christesen on 03.03.18.
//

#ifndef __GrAudioSampleSoundsTable_h__
#define __GrAudioSampleSoundsTable_h__

#include "GrScrollView.h"
#include "GrView.h"
#include "GrAudioSampleMap.h"



class GrAudioSampleSoundsTable;



class GrAudioSampleSoundsTableListView : public GrView {
	
protected:
	GrAudioSampleSoundsTable *mTable = nullptr;
	
	
public:
	void setTable(GrAudioSampleSoundsTable *table) noexcept;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
};




class GrAudioSampleSoundsTable : public GrScrollView {

	friend class GrAudioSampleSoundsTableListView;
	
protected:
	GrAudioSampleItem *mSampleMapItem = nullptr;
	GrAudioSampleSoundsTableListView *mListView = nullptr;
	
public:
	GrAudioSampleSoundsTable(const GrRectd &rect) noexcept;
	~GrAudioSampleSoundsTable() noexcept;

	virtual const char *className() const noexcept override { return "GrAudioSampleSoundsTable"; }
	
	void setSampleMapItem(GrAudioSampleItem *sampleMapItem) noexcept;
	
	virtual gr_err_t receiveMessage(const char *message, void *ref) noexcept override {
		printf("GrAudioSampleSoundsTable: message received: %s, ref: %ld\n", message, (long)ref);  // TODO
		return Gr::ERR_UNKNOWN;
	}
};



#endif  /* __GrAudioSampleSoundsTable_h__ */
