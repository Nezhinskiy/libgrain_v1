//
//  GrImage.h
//  GrLib
//
//  Created by Roald Christesen on 11.11.15.
//

#ifndef __GrImage_h__
#define __GrImage_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrVec2.h"
#include "GrDimension.h"
#include "GrString.h"
#include "libraw/libraw.h"


class GrRGB;
class GrRGBRamp;
class GrRGBA;
class GrImage;
class GrGraphicContext;
class GrGradient;



class GrImageAccess {
	
private:
	const GrImage *mImage;
	GrColorModel mColorModel;
	GrDataType mDataType;
    i32_t mComponentCount;
	u16_t mPlaneCount;
	bool mUsable;

	u32_t mX;               // Current pixel x position
    u32_t mY;               // Current pixel y position
	u32_t mWidth;
	u32_t mHeight;
	i32_t mRegionX1;        // Start of region
	i32_t mRegionY1;
	i32_t mRegionX2;        // End of region
	i32_t mRegionY2;
	u32_t mRegionWidth;     // Dimension of region
	u32_t mRegionHeight;

	bool _mXLoopStart, _mYLoopStart;

	u8_t *_mPixelDataPtr;
	u8_t *_mCurrPtr;
	u32_t _mPixelDataStep;
	u32_t _mRowDataStep;
	u32_t _mPlaneDataStep;
	u32_t _mCompStep1;      // Component step
	u32_t _mCompStep2;
	u32_t _mCompStep3;
	
	u8_t *_mValuePtr_u8;
	r32_t *_mValuePtr_r32;

	r32_t _mComponentValues_r32[4];
    u8_t _mComponentValues_u8[4];

	void (GrImageAccess::*_mTransferWriteFunction)();
	void (GrImageAccess::*_mTransferReadFunction)();

	
public:
	GrImageAccess(GrImage *image, r32_t *transferPtr = nullptr);
	GrImageAccess(NSBitmapImageRep *bitmapRep);
	
	void undefine();
	
	bool isUsable() { return mUsable; }

	u32_t x() { return mX; }
	u32_t y() { return mY; }
    u32_t width() { return mWidth; }
    u32_t height() { return mHeight; }
    void pos(GrVec2i &pos) { pos.mX = mX; pos.mY = mY; }
    u32_t regionWidth() { return mRegionWidth; }
    u32_t regionHeight() { return mRegionHeight; }

    r32_t xFactor() { return mRegionWidth > 0 ? (r32_t)(mX - mRegionX1) / (mRegionWidth - 1) : 1; }
	r32_t yFactor() { return mRegionHeight > 0 ? (r32_t)(mY - mRegionY1) / (mRegionHeight - 1) : 1; }
	u16_t planeCount() { return mPlaneCount; }

    bool isOddRow() { return y() & 0x1; };
    bool isEvenRow() { return !(y() & 0x1); };

    bool setX(u32_t x) { return setPos(x, y()); }
    bool setY(u32_t y) { return setPos(x(), y); }
	bool setPos(u32_t x, u32_t y);
    bool setPos(const GrImageAccess &imageAccess) { return setPos(imageAccess.mX, imageAccess.mY); }
    bool setPos(const GrVec2i &pos) { return setPos(pos.mX, pos.mY); }
	void resetRegion();
	void setRegion(i32_t x, i32_t y, u32_t width, u32_t height);
    void setRegion(const GrRecti &rect) { setRegion(rect.mX, rect.mY, rect.mWidth, rect.mHeight); }
    bool stepX();
	bool stepY();
    
	void setTransferPtr_u8(u8_t *ptr);
	void setTransferPtr_r32(r32_t *ptr);
	
	u8_t *ptrAt(i32_t x, i32_t y);
	u8_t *ptrAt(i32_t x, i32_t y, i16_t planeIndex);

	void read();
	void write();
    void readInterpolated(GrVec2d pos);

	void setRGB(const GrVec2d &pos, const GrRGB &rgbColor, r32_t alpha = 1) noexcept;

	void invert();

private:
	void _updatePtr();

	void _transfer_dummy();

	void _transfer_r1_u8_to_u8();
	void _transfer_r1_u16_to_u8();
	void _transfer_r1_r32_to_u8();
    void _transfer_r2_u8_to_u8();
    void _transfer_r2_u16_to_u8();
    void _transfer_r2_r32_to_u8();
    void _transfer_r3_u8_to_u8();
	void _transfer_r3_u16_to_u8();
	void _transfer_r3_r32_to_u8();
	void _transfer_r4_u8_to_u8();
	void _transfer_r4_u16_to_u8();
	void _transfer_r4_r32_to_u8();
	
	void _transfer_r1_u8_to_r32();
	void _transfer_r1_u16_to_r32();
	void _transfer_r1_r32_to_r32();
    void _transfer_r2_u8_to_r32();
    void _transfer_r2_u16_to_r32();
    void _transfer_r2_r32_to_r32();
    void _transfer_r3_u8_to_r32();
	void _transfer_r3_u16_to_r32();
	void _transfer_r3_r32_to_r32();
	void _transfer_r4_u8_to_r32();
	void _transfer_r4_u16_to_r32();
	void _transfer_r4_r32_to_r32();
	
	void _transfer_w1_u8_to_u8();
	void _transfer_w1_u8_to_u16();
	void _transfer_w1_u8_to_r32();
    void _transfer_w2_u8_to_u8();
    void _transfer_w2_u8_to_u16();
    void _transfer_w2_u8_to_r32();
	void _transfer_w3_u8_to_u8();
	void _transfer_w3_u8_to_u16();
	void _transfer_w3_u8_to_r32();
	void _transfer_w4_u8_to_u8();
	void _transfer_w4_u8_to_u16();
	void _transfer_w4_u8_to_r32();
	
	void _transfer_w1_r32_to_u8();
	void _transfer_w1_r32_to_u16();
	void _transfer_w1_r32_to_r32();
    void _transfer_w2_r32_to_u8();
    void _transfer_w2_r32_to_u16();
    void _transfer_w2_r32_to_r32();
	void _transfer_w3_r32_to_u8();
	void _transfer_w3_r32_to_u16();
	void _transfer_w3_r32_to_r32();
	void _transfer_w4_r32_to_u8();
	void _transfer_w4_r32_to_u16();
	void _transfer_w4_r32_to_r32();
};



class GrImage : public GrRefOb {

	friend GrImageAccess;
	
public:
    
protected:

	GrColorModel mColorModel = GrColorModel::Undefined;
	GrDataType mDataType = GrDataType::Undefined;
	u32_t mWidth = 0;
	u32_t mHeight = 0;
	bool mFloatType = false;
	bool mHasAlpha = false;
	bool mInterleaved = false;
	bool mCompressed = false;
	u32_t _mIntMin = 0;
	u32_t _mIntMax = 0;
	r32_t _mFloatMin = 0.0f;
	r32_t _mFloatMax = 1.0f;
	u16_t _mBytesPerComponent = 0;
	u16_t _mBitsPerComponent = 0;
	u16_t _mBytesPerPixel = 0;
	u32_t _mPixelCount = 0;
	u16_t _mPlaneCount = 0;
	u16_t _mComponentsPerPixel = 0;
	size_t _mMemSize = 0;
	u32_t _mPixelDataStep = 0;
	u32_t _mRowDataStep = 0;
	u64_t *_mPixelData = nullptr;


    bool mGeoTiffMode = false;
    std::vector<GrVec3d> mTiePoints;        //!< Tie points, used for GeoTiff.
    bool mUseMinMaxInTypedTiff = false;
    r64_t mMinSampleValue = 0.0;
    r64_t mMaxSampleValue = 1.0;

	NSBitmapImageRep *_mNSBitmapRep = nil;
	CGContextRef _mCGContextRef = nullptr;
	CGImageRef _mCGImageRef = nullptr;
    
    
public:
    GrImage() noexcept {}
	GrImage(const GrImage *image) noexcept;
	GrImage(GrImage *image, u32_t width, u32_t height) noexcept;
    GrImage(GrImage *image, GrDimensiond dimension) noexcept;
    GrImage(u32_t width, u32_t height) noexcept;
	GrImage(GrColorModel colorModel, u32_t width, u32_t height, GrDataType dataType = GrDataType::Real32, bool interleaved = true) noexcept;
	GrImage(GrColorModel colorModel, GrDimensiond dimension, GrDataType dataType = GrDataType::Real32, bool interleaved = true) noexcept;
	GrImage(NSImage *nsImage, GrDataType dataType = GrDataType::Real32) noexcept;
	
	~GrImage() noexcept;

	
    virtual const char *className() const noexcept override { return "GrImage"; }

    virtual void print(FILE *stream = stdout) const override;

    static GrImage *createLumina(i32_t width, i32_t height) noexcept {
        return new GrImage(GrColorModel::Lumina, width, height, GrDataType::Real32);
    }

    static GrImage *createLuminaAlpha(i32_t width, i32_t height) noexcept {
        return new GrImage(GrColorModel::LuminaAlpha, width, height, GrDataType::Real32);
    }

    static GrImage *createRGB(i32_t width, i32_t height) noexcept {
        return new GrImage(GrColorModel::RGB, width, height, GrDataType::Real32);
    }

    static GrImage *createRGBA(i32_t width, i32_t height) noexcept {
        return new GrImage(GrColorModel::RGBA, width, height, GrDataType::Real32);
    }

    static GrImage *createRGBA(GrDimensiond dimension) noexcept {
        return createRGBA(std::round(dimension.mWidth), std::round(dimension.mHeight));
    }

    
    bool isUsable() const noexcept { return _mMemSize > 0 && _mPixelData; };
	bool hasAlpha() const noexcept { return mHasAlpha; }
	bool isFloat() const noexcept { return mFloatType; }
	bool isInterleaved() const noexcept { return mInterleaved; }
	
	static i32_t maxComponentCount() { return 4; }

    GrDataType dataType() const noexcept { return mDataType; }
	GrColorModel colorModel() const noexcept { return mColorModel; }
	
	u32_t width() const noexcept { return mWidth; }
	u32_t height() const noexcept { return mHeight; }
    GrDimensiond dimension() const noexcept { return GrDimensiond(mWidth, mHeight); }
    GrVec2d center() const noexcept { return GrVec2d(0.5 * mWidth, 0.5 * mHeight); }
    r32_t centerX() const noexcept { return mWidth * 0.5f; }
	r32_t centerY() const noexcept { return mHeight * 0.5f; }
	GrRectd rect() const noexcept { return GrRectd(mWidth, mHeight); }
    GrRectd recti() const noexcept { return GrRecti(mWidth, mHeight); }

	i32_t pixelCount() const noexcept { return _mPixelCount; }
	i32_t totalComponentCount() const noexcept { return _mPixelCount * _mComponentsPerPixel; }
	i32_t planeCount() const noexcept { return _mPlaneCount; }
    i32_t componentCount() const noexcept { return _mComponentsPerPixel; }
	u16_t bytesPerComponent() const noexcept { return _mBytesPerComponent; }
	u16_t bitsPerComponent() const noexcept { return _mBitsPerComponent; }
	u16_t bitsPerPixel() const noexcept { return _mComponentsPerPixel * _mBitsPerComponent; }
	u16_t bytesPerPixel() const noexcept { return _mBytesPerPixel; }
	u32_t bytesPerRow() const noexcept {
		if (mInterleaved)
			return _mComponentsPerPixel * mWidth * _mBytesPerComponent;
		else
			return _mBytesPerComponent * mWidth;
	}
	u16_t componentsPerPixel() const noexcept { return _mComponentsPerPixel; }
	u32_t pixelDataStep() const noexcept { return _mPixelDataStep; };
	u32_t rowDataStep() const noexcept { return _mRowDataStep; };
	size_t memSize() const noexcept { return _mMemSize; };
	
	u8_t *pixelDataPtr() { return (u8_t*)_mPixelData; }
    const u8_t *immutablePixelDataPtr() const { return (u8_t*)_mPixelData; }
//	u8_t *ptrAt(i32_t x, i32_t y);	TODO: implement
    

	r32_t aspectRatio() const { return mHeight > 0 ? (r32_t)mWidth / (r32_t)mHeight : 1; }

    
    void setGeoTiffMode() noexcept { mUseMinMaxInTypedTiff = true; }
    bool isGeoTiffMode() const noexcept { return mUseMinMaxInTypedTiff; }

    void addTiePoint(const GrVec3d &rasterPos, const GrVec3d &modelPos) noexcept {
        try {
            mTiePoints.push_back(rasterPos);
            mTiePoints.push_back(modelPos);
        }
        catch (const std::exception &e) {
            // Todo: Message to app
        }
    }

    void tiePoint(i32_t index, GrVec3d &rasterPos, GrVec3d &modelPos) const noexcept {
        rasterPos = mTiePoints[index * 2];
        modelPos = mTiePoints[index * 2 + 1];
    }

    i32_t tiePointCount() const noexcept { return (i32_t)mTiePoints.size() / 2; }

    void setSampleValueRange(r64_t min, r64_t max) noexcept {
        mMinSampleValue = min;
        mMaxSampleValue = max;
        mUseMinMaxInTypedTiff = true;
    }
    
    r64_t minSampleValue() const noexcept { return mMinSampleValue; }
    r64_t maxSampleValue() const noexcept { return mMaxSampleValue; }

    
    CGBitmapInfo cgBitmapInfo() const noexcept;
	CGImageRef cgImageRef() const noexcept { return _mCGImageRef; }

	
	bool sameSize(const GrImage *image) const noexcept;
	bool sameFormat(const GrImage *image) const noexcept;

	
	bool beginDrawing() noexcept;
	void endDrawing() noexcept;
	bool graphicContext(GrGraphicContext *outGraphicContext) noexcept;


	void clear() noexcept;
    void clear(const GrRGB &color) noexcept;
    void clear(const GrRGBA &color) noexcept;
	void clear(r32_t c0, r32_t c1, r32_t c2, r32_t c3) noexcept;

    bool copyData(GrImage *image);

	void fillVerticalGradient(GrGradient *gradient, r32_t distribution) noexcept;
	void fillHueWheelRect(r32_t saturation = 1, r32_t value = 0.7f) noexcept;
	void fillAudioLocationRect(const GrRGBRamp &colorRamp) noexcept;

    gr_err_t drawImage(GrImage *image, const GrRectd &rect) noexcept;
    gr_err_t drawImage(GrImage *image) noexcept;

    
	void flipHorizontal() noexcept;
	void flipVertical() noexcept;

    
    gr_err_t convolution(i32_t channel, const GrDimensioni &kernelSize, const r32_t *kernelData, GrImage &outImage) noexcept;
    void floodFill(const GrVec2i &pos, const GrRGB &color, GrImage &outImage) noexcept;

    
    GrImage *extractRegion(const GrRecti &region) noexcept;
    gr_err_t downscale(GrImage *desImage) noexcept;


	NSBitmapImageRep *createNSBitmapImageRep();
	NSBitmapImageRep *createNSBitmapImageRep(i16_t bitsPerSample);
	bool copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep);
	bool copyFromNSBitmapImageRep(NSBitmapImageRep *bitmapRep);

	bool _formatChanged() noexcept;


    
    gr_err_t writeTiff(const GrString &filePath, i16_t bitsPerSample = 8);
    gr_err_t writeTypedTiff(const GrString &filePath, GrDataType dataType = GrDataType::Undefined, bool dropAlpha = false);
    gr_err_t writePng(const GrString &filePath, i16_t bitsPerSample = 8);
    gr_err_t writeJpg(const GrString &filePath, i16_t bitsPerSample = 8);

    
    static GrImage *createFromFile(const GrString &filePath, GrDataType dataType);
    static GrImage *createFromRawFile(const GrString &filePath, GrDataType dataType = GrDataType::Real32);
      
    
/* TODO: Metal
	GLenum glGetType();
	GLenum glGetFormat();
	bool glTexture(GLenum textureUnitID, bool initMode);
*/
    

private:
	void _set(GrColorModel colorModel, u32_t width, u32_t height, GrDataType dataType, bool interleaved);
	
	void _malloc();
	void _free();
};


	
#endif  /* __GrImage_h__ */
