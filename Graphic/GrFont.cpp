//
//  GrFont.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrFont.h"
#include "GrApp.h"
#include "GrString.h"
#include "GrCSVString.h"



/*
 *	GrFont
 *
 ********************************************************************************/


GrFont::GrFont(r32_t size) noexcept : GrRefOb() {

	set(nullptr, size);		// System font with defined size
}



GrFont::GrFont(const GrString &name, r32_t size) noexcept : GrRefOb() {

    set(name, size);
}



GrFont::GrFont(const char *name, r32_t size) noexcept : GrRefOb() {

	set(name, size);
}



GrFont::GrFont(const GrFont *font) noexcept : GrRefOb() {
	
    if (font != nullptr) {
        set(font->getFontName(), font->getFontSize());
    }
}



GrFont::GrFont(const GrFont *font, r32_t size) noexcept : GrRefOb() {
	
    if (font != nullptr) {
        set(font->getFontName(), size);
    }
}



GrFont::GrFont(const GrString &csv) noexcept : GrRefOb() {
    
    GrCSVString csvString(csv);

    GrString fontName = "System";
    GrFix fontSize = 13;
    
    csvString.nextString(fontName);
    csvString.nextFix(fontSize);

    set(fontName, fontSize.real64());
}



GrFont::~GrFont() noexcept {

	free(mFontName);
	free(mDisplayName);

	if (mCTFont)
		CFRelease(mCTFont);
}



gr_err_t GrFont::registerFont(const char *filePath) noexcept {

    gr_err_t result = Gr::ERR_UNKNOWN;
    
    CGDataProviderRef provider = nil;
    CGFontRef font = nil;

    try {
        NSData *fontData = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:filePath]];
        Gr::exc(fontData == nil, Gr::ERR_FILE_NOT_FOUND);
            
        CFErrorRef error;
        CGDataProviderRef provider = CGDataProviderCreateWithCFData((CFDataRef)fontData);
        CGFontRef font = CGFontCreateWithDataProvider(provider);
        if (!CTFontManagerRegisterGraphicsFont(font, &error)) {
            CFStringRef errorDescription = CFErrorCopyDescription(error);
            NSLog(@"Failed to load font: %@", errorDescription);
            CFRelease(errorDescription);
            // TODO:!!!! Error
            Gr::exc(Gr::ERR_UNKNOWN);
        }
    }
    catch (gr_err_t excCode) {
        result = excCode;
    }

    if (font != nil)
        CFRelease(font);
    if (provider != nil)
        CFRelease(provider);

    return result;
}



void GrFont::set(const GrString &name, r64_t size) noexcept {
    
    set(name.utf8(), size);
}



void GrFont::set(const char *name, r64_t size) noexcept {
	
	free(mFontName);
	mFontName = nullptr;

	free(mDisplayName);
	mDisplayName = nullptr;

	if (mCTFont) {
		CFRelease(mCTFont);
		mCTFont = nullptr;
	}


	mFontSize = size;
    
    if (name == nullptr || strcasecmp(name, "System") == 0) {

        // Use system font.

        mFontName = nullptr;
        mCTFont = (__bridge CTFontRef)([NSFont systemFontOfSize:(CGFloat)size]);
        mFontName = strdup([[(NSFont *)mCTFont fontName] UTF8String]);
        CFRetain(mCTFont);
	}
	else {
        mFontName = strdup(name);
        CFStringRef ctFontName = CFStringCreateWithCString(NULL, name, kCFStringEncodingUTF8);
        mCTFont = CTFontCreateWithName(ctFontName, size, NULL);
        CFRelease(ctFontName);
	}

	mNSFont = (__bridge NSFont *)(mCTFont);

	mAscent = std::fabs([mNSFont ascender]);
	mDescent = std::fabs([mNSFont descender]);
	mXHeight = [mNSFont xHeight];
	mCapHeight = [mNSFont capHeight];
	mLeading = [mNSFont leading];
	mItalicAngle = [mNSFont italicAngle];
	mUnderlinePosition = [mNSFont underlinePosition];
	mUnderlineThickness = [mNSFont underlineThickness];
	
	mCellHeight = GR_MAX(mAscent + mDescent, FLT_EPSILON);		// Avoid division by 0
	mLineHeight = mAscent + mDescent + mLeading;

	mDisplayName = strdup([[mNSFont displayName] UTF8String]);
	mValid = std::fabs(mAscent) >= 0.00001f;	// TODO: Is there a better way?


	mAscent = CTFontGetAscent(mCTFont);
	mDescent = CTFontGetDescent(mCTFont);
	mXHeight = CTFontGetXHeight(mCTFont);
	mCapHeight = CTFontGetCapHeight(mCTFont);
	mLeading = CTFontGetLeading(mCTFont);
	mItalicAngle = CTFontGetSlantAngle(mCTFont);
	mUnderlinePosition = CTFontGetUnderlinePosition(mCTFont);
	mUnderlineThickness = CTFontGetUnderlineThickness(mCTFont);

	mUnitsPerEm = CTFontGetUnitsPerEm(mCTFont);
	mGlyphCount = (i32_t)CTFontGetGlyphCount(mCTFont);
	mBoundingBox.set(CTFontGetBoundingBox(mCTFont));	// NSRect and CGRect are of same type
}



GrDimensiond GrFont::textDimension(const char *text) const noexcept {

    // TODO: Check!

    if (!mFontName)
        return GrDimensiond();

	NSString *nsStr = [NSString stringWithUTF8String:text];
	NSString *fontName = [NSString stringWithUTF8String:mFontName];
	CGSize size = [nsStr sizeWithAttributes:@{ NSFontAttributeName : [NSFont fontWithName:fontName size:mFontSize] }];

    return GrDimensiond(size.width, size.height);
}



i32_t GrFont::advancesForText(const GrString &text, i32_t maxLength, GrVec2d *outAdvances) noexcept {

    return advancesForText(text.utf8(), maxLength, outAdvances);
}



i32_t GrFont::advancesForText(const char *text, i32_t maxLength, GrVec2d *outAdvances) noexcept {

    i32_t result = -1;

    if (text && outAdvances && maxLength > 0) {

        NSString *nsString = [NSString stringWithUTF8String:text];

        i32_t charCount = (i32_t)[nsString length];
        if (charCount > maxLength) {
            return -1;
        }
        
        unichar chars[charCount];
        CGGlyph glyphs[charCount];
        CGSize advances[charCount];
        CTFontRef ctFont = getCTFont();
        
        [nsString getCharacters:chars range:NSMakeRange(0, charCount)];
        
        CTFontGetGlyphsForCharacters(ctFont, chars, glyphs, charCount);
        CTFontGetAdvancesForGlyphs(ctFont, kCTFontOrientationDefault, glyphs, advances, charCount);
        
        for (i32_t i = 0; i < charCount; i++) {
            outAdvances[i].mX = (r64_t)(advances[i].width);
            outAdvances[i].mY = (r64_t)(advances[i].height);
        }
        
        result = charCount;
    }
    
    return result;
}



GrFontAttributes *GrFont::buildAttributes(const GrRGB &color, r32_t alpha) const noexcept {
	
	return new GrFontAttributes(this, color, alpha);
}



NSDictionary *GrFont::buildNSFontAttributes(const GrFont &font, const GrRGB &color, r32_t alpha) noexcept {

	NSFont *nsFont = font.getNSFont();
	NSColor *nsColor = color.createNSColor(alpha);
    NSDictionary *attributes = [[NSDictionary alloc] initWithObjectsAndKeys:
                                nsFont, NSFontAttributeName,
                                nsColor, NSForegroundColorAttributeName,
                                nil];
    
    [nsColor release];
    return attributes;
}



/*
 *	GrFontAttributes
 *
 ********************************************************************************/


GrFontAttributes::GrFontAttributes(const GrFont &font, const GrRGB &color, r32_t alpha) noexcept {
	
	mAscent = font.mAscent;
	mDescent = font.mDescent;
	mXHeight = font.mXHeight;
	mCapHeight = font.mCapHeight;
	mLeading = font.mLeading;
	mCellHeight = font.mCellHeight;
	mLineHeight = font.mLineHeight;
	mItalicAngle = font.mItalicAngle;
	mUnderlinePosition = font.mUnderlinePosition;
	mUnderlineThickness = font.mUnderlineThickness;
	
	mColor = color;
	mAlpha = alpha;

    NSColor *nsColor = color.createNSColor(alpha);

    mNSAttributes = [[NSDictionary alloc] initWithObjectsAndKeys:
					 font.getNSFont(), NSFontAttributeName,
                     nsColor, NSForegroundColorAttributeName,
					 nil];

    [nsColor release];
}



GrFontAttributes::~GrFontAttributes() noexcept {

	if (mNSAttributes != nil)
		[mNSAttributes release];
}
