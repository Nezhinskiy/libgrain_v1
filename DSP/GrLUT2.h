//
//  GrLUT2.h
//	GrLib
//
//  Created by Roald Christesen on 18.08.17.
//

#ifndef __GrLUT2_h__
#define __GrLUT2_h__

#include "GrRefOb.h"
#include "GrVec2.h"



class GrLUT2 : public GrRefOb {

public:
	enum {
		DEFAULT_RESOLUTION = 16
	};


private:
	i32_t mResolution;
	i32_t mComponentCount;
	i32_t mCellCount;
	i32_t mLastCellIndex;
	r32_t *mData;


public:
	GrLUT2() noexcept;
	GrLUT2(i32_t resolution, i32_t componentCount) noexcept;
	GrLUT2(GrLUT2 *lut) noexcept;
	~GrLUT2() noexcept;

	virtual const char *className() const noexcept override { return "GrLUT2"; }

	
	void _init(i32_t resolution, i32_t componentCount) noexcept;
	void _allocateData() noexcept;

	
	i32_t getResolution() const noexcept { return mResolution; }
	i32_t getComponentCount() const noexcept { return mComponentCount; }
	i32_t getCellCount() { return mCellCount; }
	size_t getDataSize() const noexcept { return sizeof(r32_t) * mCellCount * mComponentCount; }
	bool isUsable() const noexcept { return mResolution > 1 && mData; }
	
	
	void reset() noexcept;
	void set(GrLUT2 *lut) noexcept;
	void getComponentIndices(i32_t index, i32_t *outX, i32_t *outY) const noexcept;

	void set(i32_t x, i32_t y, r32_t *data) noexcept;
	void lookUp(const GrVec2f &pos, r32_t *outData) const noexcept;
};



#endif  /* __GrLUT2_h__ */
