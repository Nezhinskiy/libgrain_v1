//
//  GrSignalOverview.h
//  GrLib
//
//  Created by Roald Christesen on 27.08.19.
//

#ifndef __GrSignalOverview_h__
#define __GrSignalOverview_h__

#include "GrComponent.h"
#include "GrViewport.h"



class GrSignal;
class GrSignalRegion;
class GrSignalRegionRect;
class GrAudioPlayer;
class GrRGB;

class GrSlider;
class GrIconButton;



class GrSignalOverview : public GrViewport {

public:
	enum class DragMode : i16_t {
		Nothing = 0,
		ZoomX,
		ZoomY,
		RegionLeft,
		RegionRight,
		Region,
		Select
	};
	
	enum {
		MAX_DATA_LENGTH = 2048
	};

	
protected:
	GrSignal *mSignal = nullptr;        // Signal data
	i32_t mChannel = 0;                 // The channel being displayed
	r32_t *mData = nullptr;
	i32_t mDataCount = 0;
	bool mNeedsUpdate = false;

public:
	GrSignalOverview(const GrRectd &rect);
	~GrSignalOverview();

	virtual const char *className() const noexcept override { return "GrSignalOverview"; }
	
	
    static GrSignalOverview *add(GrView *view) { return add(view, GrRectd()); }
	static GrSignalOverview *add(GrView *view, const GrRectd &rect);

	
	void setSignal(GrSignal *signal) noexcept;
	void needsUpdate() noexcept { mNeedsUpdate = true; }
	
	virtual void updateBeforeDrawing(const GrRectd &dirtyRect) noexcept override;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
    virtual void geometryChanged() noexcept override {}
	
	void _update() noexcept;
};



#endif  /* __GrSignalOverview_h__ */
