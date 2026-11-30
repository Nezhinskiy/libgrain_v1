//
//  GrSignalView.h
//  GrLib
//
//  Created by Roald Christesen on 21.03.14.
//

#ifndef __GrSignalView_h__
#define __GrSignalView_h__

#include "GrComponent.h"
#include "GrViewport.h"



class GrSignal;
class GrSignalRegion;
class GrSignalRegionRect;
class GrAudioPlayer;
class GrRGB;

class GrSlider;
class GrIconButton;



class GrSignalView : public GrViewport {

public:
	enum class EditMode : i16_t {
		Signal = 0,
		BezierValueCurve
	};
	
	enum class DragMode : i16_t {
		Nothing = 0,
		ZoomX,
		ZoomY,
		RegionLeft,
		RegionRight,
		Region,
		Select
	};

	
protected:
	EditMode mEditMode = EditMode::Signal;

	GrSignal *mSignal = nullptr;						// Signal data
	GrSignalRegion *mCurrentRegion = nullptr;			// Active region
	i32_t mChannel = 0;									// The channel being displayed
	i32_t mSelectionSampleIndex[2] = { -1, -1 };		// Current selection, -1 means no selection
	bool mShowRegions = true;
	bool mShowBezierValueCurve = true;
	bool mCanSelect = true;

	
	// Values for drawing the sample values

	i32_t mMaxDisplaySampleCount = 4096 * 64;		// Maximum number of sample values
	r32_t *mDisplaySampleValues = nullptr;			// Sample values to display
	i32_t mSamplesDrawCount = 0;					// Number of sample values to draw
	i32_t mSamplesInViewCount = 0;					// Number of sample values in the view
	r64_t mSamplesPerPixel = 0.0;					// Number of samples values per pixel
	i32_t mSampleStep = 0;
	i32_t mFirstSampleIndex = 0;
	i32_t mLastSampleIndex = 0;
	i32_t mFirstVisibleSampleIndex = 0;
	r64_t mLineStartX = 0.0;
	r64_t mLineXStep = 0.0;
    bool mSamplesUpdateValid = false;
	
	
	// Region
	
	i32_t mRegionRectArrayCapacity = 0;				// Todo: implement with vector
	GrSignalRegionRect *mRegionRectArray = nullptr;	// Todo: implement with vector
	i32_t mRegionHandleSize = 6;
	i32_t mRegionHandleMinWidth = 4;
	i32_t mRegionHandleSpacing = 2;
	i32_t mRegionInViewCount = 0;

	
	//
	
	DragMode mDragMode = DragMode::Nothing;
	bool mDragStarted = false;
	r32_t mDragThreshold = 5;
	i32_t mRememberedSampleIndex;
	
	
	// Colors
	
	GrRGB mLeftRegionColor;
	GrRGB mRightRegionColor;


	// UI elements
	
	GrIcon *mZoomInIcon = nullptr;
	GrIcon *mZoomOutIcon = nullptr;
	GrIcon *mArrowLeftIcon = nullptr;
	GrIcon *mArrowRightIcon = nullptr;
	
	GrRectd mUIIconRect[4];
	
	GrSlider *mVerticalScaleSlider = nullptr;
	GrTextField *mVerticalScaleTextField = nullptr;


public:
	GrSignalView(const GrRectd &rect, i32_t tag = 0);
	~GrSignalView();

	virtual const char *className() const noexcept override { return "GrSignalView"; }
	
	
    static GrSignalView *add(GrView *view, i32_t tag = 0) { return add(view, GrRectd(), tag); }
    static GrSignalView *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	
	virtual bool setEnabled(bool enabled) noexcept override;

	void drawRegionHandles(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;

	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;

	virtual void handleMagnification(const GrEvent &event) noexcept override;
    virtual void geometryChanged() noexcept override {}


/*	TODO:
	virtual void setByComponent(GrComponent *component) noexcept override;
	

	void drawGrid(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawRegionHandles(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	bool drawZeroCrossings(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawInspector(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;

	
	void setShowZeroCrossings(bool showZeroCrossings) noexcept;
	bool getShowZeroCrossings() noexcept;
	
	void setShowGrid(bool showGrid) noexcept;
	bool getShowGrid() const noexcept;
	
 
 
	void setVerticalScaleTextField(GrTextField *textField) noexcept;
	void setVerticalScaleSlider(GrSlider *slider) noexcept;
	
	
	void updateRepresentations() noexcept override;
*/


	void setEditMode(EditMode editMode) noexcept {
		if (editMode != mEditMode) {
			mEditMode = editMode;
			needsDisplay();
		}
	}

	EditMode editMode() noexcept { return mEditMode; }
	
	
	void setCanSelect(bool canSelect) noexcept { mCanSelect = canSelect; }
	bool canSelect() const noexcept { return mCanSelect; }
    bool hasSelection() const noexcept;
	void removeSelection() noexcept;


	
	i32_t lastSampleIndex() const noexcept;

	bool isSampleInView(i32_t index) const noexcept;
	bool isRegionInView(const GrSignalRegion *region) const noexcept;

	void scrollLeft() noexcept;
	void scrollRight() noexcept;
	void centerAtIndex(i32_t index) noexcept;
	void slipRegionLeft() noexcept;
	void slipRegionRight() noexcept;

	void zoomUpToOneSamplePerPixel() noexcept;
	void zoomToRegion(GrSignalRegion *region) noexcept;
	void zoomRegion() noexcept;
	void zoomRegionLeft() noexcept;
	void zoomRegionRight() noexcept;
	void zoomFit() noexcept;
	void showRegionLeft() noexcept;
	void showRegionRight() noexcept;
	void setRegionLeftToMouseX() noexcept;
	void setRegionRightToMouseX() noexcept;
	void addRegionAtSelection() noexcept;
	void toggleRegionLock() noexcept;
	
	
//	void fitHorizontal() noexcept;	// TODO:

	void setSignal(GrSignal *signal) noexcept;
	GrSignal *signal() const noexcept { return mSignal; }
	
	GrSignalRegion *currentSignalRegion() const noexcept { return hasCurrentRegion() ? mCurrentRegion : nullptr; }
	
	void setShowBezierValueCurve(bool showBezierValueCurve) noexcept {
		if (showBezierValueCurve != mShowBezierValueCurve) {
			mShowBezierValueCurve = showBezierValueCurve;
			needsDisplay();
		}
	}
	bool shouldShowBezierValueCurve() const noexcept { return mShowBezierValueCurve; }

	void setShowRegions(bool showRegions) noexcept {
		if (showRegions != mShowRegions) {
			mShowRegions = showRegions;
			needsDisplay();
		}
	}
	void setShowRegions() noexcept { setShowRegions(true); }
	void setHideRegions() noexcept { setShowRegions(false); }
	bool hasCurrentRegion() const noexcept { return mSignal && mCurrentRegion; }
	bool canEditRegion() const noexcept;
	bool selectRegion(GrSignalRegion *region) noexcept;

	bool isRegionLeftInView() const noexcept;
	bool isRegionRightInView() const noexcept;
	bool isRegionInView() const noexcept;
	r32_t regionLeftX() const noexcept;
	r32_t regionRightX() const noexcept;
	void regionRect(GrSignalRegion *region, GrRectd &outRect) const noexcept;
	GrRectd regionHandleRect(GrSignalRegion *region) const noexcept;
	void manageRegionRectArray(i32_t n) noexcept;


	void setChannel(i32_t channel) noexcept;
	i32_t channel() const noexcept { return mChannel; }
	
//	r32_t viewXFromSampleIndex(i32_t index) const noexcept;	// TODO:
	i32_t sampleIndexFromViewX(r32_t x) const noexcept;
	r64_t samplesInView() const noexcept;
	r64_t samplesPerPixel() const noexcept;
	r64_t samplesForWidth(r32_t width) const noexcept;

	
	void _updateValues() noexcept;
	void _updateSampleValues() noexcept;
	void _updateRegionValues() noexcept;
};



#endif
