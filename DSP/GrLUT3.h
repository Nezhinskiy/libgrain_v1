//
//  GrLUT3.h
//	GrLib
//
//  Created by Roald Christesen on 13.06.12.
//

#ifndef __GrLUT3_h__
#define __GrLUT3_h__

#include "GrRefOb.h"
#include "GrRGB.h"
#include "GrString.h"



// Forward declarations

class GrGradient;
class GrImage;



class GrLUT3 : public GrRefOb {

public:
	enum {
		DEFAULT_RESOLUTION = 16,
		COMMENT_COUNT = 4
	};


private:
	char *mTitle = nullptr;
	i32_t mResolution = 0;
	r32_t *mData = nullptr;

	char *mComments[COMMENT_COUNT];
	i32_t mCellCount = 0;
	i32_t mCellInPlaneCount = 0;
	i32_t mTotalComponentCount = 0;
	i32_t mLastCellIndex = 0;
	

public:
	GrLUT3() noexcept;
	GrLUT3(i32_t resolution) noexcept;
	GrLUT3(GrLUT3 *lut) noexcept;
	~GrLUT3() noexcept;

	virtual const char *className() const noexcept { return "GrLUT3"; }

	
	void _init(i32_t resolution) noexcept;
	void _allocateData() noexcept;

	
	bool isUsable() const noexcept { return mResolution > 1 && mData; }
	i32_t getResolution() const noexcept { return mResolution; }
	

	void setTitle(const char *title) noexcept;
	void setComment(i32_t index, const char *comment) noexcept;
	
	void reset() noexcept;
	void set(GrLUT3 *lut) noexcept;
	void getComponentIndices(i32_t index, i32_t &outRIndex, i32_t &outGIndex, i32_t &outBIndex) const noexcept;
	void getDefaultColor(i32_t index, GrRGB &outColor) const noexcept;
	void getDefaultColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, GrRGB &outColor) const noexcept;
	r32_t getDefaultGrey(i32_t index) const noexcept;
	void getColor(i32_t index, GrRGB &outColor) const noexcept;
	void getColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, GrRGB &outColor) const noexcept;
	void setColor(i32_t index, const GrRGB &color) noexcept;
	void setColor(i32_t rIndex, i32_t gIndex, i32_t bIndex, const GrRGB &color) noexcept;

	void lookUp(GrRGB &color) const noexcept;
	r32_t *getDataPtr() const noexcept { return mData; }
	r32_t *getDataPtr(i32_t rIndex, i32_t gIndex, i32_t bIndex) const noexcept;
	r32_t *getDataPtr(i32_t index) const noexcept;
	size_t getDataSize() const noexcept;
	size_t suggestedDataSizeForResolution(i32_t resolution) const noexcept;
	
	i32_t getCellCount() const noexcept { return mCellCount; }
	i32_t getTotalComponentCount() const noexcept { return mTotalComponentCount; }


	void combine(GrLUT3 *lut) noexcept;
	void invert() noexcept;

	void applyGradient(GrGradient *gradient, GrColorCombine combineMode = GrColorCombine::Normal, r32_t amount = 1.0f)  noexcept;
	gr_err_t readFromCubeFile(const GrString &filePath) noexcept;
	gr_err_t readFromImage(const GrString &filePath) noexcept;
	gr_err_t setByImage(NSImage *image) noexcept;
	
	gr_err_t saveCubeFile(const GrString &filePath, bool canOverwrite = false) const noexcept;
	gr_err_t readDataFile(const GrString &filePath) noexcept;
	gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite = false) const noexcept;
	
	GrImage *buildImage() const noexcept;
	
	static GrLUT3 *fromImageResource(char *name) noexcept;

	bool glTexture(GLuint textureName) const noexcept;
};



#endif  /* __GrLUT3_h__ */
