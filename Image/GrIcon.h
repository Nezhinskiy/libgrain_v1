//
//  GrIcon.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.14.
//

#ifndef __GrIcon_h__
#define __GrIcon_h__


#include "GrOb.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrColor.h"



class GrIcon {

	friend class GrGraphicContext;
	
private:
	i32_t mWidth = 0;
	i32_t mHeight = 0;

	CGImageRef mImage = nil;
	CGImageRef mAltImage = nil;

	
public:
	GrIcon(const CGImageRef image, const CGImageRef altImage) noexcept;
	GrIcon(const GrIcon *icon) noexcept;
	~GrIcon() noexcept;

	
	r32_t getWidth() const noexcept { return mWidth; }
	r32_t getHeight() const noexcept { return mHeight; }

	GrRectd getRect() const noexcept { return GrRectd(0, 0, mWidth, mHeight); }
	GrVec2d getCenter() const noexcept { return GrVec2d(0.5 * mWidth, 0.5 * mHeight); }
	r64_t getCenterX() const noexcept { return 0.5 * mWidth; }
	r64_t getCenterY() const noexcept { return 0.5 * mHeight; }

	GrRectd getCenteredRect(const GrRectd &rect) const noexcept;
	
	static GrIcon *createFromFrameworkBundle(const char *fileName, const char *type) noexcept;
	static GrIcon *createFromMainkBundle(const char *fileName, const char *type) noexcept;
	static GrIcon *createFromBundle(const NSBundle *bundle, const char *fileName, const char *type) noexcept;
};



#endif  /* __GrIcon_h__ */
