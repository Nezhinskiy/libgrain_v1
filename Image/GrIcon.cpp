//
//  GrIcon.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.14.
//

#include "GrIcon.h"
#include "GrApp.h"
#include "GrRect.h"



GrIcon::GrIcon(const CGImageRef image, const CGImageRef altImage) noexcept {

	if (image != nil) {
		mWidth = (i32_t)CGImageGetWidth(image);
		mHeight = (i32_t)CGImageGetHeight(image);
	}

	mImage = image != nil ? CGImageCreateCopy(image) : nil;
	mAltImage = altImage != nil ? CGImageCreateCopy(altImage) : nil;
}



GrIcon::GrIcon(const GrIcon *icon) noexcept {
	
	if (icon) {
		mWidth = icon->mWidth;
		mHeight = icon->mHeight;

		mImage = icon->mImage != nil ? CGImageCreateCopy(icon->mImage) : nil;
		mAltImage = icon->mAltImage != nil ? CGImageCreateCopy(icon->mAltImage) : nil;
	}
}



GrIcon::~GrIcon() noexcept {
	
	if (mImage != nil)
		CGImageRelease(mImage);

	if (mAltImage != nil)
		CGImageRelease(mAltImage);
}



GrRectd GrIcon::getCenteredRect(const GrRectd &rect) const noexcept {
	
	return GrRectd(rect.centerX() - std::round(0.5 * mWidth),
				   rect.centerY() - std::round(0.5 * mHeight),
				   mWidth, mHeight);
}



GrIcon *GrIcon::createFromFrameworkBundle(const char *fileName, const char *type) noexcept {
	return GrIcon::createFromBundle(GrApp::nsFrameworkBundle(), fileName, type);
}



GrIcon *GrIcon::createFromMainkBundle(const char *fileName, const char *type) noexcept {
	return GrIcon::createFromBundle([NSBundle mainBundle], fileName, type);
}



GrIcon *GrIcon::createFromBundle(const NSBundle *bundle, const char *fileName, const char *type) noexcept {
	if (bundle == nil || !fileName || !type)
		return nullptr;

	GrIcon *icon = nullptr;

	if (bundle != nil && fileName && type) {

		NSString *filePath = [bundle pathForResource:[NSString stringWithUTF8String:fileName]
											  ofType:[NSString stringWithUTF8String:type]];
		CGDataProviderRef dataProvider = CGDataProviderCreateWithFilename([filePath UTF8String]);
		CGImageRef image = CGImageCreateWithPNGDataProvider(dataProvider, NULL, true, kCGRenderingIntentDefault);

		icon = new GrIcon(image, nil);
		CGImageRelease(image);
	}
	
	return icon;
}


