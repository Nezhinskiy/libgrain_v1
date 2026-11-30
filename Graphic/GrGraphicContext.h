//
//  GrGraphicContext.h
//  GrLib
//
//  Created by Roald Christesen on 03.05.16.
//

#ifndef __GrGraphicContext_h__
#define __GrGraphicContext_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrMat3.h"
#include "GrRGBA.h"
#include "GrRect.h"
#include "GrDimension.h"
#include "GrLine.h"



class GrBezier;
class GrCatmullRomCurve;
class GrRGB;
class GrRGBA;
class GrFont;
class GrIcon;
class GrGradient;
class GrGraphicPath;
class GrGraphicPathSplitParam;
class GrView;
class GrImage;
class GrComponent;
class GrString;



class GrGraphicContext {

	friend class GrImage;
	
public:
	
	enum class BlendMode {
		Normal = 0,
		Multiply,
		Screen,
		Overlay,
		Darken,
		Lighten,
		ColorDodge,
		ColorBurn,
		SoftLight,
		HardLight,
		Difference,
		Exclusion,
		Hue,
		Saturation,
		Color,
		Luminosity,
		Clear,
		Copy,
		SourceIn,
		SourceOut,
		SourceAtop,
		DestinationOver,
		DestinationIn,
		DestinationOut,
		DestinationAtop,
		XOR,
		PlusDarker,
		PlusLighter,
		
		Last = PlusLighter
	};
    
    enum class DrawMode {
        Undefined = -1,
        Fill = 0,
        Stroke = 1,
        FillStroke = 2,
        StrokeFill = 3
    };

	
protected:

	bool mFlipped = true;
	r64_t mWidth = 0.0;
	r64_t mHeight = 0.0;
	i32_t mSaveDepth = 0;		// Depth of context state saving

    r64_t mLastX = 0.0;
    r64_t mLastY = 0.0;
    
    GrRGBA mFillColor;
    GrRGBA mStrokeColor;
    
    bool mBeginEndMode = false;
    GrImage *mImage = nullptr;
    GrComponent *mComponent = nullptr;

	NSGraphicsContext *mNSGraphicsContext = nil;
	CGContextRef mCGContext = nullptr;		// Core Graphics Context
	CGColorSpaceRef mCGColorSpace = nullptr;

	
public:
	GrGraphicContext(GrComponent *component) noexcept;
	GrGraphicContext(GrImage *image) noexcept;
	~GrGraphicContext() noexcept;
    
    void _init() noexcept;

    
    static GrGraphicContext *beginDrawing(GrView *view, GrImage *image, GrDimensiond &outDimension) noexcept;
    void endDrawing() noexcept;
    GrImage *image() noexcept { return mImage; }
    GrComponent *component() noexcept { return mComponent; }

    const bool isValid() noexcept { return mCGContext != nullptr; }
	void save() noexcept { CGContextSaveGState(mCGContext); mSaveDepth++; }
	void restore() noexcept { if (mSaveDepth > 0) { CGContextRestoreGState(mCGContext); mSaveDepth--; } }

	CGContextRef cgContext() const noexcept { return mCGContext; }
	CGColorSpaceRef cgColorSpace() const noexcept { return mCGColorSpace; }
	
	void setAlpha(r32_t alpha) const noexcept { CGContextSetAlpha(mCGContext, alpha); }
	void opaque() const noexcept { CGContextSetAlpha(mCGContext, 1); }

	void setFillClearColor() noexcept { setFillColor(1, 0); }
	void setFillColor(const GrRGB &color, r32_t alpha = 1) noexcept;
	void setFillColor(const GrRGBA &color) noexcept;
	void setFillColor(r32_t r, r32_t g, r32_t b, r32_t alpha = 1) noexcept;
	void setFillColor(r32_t v, r32_t alpha = 1) noexcept { setFillColor(v, v, v, alpha); }
	void setStrokeColor(const GrRGB &color, r32_t alpha = 1) noexcept;
	void setStrokeColor(const GrRGBA &color) noexcept;
	void setStrokeColor(r32_t r, r32_t g, r32_t b, r32_t alpha = 1) noexcept;
	void setStrokeColor(r32_t v, r32_t alpha = 1) noexcept { setStrokeColor(v, v, v, alpha); }
	void setDrawColor(const GrRGB &color, r32_t alpha = 1) noexcept;
	void setDrawColor(const GrRGBA &color) noexcept;
	void setDrawColor(r32_t r, r32_t g, r32_t b, r32_t alpha = 1) noexcept;
	void setDrawColor(r32_t v, r32_t alpha = 1) noexcept { setDrawColor(v, v, v, alpha); }

	void setStrokeWidth(r64_t width) const noexcept { CGContextSetLineWidth(mCGContext, width); }
	void setStrokeMiterLimit(r64_t limit) const noexcept { CGContextSetMiterLimit(mCGContext, limit); }
	
	void setStrokeJoinStyle(GrStrokeJoinStyle join) const noexcept { CGContextSetLineJoin(mCGContext, (CGLineJoin)join); }
	void setStrokeCapStyle(GrStrokeCapStyle cap) const noexcept { CGContextSetLineCap(mCGContext, (CGLineCap)cap); }
	void setStrokeDash(r64_t length, r64_t gap) const noexcept {
		CGFloat lengths[2] = { length, gap };
		CGContextSetLineDash(mCGContext, 0.0, lengths, 2);
	}

	void setStrokeSolid() const noexcept { CGContextSetLineDash(mCGContext, 0, NULL, 0); }
	
	void setBlendMode(BlendMode blendMode) const noexcept {
		static CGBlendMode cgModes[] = {
			kCGBlendModeNormal,
			kCGBlendModeMultiply,
			kCGBlendModeScreen,
			kCGBlendModeOverlay,
			kCGBlendModeDarken,
			kCGBlendModeLighten,
			kCGBlendModeColorDodge,
			kCGBlendModeColorBurn,
			kCGBlendModeSoftLight,
			kCGBlendModeHardLight,
			kCGBlendModeDifference,
			kCGBlendModeExclusion,
			kCGBlendModeHue,
			kCGBlendModeSaturation,
			kCGBlendModeColor,
			kCGBlendModeLuminosity,
			kCGBlendModeClear,
			kCGBlendModeCopy,
			kCGBlendModeSourceIn,
			kCGBlendModeSourceOut,
			kCGBlendModeSourceAtop,
			kCGBlendModeDestinationOver,
			kCGBlendModeDestinationIn,
			kCGBlendModeDestinationOut,
			kCGBlendModeDestinationAtop,
			kCGBlendModeXOR,
			kCGBlendModePlusDarker,
			kCGBlendModePlusLighter
		};
		
		if (blendMode < BlendMode::Normal || blendMode > BlendMode::Last)
			blendMode = BlendMode::Normal;
		CGContextSetBlendMode(mCGContext, cgModes[(i32_t)blendMode]);
	}
	

	void enableAliasing() const noexcept { CGContextSetAllowsAntialiasing(mCGContext, true); };
	void disableAliasing() const noexcept { CGContextSetAllowsAntialiasing(mCGContext, false); };
	void enableFontSmoothing() const noexcept { CGContextSetShouldSmoothFonts(mCGContext, true); };
	void disableFontSmoothing() const noexcept { CGContextSetShouldSmoothFonts(mCGContext, false); };
	void enableFontSubpixelQuantization() const noexcept { CGContextSetShouldSubpixelQuantizeFonts(mCGContext, true); };
	void disableFontSubpixelQuantization() const noexcept { CGContextSetShouldSubpixelQuantizeFonts(mCGContext, false); };

	//
	
	void setTextMatrix(r64_t a, r64_t b, r64_t c, r64_t d, r64_t tx, r64_t ty) const noexcept;
	
	void scale(r64_t originX, r64_t originY, r64_t scale) const noexcept;
	void scale(const GrVec2d &origin, r64_t scale) const noexcept;
	void scale(const GrRectd &rect, r64_t scale) const noexcept;

	
	// Path

	void beginPath() const noexcept { CGContextBeginPath(mCGContext); }
	void moveToPoint(r64_t x, r64_t y) noexcept;
	void moveToPoint(const GrVec2d &point) noexcept;
	void lineToPoint(r64_t x, r64_t y) noexcept;
	void lineToPoint(const GrVec2d &point) noexcept;
	void curveToPoint(r64_t c1x, r64_t c1y, r64_t c2x, r64_t c2y, r64_t x, r64_t y) noexcept;
	void curveToPoint(const GrVec2d &control1, const GrVec2d &control2, const GrVec2d &point) noexcept;
    void curveToPoint(r64_t cx, r64_t cy, r64_t x, r64_t y) noexcept;
	void closePath() noexcept { CGContextClosePath(mCGContext); }
	
	void fillPath() const noexcept { CGContextFillPath(mCGContext); }
	void fillPathEvenOdd() const noexcept { CGContextEOFillPath(mCGContext); }
	void strokePath() const noexcept { CGContextStrokePath(mCGContext); }
	void drawPath() const noexcept { CGContextDrawPath(mCGContext, kCGPathFillStroke); }


	void addPath(GrGraphicPath *path) noexcept;
	void addPath(GrGraphicPath *path, const GrGraphicPathSplitParam &splitParam) noexcept;

	void addRectPath(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void addRectPath(const GrRectd &rect) noexcept;

	bool addFramePath(const GrRectd &rect, r64_t top, r64_t right, r64_t bottom, r64_t left) noexcept;
	
	
	void addOvalPath(const GrRectd &rect) noexcept;
	void addCirclePath(r64_t x, r64_t y, r64_t radius) noexcept;
	void addCirclePath(const GrVec2d &center, r64_t radius) noexcept;


	void addRoundBarPath(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void addRoundBarPath(const GrRectd &rect) noexcept;
	
	void addRoundRectPath(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept;
	void addRoundRectPath(const GrRectd &rect, r64_t radius) noexcept;

	void addRoundRectPath(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	void addRoundRectPath(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	
	void addRingPath(const GrVec2d &center, r64_t innerRadius, r64_t outerRadius, r64_t angle, r64_t span) noexcept;
	
	
	void addTrianglePath(r64_t x, r64_t y, r64_t width, r64_t height, GrDirection direction) noexcept;
	void addTrianglePath(const GrRectd &rect, GrDirection direction) noexcept;

    void addPolygonPath(i32_t pointCount, const GrVec2d *points) noexcept;


	// Line
	
	void strokeLine(r64_t x1, r64_t y1, r64_t x2, r64_t y2) noexcept;
	void strokeLine(const GrVec2d &point1, const GrVec2d &point2) noexcept;
    void strokeLineXZ(const GrVec3d &point1, const GrVec3d &point2) noexcept;
    void strokeLineXY(const GrVec3d &point1, const GrVec3d &point2) noexcept;
	void strokeLine(const GrLined &line) noexcept;
    void strokeHorizontalLine(r64_t x1, r64_t x2, r64_t y) noexcept;
    void strokeVerticalLine(r64_t x, r64_t y1, r64_t y2) noexcept;
	void strokeHorizontalConnection(const GrVec2d &startPoint, const GrVec2d &endPoint) noexcept;

	
	// Bezier
	
	void strokeBezier(const GrBezier &bezier) noexcept;

    
    // CutmullRomCurve
    
    void strokeCatmullRomCurve(const GrCatmullRomCurve &catmullRomCurve, i32_t resolution = 1000) noexcept;

    
	// Rect
	
	void fillRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void fillRect(const GrRectd &rect) noexcept;
	void fillRect(const GrRectd &rect, r64_t radius) noexcept;
	void fillRoundBar(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void fillRoundBar(const GrRectd &rect) noexcept;
	void fillRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept;
	void fillRoundRect(const GrRectd &rect, r64_t radius) noexcept;
	void fillRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	void fillRoundRect(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	
	void fillFrame(const GrRectd &rect, r64_t size) noexcept;
	void fillFrame(const GrRectd &rect, r64_t width, r64_t height) noexcept;
	void fillFrame(const GrRectd &rect, r64_t top, r64_t right, r64_t bottom, r64_t left) noexcept;

	void strokeRoundBar(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void strokeRoundBar(const GrRectd &rect) noexcept;

	void strokeRect(r64_t x, r64_t y, r64_t width, r64_t height) noexcept;
	void strokeRect(const GrRectd &rect) noexcept;
	void strokeRect(const GrRectd &rect, r64_t offset) noexcept;
	void strokeRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius) noexcept;
	void strokeRoundRect(const GrRectd &rect, r64_t radius) noexcept;
	void strokeRoundRect(r64_t x, r64_t y, r64_t width, r64_t height, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	void strokeRoundRect(const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4) noexcept;
	

	// Triangle

	void fillTriangle(const GrRectd &rect, GrDirection direction) noexcept;

    
    // Polygon

    void fillPolygon(i32_t pointCount, const GrVec2d *points) noexcept;

    
	// Oval/Circle

	void fillOval(const GrRectd &rect) noexcept;
	void strokeOval(const GrRectd &rect) noexcept;
	void fillCircle(const GrRectd &rect) noexcept;
	void fillCircle(const GrRectd &rect, r64_t minRadius, r64_t maxRadius) noexcept;
	void fillCircle(r64_t x, r64_t y, r64_t radius) noexcept;
	void fillCircle(const GrVec2d &center, r64_t radius) noexcept;
	void strokeCircle(r64_t x, r64_t y, r64_t radius) noexcept;
	void strokeCircle(const GrVec2d &center, r64_t radius) noexcept;
	void fillRing(const GrVec2d &center, r64_t innerRadius, r64_t outerRadius, r64_t angle, r64_t span) noexcept;

	void fillColorWheel(const GrVec2d &center, r64_t outerRadius, r64_t innerRadius) noexcept;
	void fillAudioLocationControl(const GrVec2d &center, r64_t radius) noexcept;

	
	// Image
	
	void drawImage(GrImage *image, const GrRectd &rect, r32_t alpha = 1.0f) noexcept;

	
	// Icon
	
	void drawIcon(const GrIcon *icon, const GrRectd &rect, r32_t alpha) noexcept;
	void drawIcon(const GrIcon *icon, const GrRectd &rect, const GrRGB &color, r32_t alpha) noexcept;
	void drawIconInCircle(const GrIcon *icon, const GrVec2d &center, r64_t radius, const GrRGB &bgColor, const GrRGB &iconColor, const GrRGB &borderColor, r64_t borderWidth, r32_t bgAlpha, r32_t borderAlpha, r32_t iconAlpha) noexcept;
	void drawIconInRoundRect(const GrIcon *icon, const GrRectd &rect, r64_t radius1, r64_t radius2, r64_t radius3, r64_t radius4, const GrRGB &bgColor, const GrRGB &iconColor, const GrRGB &borderColor, r64_t borderWidth, r32_t bgAlpha, r32_t borderAlpha, r32_t iconAlpha) noexcept;

	
	// Text	

    GrRectd textBounds(const GrString &string, const GrFont *font) const noexcept;
    GrRectd textBounds(const char *text, const GrFont *font) const noexcept;

    void drawText(const GrString &string, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;
    void drawText(const char *text, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;
    void drawTextInt(i32_t value, const GrVec2d &pos, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;

    r64_t drawTextInRect(const GrString &string, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;
	r64_t drawTextInRect(const char *text, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;
	r64_t drawTextIntInRect(i32_t value, const GrRectd &rect, GrAlignment alignment, const GrFont *font, const GrRGB &color, r32_t alpha = 1.0f) const noexcept;

    void drawDebugText(const char *text, GrVec2d &pos, i32_t spacing = 2) noexcept;
	void drawDebugInt32(const char *label, i32_t value, GrVec2d &pos, i32_t spacing = 2) noexcept;
	void drawDebugReal32(const char *label, r32_t value, GrVec2d &pos, i32_t spacing = 2) noexcept;

	void addTextPath(const char *text, const GrFont *font) const noexcept;

	
	// Clip
	
	void clipPath() noexcept { CGContextClip(mCGContext); }
	void clipPathEvenOdd() noexcept { CGContextEOClip(mCGContext); }
	void clipRect(const GrRectd &rect) noexcept;
	void clipOval(const GrRectd &rect) noexcept;
	void clipCircle(r64_t x, r64_t y, r64_t radius) noexcept;
	void clipCircle(const GrVec2d &center, r64_t radius) noexcept;
	GrRectd clipBounds() noexcept;
    void resetClip() noexcept { CGContextResetClip(mCGContext); }
    
	
	// Transformations
	
	void rotate(r64_t angle) noexcept { CGContextRotateCTM(mCGContext, angle * M_PI / 180.0); }
	void scale(r64_t s) noexcept { CGContextScaleCTM(mCGContext, s, s); }
	void scale(r64_t sx, r64_t sy) noexcept { CGContextScaleCTM(mCGContext, sx, sy); }
    void scaleCentered(r64_t s, GrVec2d center) noexcept {
        translate(center);
        scale(s);
        translate(-center);
    }
    
	void translate(r64_t tx, r64_t ty) noexcept { CGContextTranslateCTM(mCGContext, tx, ty); }
    void translate(const GrVec2d &pos) noexcept { CGContextTranslateCTM(mCGContext, pos.mX, pos.mY); }
	void affineTransform(const GrMat3d &matrix) noexcept;
	
	
	//

	void drawHorizontalKeyboard(i16_t lowPitch, i16_t highPitch, i16_t markedPitch, r64_t beginFreq, r64_t endFreq, r64_t minX, r64_t maxX, r64_t y0, r64_t y1, const GrRGB &lightColor, const GrRGB &darkColor, const GrRGB &bgColor, const GrRGB &markColor, r32_t alpha) noexcept;
};



#endif  /* __GrGraphicContext_h__ */
