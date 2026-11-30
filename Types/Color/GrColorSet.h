//
//  GrColorSet.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.19.
//

/**
 *  @brief Color Set.
 *
 *  A color set can contain up to 256 different colors.
 */

#ifndef __GrColorSet_h__
#define __GrColorSet_h__

#include "Gr.h"
#include "GrRGB.h"



class GrIndexedColor {
    
public:
    i32_t mIndex = -1;	// Unknown
    GrRGB mColor;
    
    GrIndexedColor() noexcept {}
    
    GrIndexedColor(i32_t index, const GrRGB &rgb) noexcept {
        
        mIndex = index;
        mColor = rgb;
    }
    
    GrIndexedColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept {
        
        mIndex = index;
        mColor.set(r, g, b);
    }
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrIndexedColor();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
};



class GrColorSet {

public:
	enum {
		LAST_COLOR_INDEX = 255
	};
	
	u64_t mFlags[4] = { 0x0L, 0x0L, 0x0L, 0x0L };		// Can handle up to 256 different colors
	std::vector<GrIndexedColor> mColors;

public:
	GrColorSet() noexcept;
	~GrColorSet() noexcept;

	bool isColorIndex(i32_t index) const noexcept { return index >= 0 && index <= LAST_COLOR_INDEX; }
	bool hasColor(i32_t index) const noexcept;
	void _setHasColor(i32_t index, bool flag) noexcept;

	void setColor(i32_t index, const GrRGB &color) noexcept;
	void setColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept;
	void setColor(i32_t index, r32_t value) noexcept;
	void setColor(i32_t index, const GrRGB &color1, const GrRGB &color2, r32_t blend) noexcept;
	void setColor(i32_t index, const GrHSV &color) noexcept;

    const GrRGB colorAtIndex(i32_t index) const noexcept;

	void initUiColors() noexcept;
};



#endif  /* __GrColorSet_h__ */
