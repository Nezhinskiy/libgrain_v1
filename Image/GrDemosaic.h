//
//  GrDemosaic.h
//  GrLib
//
//  Created by Roald Christesen on 13.03.13.
//  Copyright 2012 __MyCompanyName__. All rights reserved.
//

#ifndef __GrDemosaic_h__
#define __GrDemosaic_h__


#include "GrImage.h"


class GrImage;


#define GRAIN_CFA_PIXEL_LOOP_X	for (i32_t xi = loop.xStart; xi <= loop.xEnd; xi += loop.xStep)
#define GRAIN_CFA_PIXEL_LOOP_Y	for (i32_t yi = loop.yStart; yi <= loop.yEnd; yi += loop.yStep)



class GrCFAPixelLoop
{
public:
    i16_t patternType;
	bool isBayerPattern;
	
    i16_t mode;
    i32_t width, height;
    i32_t xBorder, yBorder;
	
	
	bool useRedRow;
	bool useBlueRow;
	bool useRedCol;
	bool useBlueCol;
	bool useBothAtRedRows;
	bool useBothAtBlueRows;
	
	bool lastRowIsRed;
	bool lastRowIsBlue;
	bool lastRowUsed;
	
	bool oddWidth;
	bool evenWidth;
	bool oddHeight;
	bool evenHeight;
	
	bool usedG_R;
	bool usedR;
	bool usedB;
	bool usedG_B;
	
	bool useEvenRow;
	bool useOddRow;
	bool useEvenColAtEvenRow;
	bool useOddColAtEvenRow;
	bool useEvenColAtOddRow;
	bool useOddColAtOddRow;

	
    i32_t yStart;
    i32_t yEnd;
    i32_t yStep;

	i32_t xStart;
    i32_t xEnd;
    i32_t xStep;
	bool oddRow;
	bool redRow;
	

	
    i32_t xStarts[2];
    i32_t xEnds[2];
    i32_t xSteps[2];
	
	
	
    i16_t pixelTypes[2][2];
    i16_t rowPixelTypes[2];
	

public:
	bool set(i16_t patternType, i16_t mode, i32_t width, i32_t height, i32_t xBorder, i32_t yBorder);
	bool set(i16_t patternType, i16_t mode, i32_t width, i32_t height, GrRecti *region);
	void biggerStep(i32_t factor);
	bool isRedRow(i32_t y);
	bool isBlueRow(i32_t y);
    i16_t isGreenPixel(i32_t x, i32_t y);
    i16_t getPixelType(i32_t x, i32_t y);
	void getPixelTypesForRow(i32_t y, i16_t *result);
	
	void startRow(i32_t y);
	
	void writeLog(const char *name = nullptr, FILE *stream = stdout);
};





class GrCFACorrection
{
public:
	enum
	{
		RED = 0,
		GREEN,
		BLUE
	};

public:
	r32_t scale[3];
    r32_t min[3];
    r32_t max[3];
	
public:
    GrCFACorrection(r32_t rawMaxLevel, GrRGB *cfaMin, GrRGB *cfaMax);
    r32_t lookUp(i16_t channelIndex, r32_t value);
};





class GrDemosaic
{
public:
//	unsigned filters;

    i32_t width;
    i32_t height;
	i16_t cfaPattern;

    i32_t ot3[3 * 3];
    i32_t ot5[5 * 5];
    i32_t ot7[7 * 7];

	unsigned colors;
	
	float (*image)[4];
	float (*image2)[3];
	float (*image3)[3];
	
public:
    GrDemosaic();
	~GrDemosaic();

	void setUp(i16_t cfaPattern, i32_t width, i32_t height);
    i32_t getOffsets(i32_t windowWidth, i32_t windowHeight, i32_t *output);

	void demosaicPixelShift(GrImage *cfaImage, GrImage *output);
	void demosaicDCB(GrImage *cfaImage, GrImage *output);
	
	void nyquist(GrImage *image);
	void missingColorsInterpolation(GrImage *image);
	void demosaicRoald2(GrImage *cfaImage, GrImage *output);

	void dcbInterpolateRedAndBlue(GrImage *input, GrImage *output0, GrImage *output1);
	void dcbColor1(GrImage *input, GrImage *output0, GrImage *output1);
	void dcbDecide(GrImage *input0, GrImage *input1, GrImage *output);
	void dcbMap(GrImage *image, GrImage *dirMap);
	void dcbCorrection(GrImage *image, GrImage *dirMap);
	void dcbColor(GrImage *image);
	void dcbPP(GrImage *image);
	void dcbCorrection2(GrImage *image, GrImage *dirMap);
	void dcbRefinement(GrImage *image, GrImage *dirMap);

	void demosaicDCB2(GrImage *cfaImage, GrImage *output);

/*TODO:!!!!
	void dcb_hor(float (*image2)[3]);
	void dcb_color2(float (*image2)[3]);
	void dcb_ver(float (*image3)[3]);
	void dcb_color3(float (*image3)[3]);
	void dcb_decide(float (*image2)[3], float (*image3)[3]);
	void dcb_copy_to_buffer(float (*image2)[3]);
	void dcb_nyquist();
	void dcb_map();
	void dcb_correction();
	void dcb_color();
	void dcb_pp();
	void dcb_correction2();
	void dcb_restore_from_buffer(float (*image2)[3]);
	void dcb_refinement();
	void dcb_color_full();
*/	
	void my_colour_interpolate();
    
    void copyMosaicValues(GrImage *image, GrImage *cfaImage, i16_t cfaPattern);
    
    static bool cfaSimpleGreenInterpolation(GrImage *image, i16_t cfaPattern);
};

#endif
