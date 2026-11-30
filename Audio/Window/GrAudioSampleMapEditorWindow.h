//
//  GrAudioSampleMapEditorWindow.h
//  GrLib
//
//  Created by Roald Christesen on 02.03.18.
//

#ifndef __GrAudioSampleMapEditorWindow_h__
#define __GrAudioSampleMapEditorWindow_h__

#include "GrWindow.h"



class GrAudioSampleMap;
class GrAudioSampleMapView;
class GrAudioSampleSoundsTable;



class GrAudioSampleMapEditorWindow : public GrWindow {

protected:
	
	GrAudioSampleMap *mSampleMap = nullptr;
	GrAudioSampleMapView *mSampleMapView = nullptr;
	GrAudioSampleSoundsTable *mSoundsTable = nullptr;
	
	
public:
	GrAudioSampleMapEditorWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept;

	virtual ~GrAudioSampleMapEditorWindow() noexcept;

	virtual const char *className() { return "GrAudioSampleMapEditorWindow"; }
	
	GrAudioSampleMap *getSampleMap() noexcept { return mSampleMap; }
	void setSampleMap(GrAudioSampleMap *sampleMap) noexcept;
};



#endif  /* __GrAudioSampleMapEditorWindow_h__ */
