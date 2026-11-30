//
//  GrFont.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrFont_h__
#define __GrFont_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrRect.h"
#include "GrDimension.h"
#include "GrRGB.h"



class GrFontAttributes;



class GrFont : public GrRefOb {

public:
	char *mFontName = nullptr;
	char *mDisplayName = nullptr;

	r32_t mFontSize = 0.0f;

	bool mValid = false;

	r64_t mAscent = 0.0;
	r64_t mDescent = 0.0;
	r64_t mXHeight = 0.0;
	r64_t mCapHeight = 0.0;
	r64_t mLeading = 0.0;
	r64_t mCellHeight = 0.0;
	r64_t mLineHeight = 0.0;
	r64_t mItalicAngle = 0.0;
	r64_t mUnderlinePosition = 0.0;
	r64_t mUnderlineThickness = 0.0;
	
	i32_t mUnitsPerEm = 0;
	i32_t mGlyphCount = 0;
	GrRectd mBoundingBox;
	
	CTFontRef mCTFont = nullptr;	// Font reference
	NSFont *mNSFont = nil;			// Toll-free bridge of mCTFont


public:
	GrFont(r32_t size) noexcept;
	GrFont(const char *name, r32_t size) noexcept;
    GrFont(const GrString &name, r32_t size) noexcept;
	GrFont(const GrFont *font) noexcept;
	GrFont(const GrFont *font, r32_t size) noexcept;
    GrFont(const GrString &csv) noexcept;
	~GrFont() noexcept;

	virtual const char *className() const noexcept { return "GrFont"; }


    static gr_err_t registerFont(const char *filePath) noexcept;
    
    
	const char *getFontName() const noexcept { return mFontName; }
	r64_t getFontSize() const noexcept { return mFontSize; }
	
	CTFontRef getCTFont() const noexcept { return mCTFont; }
	NSFont *getNSFont() const noexcept { return mNSFont; }

	bool isValid() const noexcept { return mValid; }

	void set(const GrString &name, r64_t size) noexcept;
    void set(const char *name, r64_t size) noexcept;

	r64_t getAscent() const noexcept { return mAscent; }
	r64_t getDescent() const noexcept { return mDescent; }
	r64_t getXHeight() const noexcept { return mXHeight; }
	r64_t getCapHeight() const noexcept { return mCapHeight; }
	r64_t getLeading() const noexcept { return mLeading; }
	r64_t getLineHeight() const noexcept { return mLineHeight; }
	
	r64_t getAscentFraction() const noexcept { return mAscent / mCellHeight; }
	
	r64_t getCapPosition(r64_t referenceHeight = 1.0) const noexcept {
		return (mAscent - mCapHeight) / mCellHeight * referenceHeight;
	}

	r64_t getXHeightPosition(r64_t referenceHeight = 1.0) const noexcept {
		return (mAscent - mXHeight) / mCellHeight * referenceHeight;
	}
	
	r64_t getBaselinePosition(r64_t referenceHeight = 1.0) const noexcept {
		return mAscent / mCellHeight * referenceHeight;
	}
	
	r64_t getCenterPosition(r64_t referenceHeight = 1.0) const noexcept {
		return ((mAscent - mCapHeight) + mCapHeight / 2) / mCellHeight * referenceHeight;
	}
	
	
	GrDimensiond textDimension(const char *text) const noexcept;

    i32_t advancesForText(const char *text, i32_t maxLength, GrVec2d *outAdvances) noexcept;
    i32_t advancesForText(const GrString &text, i32_t maxLength, GrVec2d *outAdvances) noexcept;
	
	GrFontAttributes *buildAttributes(const GrRGB &color, r32_t alpha = 1) const noexcept;

	static NSDictionary *buildNSFontAttributes(const GrFont &font, const GrRGB &color, r32_t alpha) noexcept;
};



class GrFontAttributes {

	friend class GrFont;
	friend class GrDraw;
	
public:
	r64_t mAscent = 0.0;
	r64_t mDescent = 0.0;
	r64_t mXHeight = 0.0;
	r64_t mCapHeight = 0.0;
	r64_t mLeading = 0.0;
	r64_t mCellHeight = 0.0;
	r64_t mLineHeight = 0.0;
	r64_t mItalicAngle = 0.0;
	r64_t mUnderlinePosition = 0.0;
	r64_t mUnderlineThickness = 0.0;

	GrRGB mColor;
	r32_t mAlpha = 1;
	
	NSDictionary *mNSAttributes = nil;


public:
	GrFontAttributes(const GrFont &font, const GrRGB &color, r32_t alpha = 1) noexcept;
	~GrFontAttributes() noexcept;

	
	NSDictionary *getNSAttributes() const noexcept { return mNSAttributes; };

	r64_t getAscentFraction() const noexcept { return mAscent / mCellHeight; }

	r64_t getCapPosition(r64_t referenceHeight = 1.0) const noexcept {
		return (mAscent - mCapHeight) / mCellHeight * referenceHeight;
	}

	r64_t getXHeightPosition(r64_t referenceHeight = 1.0) const noexcept {
		return (mAscent - mXHeight) / mCellHeight * referenceHeight;
	}

	r64_t getBaselinePosition(r64_t referenceHeight = 1.0) const noexcept {
		return mAscent / mCellHeight * referenceHeight;
	}

	r64_t getCenterPosition(r64_t referenceHeight = 1.0) const noexcept {
		return ((mAscent - mCapHeight) + mCapHeight / 2) / mCellHeight * referenceHeight;
	}
};



#endif  /* __GrFont_h__ */
