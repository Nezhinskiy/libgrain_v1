//
//  GrDemosaic.mm
//  GrLib
//
//  Created by Roald Christesen on 13.03.13.
//  Copyright 2013 __MyCompanyName__. All rights reserved.
//

#include "GrDemosaic.h"
#include "Gr.h"
#include "GrRect.h"
#include "GrRGB.h"



bool GrCFAPixelLoop::set(i16_t patternType, i16_t mode, i32_t width, i32_t height, i32_t xBorder, i32_t yBorder)
{
	if (!(mode & 0xF))
		return false;


	this->patternType = patternType;
	this->mode = mode;
	this->width = width;
	this->height = height;
	this->xBorder = xBorder;
	this->yBorder = yBorder;

		
	// Default state
	
	yStart = 0;
	yEnd = 0;
	yStep = 1;
	
	xStarts[0] = 0;
	xStarts[1] = 0;
	xEnds[0] = 0;
	xEnds[1] = 0;
	xSteps[0] = 1;
	xSteps[1] = 1;
	

	
	// CFA category

	isBayerPattern = patternType >= Gr::CFA_PATTERN_FIRST_BAYER && patternType <= Gr::CFA_PATTERN_LAST_BAYER;


	// Flags known for att pattern types

	useRedRow = mode & Gr::CFA_PIXEL_ROW_R;
	useBlueRow = mode & Gr::CFA_PIXEL_ROW_B;
	useRedCol = mode & Gr::CFA_PIXEL_COL_R;
	useBlueCol = mode & Gr::CFA_PIXEL_COL_B;
	useBothAtRedRows = (mode & Gr::CFA_PIXEL_ROW_R) == Gr::CFA_PIXEL_ROW_R;
	useBothAtBlueRows = (mode & Gr::CFA_PIXEL_ROW_B) == Gr::CFA_PIXEL_ROW_B;
	

	// yStep for all pattern types is known now
	
	yStep = useRedRow && useBlueRow ? 1 : 2;

	
	// Helper flags
	
	oddWidth = width & 1;
	evenWidth = !oddWidth;
	oddHeight = height & 1;
	evenHeight = !oddHeight;
	
	usedG_R = mode & Gr::CFA_PIXEL_G_R;
	usedR = mode & Gr::CFA_PIXEL_R;
	usedB = mode & Gr::CFA_PIXEL_B;
	usedG_B = mode & Gr::CFA_PIXEL_G_B;
	
	useEvenRow = false;
	useOddRow = false;
	useEvenColAtEvenRow = false;
	useOddColAtEvenRow = false;
	useEvenColAtOddRow = false;
	useOddColAtOddRow = false;
	
	
	
	// Row specific values

	switch (patternType)
	{
		case Gr::CFA_PATTERN_GRBG:
		case Gr::CFA_PATTERN_RGGB:
			lastRowIsRed = height & 1;
			lastRowIsBlue = !lastRowIsRed;
			lastRowUsed = (lastRowIsRed && useRedRow) || (lastRowIsBlue && useBlueRow);
			useEvenRow = useRedRow;
			useOddRow = useBlueRow;
			yStart = useRedRow ? 0 : 1;
			yEnd = lastRowUsed ? height - 1 : height - 2;
			xSteps[0] = useBothAtRedRows ? 1 : 2;
			xSteps[1] = useBothAtBlueRows ? 1 : 2;
			break;

		case Gr::CFA_PATTERN_GBRG:
		case Gr::CFA_PATTERN_BGGR:
			lastRowIsBlue = height & 1;
			lastRowIsRed = !lastRowIsBlue;
			lastRowUsed = (lastRowIsRed && useRedRow) || (lastRowIsBlue && useBlueRow);
			useEvenRow = useBlueRow;
			useOddRow = useRedRow;
			yStart = useBlueRow ? 0 : 1;
			yEnd = lastRowUsed ? height - 1 : height - 2;
			xSteps[0] = useBothAtBlueRows ? 1 : 2;
			xSteps[1] = useBothAtRedRows ? 1 : 2;
			break;

		default:
			return false;
	}


	
	switch (patternType)
	{
		case Gr::CFA_PATTERN_GRBG:
			xStarts[0] = usedG_R ? 0 : 1;
			xStarts[1] = usedB ? 0 : 1;
			xEnds[0] = (evenWidth & usedR) || (oddWidth & usedG_R) ? width - 1 : width - 2;
			xEnds[1] = (evenWidth & usedG_B) || (oddWidth & usedB) ? width - 1 : width - 2;
			useEvenColAtEvenRow = usedG_R;
			useOddColAtEvenRow = usedR;
			useEvenColAtOddRow = usedB;
			useOddColAtOddRow = usedG_B;
			pixelTypes[0][0] = Gr::CFA_G_R;
			pixelTypes[0][1] = Gr::CFA_R;
			pixelTypes[1][0] = Gr::CFA_B;
			pixelTypes[1][1] = Gr::CFA_G_B;
			break;
			
		case Gr::CFA_PATTERN_RGGB:
			xStarts[0] = usedR ? 0 : 1;
			xStarts[1] = usedG_B ? 0 : 1;
			xEnds[0] = (evenWidth & usedG_R) || (oddWidth & usedR) ? width - 1 : width - 2;
			xEnds[1] = (evenWidth & usedB) || (oddWidth & usedG_B) ? width - 1 : width - 2;
			useEvenColAtEvenRow = usedR;
			useOddColAtEvenRow = usedG_R;
			useEvenColAtOddRow = usedG_B;
			useOddColAtOddRow = usedB;
			pixelTypes[0][0] = Gr::CFA_R;
			pixelTypes[0][1] = Gr::CFA_G_R;
			pixelTypes[1][0] = Gr::CFA_G_B;
			pixelTypes[1][1] = Gr::CFA_B;
			break;

		case Gr::CFA_PATTERN_GBRG:
			xStarts[0] = usedG_B ? 0 : 1;
			xStarts[1] = usedR ? 0 : 1;
			xEnds[0] = (evenWidth & usedB) || (oddWidth & usedG_B) ? width - 1 : width - 2;
			xEnds[1] = (evenWidth & usedG_R) || (oddWidth & usedR) ? width - 1 : width - 2;
			useEvenColAtEvenRow = usedG_B;
			useOddColAtEvenRow = usedB;
			useEvenColAtOddRow = usedR;
			useOddColAtOddRow = usedG_R;
			pixelTypes[0][0] = Gr::CFA_G_B;
			pixelTypes[0][1] = Gr::CFA_B;
			pixelTypes[1][0] = Gr::CFA_R;
			pixelTypes[1][1] = Gr::CFA_G_R;
			break;

		case Gr::CFA_PATTERN_BGGR:
			xStarts[0] = usedB ? 0 : 1;
			xStarts[1] = usedG_R ? 0 : 1;
			xEnds[0] = (evenWidth & usedG_B) || (oddWidth & usedB) ? width - 1 : width - 2;
			xEnds[1] = (evenWidth & usedR) || (oddWidth & usedG_R) ? width - 1 : width - 2;
			useEvenColAtEvenRow = usedB;
			useOddColAtEvenRow = usedG_B;
			useEvenColAtOddRow = usedG_R;
			useOddColAtOddRow = usedR;
			pixelTypes[0][0] = Gr::CFA_B;
			pixelTypes[0][1] = Gr::CFA_G_B;
			pixelTypes[1][0] = Gr::CFA_G_R;
			pixelTypes[1][1] = Gr::CFA_R;
			break;
	}



	if (yStart < yBorder)
	{
		yStart = yBorder;
		if ((yStart & 1 && !useOddRow) || (!(yStart & 1) && !useEvenRow))
			yStart += 1;
	}

	if (yEnd > height - 1 - yBorder)
	{
		yEnd = height - 1 - yBorder;
		if ((yEnd & 1 && !useOddRow) || (!(yEnd & 1) && !useEvenRow))
			yEnd -= 1;
	}


	if (xStarts[0] < xBorder)
	{
		xStarts[0] = xBorder;
		if ((xStarts[0] & 1 && !useOddColAtEvenRow) || (!(xStarts[0] & 1) && !useEvenColAtEvenRow))
			xStarts[0] += 1;
	}

	if (xStarts[1] < xBorder)
	{
		xStarts[1] = xBorder;
		if ((xStarts[1] & 1 && !useOddColAtOddRow) || (!(xStarts[1] & 1) && !useEvenColAtOddRow))
			xStarts[1] += 1;
	}

	if (xEnds[0] > width - 1 - xBorder)
	{
		xEnds[0] = width - 1 - xBorder;
		if ((xEnds[0] & 1 && !useOddColAtEvenRow) || (!(xEnds[0] & 1) && !useEvenColAtEvenRow))
			xEnds[0] -= 1;
	}
	
	if (xEnds[1] > width - 1 - xBorder)
	{
		xEnds[1] = width - 1 - xBorder;
		if ((xEnds[1] & 1 && !useOddColAtOddRow) || (!(xEnds[1] & 1) && !useEvenColAtOddRow))
			xEnds[1] -= 1;
	}
	
	return true;
}



bool GrCFAPixelLoop::set(i16_t patternType, i16_t mode, i32_t width, i32_t height, GrRecti *region)
{
	bool result = set(patternType, mode, width, height, 0, 0);
	
	if (result && region != nullptr)
	{
		// Adjust for access to region only
		region->makeValidForArea(width, height);

		yStart = region->mY;
		yEnd   = region->mY + region->mHeight - 1;

        i32_t minX = region->mX;
        i32_t maxX = region->mX + region->mWidth - 1;

		for (i32_t i = 0; i < 2; i++)
		{
			if (xStarts[i] & 0x1)	// xStarts[i] is odd
				xStarts[i] = (!(minX & 0x1)) ? minX + 1 : minX;	// keep xStarts[i] at odd column
			else
				xStarts[i] = (minX & 0x1) ? minX + 1 : minX;	// keep xStarts[i] at even column

			if (xEnds[i] & 0x1)	// xEnds[i] is odd
				xEnds[i] = (!(maxX & 0x1)) ? maxX - 1 : maxX;	// keep xEnds[i] at odd column
			else
				xEnds[i] = (maxX & 0x1) ? maxX - 1 : maxX;	// keep xEnds[i] at even column
		}
	}

	return result;
}



void GrCFAPixelLoop::biggerStep(i32_t factor)
{
	if (factor < 1)
		return;

	xStep *= factor;
	yStep *= factor;
}



bool GrCFAPixelLoop::isRedRow(i32_t y)
{
	static const bool flags[4][2] = { { true, false }, { true, false }, { false, true }, { false, true } };

	if (!isBayerPattern)
		return false;

	return flags[patternType - Gr::CFA_PATTERN_FIRST_BAYER][y & 1];
}



bool GrCFAPixelLoop::isBlueRow(i32_t y)
{
	static const bool flags[4][2] = { { false, true }, { false, true }, { true, false }, { true, false } };
	
	if (!isBayerPattern)
		return false;
	
	return flags[patternType - Gr::CFA_PATTERN_FIRST_BAYER][y & 1];
}



i16_t GrCFAPixelLoop::isGreenPixel(i32_t x, i32_t y)
{
	return !(pixelTypes[y & 1][x & 1] & 0x1);
}



i16_t GrCFAPixelLoop::getPixelType(i32_t x, i32_t y)
{
	return pixelTypes[y & 1][x & 1];
}


void GrCFAPixelLoop::getPixelTypesForRow(i32_t y, i16_t *result)
{
	// result must be an array of size 2
	
	result[0] = getPixelType(0, y);
	result[1] = getPixelType(1, y);
}





void GrCFAPixelLoop::startRow(i32_t y)
{
	oddRow = y & 1;
	xStart = xStarts[oddRow];
	xEnd = xEnds[oddRow];
	xStep = xSteps[oddRow];
	redRow = isRedRow(y);

	getPixelTypesForRow(y, rowPixelTypes);
}



void GrCFAPixelLoop::writeLog(const char *name, FILE *stream)
{
	fprintf(stream, "%s\n", name != nullptr ? name : "GrainCFAPixelLoop");

	fprintf(stream, "   width, height: %d x %d\n", width, height);
	fprintf(stream, "   border: %d, %d\n", xBorder, yBorder);

	fprintf(stream, "   useRedRow: %d\n", useRedRow);
	fprintf(stream, "   useBlueRow: %d\n", useBlueRow);
	fprintf(stream, "   useRedCol: %d\n", useRedCol);
	fprintf(stream, "   useBlueCol: %d\n", useBlueCol);
	fprintf(stream, "   useBothAtRedRows: %d\n", useBothAtRedRows);
	fprintf(stream, "   useBothAtBlueRows: %d\n", useBothAtBlueRows);
	fprintf(stream, "   lastRowIsRed: %d\n", lastRowIsRed);
	fprintf(stream, "   lastRowIsBlue: %d\n", lastRowIsBlue);
	fprintf(stream, "   lastRowUsed: %d\n", lastRowUsed);

	fprintf(stream, "   oddWidth: %d\n", oddWidth);
	fprintf(stream, "   evenWidth: %d\n", evenWidth);
	fprintf(stream, "   oddHeight: %d\n", oddHeight);
	fprintf(stream, "   evenHeight: %d\n", evenHeight);

	fprintf(stream, "   usedG_R: %d\n", usedG_R);
	fprintf(stream, "   usedR: %d\n", usedR);
	fprintf(stream, "   usedB: %d\n", usedB);
	fprintf(stream, "   usedG_B: %d\n", usedG_B);

	fprintf(stream, "   useEvenRow: %d\n", useEvenRow);
	fprintf(stream, "   useOddRow: %d\n", useOddRow);
	fprintf(stream, "   useEvenColAtEvenRow: %d\n", useEvenColAtEvenRow);
	fprintf(stream, "   useOddColAtEvenRow: %d\n", useOddColAtEvenRow);
	fprintf(stream, "   useEvenColAtOddRow: %d\n", useEvenColAtOddRow);
	fprintf(stream, "   useOddColAtOddRow: %d\n", useOddColAtOddRow);

	fprintf(stream, "   yStart: %d\n", yStart);
	fprintf(stream, "   yEnd: %d\n", yEnd);
	fprintf(stream, "   yStep: %d\n", yStep);

	fprintf(stream, "   xStarts: %d, %d\n", xStarts[0], xStarts[1]);
	fprintf(stream, "   xEnds: %d, %d\n", xEnds[0], xEnds[1]);
	fprintf(stream, "   xSteps: %d, %d\n", xSteps[0], xSteps[1]);

	fprintf(stream, "   pixelTypes: %d, %d - %d, %d\n", pixelTypes[0][0], pixelTypes[0][1], pixelTypes[1][0], pixelTypes[1][1]);
}



#pragma mark -
#pragma mark GrCFACorrection


GrCFACorrection::GrCFACorrection(r32_t rawMaxLevel, GrRGB *cfaMin, GrRGB *cfaMax)
{
	scale[0] = (cfaMax->mData[0] - cfaMin->mData[0]) > 0.0f ? rawMaxLevel / (cfaMax->mData[0] - cfaMin->mData[0]) : 1.0f;
	scale[1] = (cfaMax->mData[1] - cfaMin->mData[1]) > 0.0f ? rawMaxLevel / (cfaMax->mData[1] - cfaMin->mData[1]) : 1.0f;
	scale[2] = (cfaMax->mData[2] - cfaMin->mData[2]) > 0.0f ? rawMaxLevel / (cfaMax->mData[2] - cfaMin->mData[2]) : 1.0f;
	
	min[0] = cfaMin->mData[0] / rawMaxLevel;
	min[1] = cfaMin->mData[1] / rawMaxLevel;
	min[2] = cfaMin->mData[2] / rawMaxLevel;

	max[0] = cfaMax->mData[0] / rawMaxLevel;
	max[1] = cfaMax->mData[1] / rawMaxLevel;
	max[2] = cfaMax->mData[2] / rawMaxLevel;
}



r32_t GrCFACorrection::lookUp(i16_t channelIndex, r32_t value)
{
	value = Gr::clampReal32((value - min[channelIndex]) * scale[channelIndex]);
	return GrColor::linear_to_sRGB(value);		// std::pow(value, gamma);
}







// TODO: clean up ...

#define SMALLEST_FLOAT	0.0001f

//#define FC(row,col) (filters >> ((((row) << 1 & 14) + ((col) & 1)) << 1) & 3)
#define FC(row,col) (_fcfc(row, col)) 
#define FORC(cnt) for (c=0; c < cnt; c++)
#define FORC3 FORC(3)
#define FORC4 FORC(4)
#define FORCC FORC(colors)

#define SQR(x) ((x)*(x))
//#define ABS(x) (((int)(x) ^ ((int)(x) >> 31)) - ((int)(x) >> 31))
#define LIM(x, min, max) GR_MAX((min),MIN((x),(max)))
#define ULIM(x, y, z) ((y) < (z) ? LIM(x,y,z) : LIM(x,z,y))
//#define SWAP(a,b) { a=a+b; b=a-b; a=a-b; }

int _fcfc(int row, int col);
int _cfaColorAtPixel(int row, int col);

int _fcfc(int row, int col)
{
	if (row & 0x1)
	{
		if (col & 0x1)
			return 1;
		else
			return 0;
	}
	else if (col & 0x1)
		return 0;
	return 1;
}


inline int _cfaColorAtPixel(int row, int col)
{
	if (row & 0x1)
	{
		if (col & 0x1)
			return 1;
		else
			return 2;
	}
	else if (col & 0x1)
		return 0;
	return 1;
}


GrDemosaic::GrDemosaic()
{
	cfaPattern = Gr::CFA_PATTERN_UNKNOWN;
	width = 0;
	height = 0;
}


GrDemosaic::~GrDemosaic()
{
}



void GrDemosaic::setUp(i16_t cfaPattern, i32_t width, i32_t height)
{
	this->cfaPattern = cfaPattern;
	this->width = width;
	this->height = height;

	getOffsets(3, 3, ot3);
	getOffsets(5, 5, ot5);
	getOffsets(7, 7, ot7);
}




i32_t GrDemosaic::getOffsets(i32_t windowWidth, i32_t windowHeight, i32_t *output)
{
    i32_t n = 0;
    i32_t *o = output;
	
	for (i32_t yi = -(windowHeight - 1) / 2; yi <= (windowHeight - 1) / 2; yi++)
	{
		for (i32_t xi = -(windowWidth - 1) / 2; xi <= (windowWidth - 1) / 2; xi++)
		{
			*o++ = (yi * width + xi);
			n++;
		}
	}
	
	return n;
}



/*
int GrDemosaic::fc(int row, int col)
{
	static const char filter[16][16] =
	{ { 2,1,1,3,2,3,2,0,3,2,3,0,1,2,1,0 },
		{ 0,3,0,2,0,1,3,1,0,1,1,2,0,3,3,2 },
		{ 2,3,3,2,3,1,1,3,3,1,2,1,2,0,0,3 },
		{ 0,1,0,1,0,2,0,2,2,0,3,0,1,3,2,1 },
		{ 3,1,1,2,0,1,0,2,1,3,1,3,0,1,3,0 },
		{ 2,0,0,3,3,2,3,1,2,0,2,0,3,2,2,1 },
		{ 2,3,3,1,2,1,2,1,2,1,1,2,3,0,0,1 },
		{ 1,0,0,2,3,0,0,3,0,3,0,3,2,1,2,3 },
		{ 2,3,3,1,1,2,1,0,3,2,3,0,2,3,1,3 },
		{ 1,0,2,0,3,0,3,2,0,1,1,2,0,1,0,2 },
		{ 0,1,1,3,3,2,2,1,1,3,3,0,2,1,3,2 },
		{ 2,3,2,0,0,1,3,0,2,0,1,2,3,0,1,0 },
		{ 1,3,1,2,3,2,3,2,0,2,0,1,1,0,3,0 },
		{ 0,2,0,3,1,0,0,1,1,3,3,2,3,2,2,1 },
		{ 2,1,3,2,3,1,2,1,0,3,0,2,0,2,0,2 },
		{ 0,3,1,0,0,2,0,3,2,1,3,1,1,3,1,3 } };
	
	if (filters != 1) return FC(row,col);
	return filter[(row) & 15][(col) & 15];
}
*/

/*
void GrDemosaic::border_interpolate (int border)
{
	unsigned row, col, y, x, f, c, sum[8];
	
	for (row=0; row < height; row++)
		for (col=0; col < width; col++) {
			if (col==border && row >= border && row < height-border)
				col = width-border;
			memset (sum, 0, sizeof sum);
			for (y=row-1; y != row+2; y++)
				for (x=col-1; x != col+2; x++)
					if (y < height && x < width) {
						f = fc(y,x);
						sum[f] += image[y*width+x][f];
						sum[f+4]++;
					}
			f = fc(row,col);
			FORCC if (c != f && sum[c+4])
				image[row*width+col][c] = sum[c] / sum[c+4];
		}
}
*/

/*
// interpolates green horizontally and saves it to image2
void GrDemosaic::dcb_hor(float (*a)[3])
{
	int row, col, u=width, v=2*u, indx;
	
	for (row=2; row < height-2; row++)
	{
		for (col=2+(FC(row,2)&1),indx=row*width+col; col < u-2; col+=2,indx+=2)
		{
			image2[indx][1] =  (image[indx+1][1] + image[indx-1][1])/2.0;
		}
	}
}
*/

/*
// missing R and B are interpolated horizontally and saved in image2
void GrDemosaic::dcb_color2(float (*a)[3])
{
	int row, col, c, d, u=width, indx;
	
	
	for (row=1; row < height-1; row++)
	{
		for (col=1+(FC(row,1) & 1), indx=row*width+col, c=2-_cfaColorAtPixel(row, col); col < u-1; col+=2, indx+=2)
		{
			image2[indx][c] = ( 
									4*image2[indx][1] 
									- image2[indx+u+1][1] - image2[indx+u-1][1] - image2[indx-u+1][1] - image2[indx-u-1][1] 
									+ image[indx+u+1][c] + image[indx+u-1][c] + image[indx-u+1][c] + image[indx-u-1][c] )/4.0;
		}
	}
	for (row=1; row<height-1; row++)
	{
		for (col=1+(FC(row,2) & 1), indx=row*width+col,c=_cfaColorAtPixel(row, col + 1),d=2-c; col<width-1; col+=2, indx+=2)
		{
			image2[indx][c] = (image[indx+1][c] + image[indx-1][c])/2.0;
			image2[indx][d] = (2*image2[indx][1] - image2[indx+u][1] - image2[indx-u][1] + image[indx+u][d] + image[indx-u][d])/2.0;
		}
	}
}
*/

/*
// interpolates green vertically and saves it to image3
void GrDemosaic::dcb_ver(float (*a)[3])
{
	int row, col, u=width, v=2*u, indx;
	
	for (row=2; row < height-2; row++)
	{
		for (col=2+(FC(row,2)&1),indx=row*width+col; col < u-2; col+=2,indx+=2)
		{
			image3[indx][1] = (image[indx+u][1] + image[indx-u][1])/2.0;			
		}
	}
}
*/

/*
// missing R and B are interpolated vertically and saved in image3
void GrDemosaic::dcb_color3(float (*a)[3])
{
	int row, col, c, d, u=width, indx;
	
	
	for (row=1; row < height-1; row++)
		for (col=1+(FC(row,1) & 1), indx=row*width+col, c=2-_cfaColorAtPixel(row, col); col < u-1; col+=2, indx+=2) {
			
			
			image3[indx][c] = ( 
									4*image3[indx][1] 
									- image3[indx+u+1][1] - image3[indx+u-1][1] - image3[indx-u+1][1] - image3[indx-u-1][1] 
									+ image[indx+u+1][c] + image[indx+u-1][c] + image[indx-u+1][c] + image[indx-u-1][c] )/4.0;
		}
	
	for (row=1; row<height-1; row++)
		for (col=1+(FC(row,2) & 1), indx=row*width+col,c=_cfaColorAtPixel(row, col + 1),d=2-c; col<width-1; col+=2, indx+=2) {
			
			image3[indx][c] = (2*image3[indx][1] - image3[indx+1][1] - image3[indx-1][1] + image[indx+1][c] + image[indx-1][c])/2.0;
			image3[indx][d] = (image[indx+u][d] + image[indx-u][d])/2.0;
		}	
}
*/

/*
// decides the primary green interpolation direction
void GrDemosaic::dcb_decide(float (*a)[3], float (*b)[3])
{
	int row, col, c, d, u=width, v=2*u, indx;
	float current, current2, current3;
	
	for (row=2; row < height-2; row++)
		for (col=2+(FC(row,2)&1),indx=row*width+col, c=_cfaColorAtPixel(row, col); col < u-2; col+=2,indx+=2) {
			
			d=ABS(c-2);
			
			current = GR_MAX(image[indx+v][c], GR_MAX(image[indx-v][c], GR_MAX(image[indx-2][c], image[indx+2][c]))) -
			MIN(image[indx+v][c], GR_MIN(image[indx-v][c], GR_MIN(image[indx-2][c], image[indx+2][c]))) +
			MAX(image[indx+1+u][d], GR_MAX(image[indx+1-u][d], GR_MAX(image[indx-1+u][d], image[indx-1-u][d]))) -
			MIN(image[indx+1+u][d], GR_MIN(image[indx+1-u][d], GR_MIN(image[indx-1+u][d], image[indx-1-u][d])));
			
			current2 = GR_MAX(image2[indx+v][d], GR_MAX(image2[indx-v][d], GR_MAX(image2[indx-2][d], image2[indx+2][d]))) -
			MIN(image2[indx+v][d], GR_MIN(image2[indx-v][d], GR_MIN(image2[indx-2][d], image2[indx+2][d]))) +
			MAX(image2[indx+1+u][c], GR_MAX(image2[indx+1-u][c], GR_MAX(image2[indx-1+u][c], image2[indx-1-u][c]))) -
			MIN(image2[indx+1+u][c], GR_MIN(image2[indx+1-u][c], GR_MIN(image2[indx-1+u][c], image2[indx-1-u][c])));
			
			current3 = GR_MAX(image3[indx+v][d], GR_MAX(image3[indx-v][d], GR_MAX(image3[indx-2][d], image3[indx+2][d]))) -
			MIN(image3[indx+v][d], GR_MIN(image3[indx-v][d], GR_MIN(image3[indx-2][d], image3[indx+2][d]))) +
			MAX(image3[indx+1+u][c], GR_MAX(image3[indx+1-u][c], GR_MAX(image3[indx-1+u][c], image3[indx-1-u][c]))) -
			MIN(image3[indx+1+u][c], GR_MIN(image3[indx+1-u][c], GR_MIN(image3[indx-1+u][c], image3[indx-1-u][c])));
			
			
			if (std::fabsf(current-current2) < std::fabsf(current-current3))
				image[indx][1] = image2[indx][1];
			else
				image[indx][1] = image3[indx][1];
			
			
		}
}
*/

/*
// saves red and blue in image2
void GrDemosaic::dcb_copy_to_buffer(float (*a)[3])
{
	int indx;
	
	for (indx=0; indx < height*width; indx++) {
		image2[indx][0]=image[indx][0]; //R
		image2[indx][2]=image[indx][2]; //B
	}
}
*/

/*
// green blurring correction, helps to get the nyquist right
void GrDemosaic::dcb_nyquist()
{
	int row, col, c, u=width, v=2*u, indx;
	
	
	for (row=2; row < height-2; row++)
		for (col=2+(FC(row,2)&1),indx=row*width+col, c=_cfaColorAtPixel(row, col); col < u-2; col+=2,indx+=2) {
			
			image[indx][1] = (image[indx+v][1] + image[indx-v][1] + image[indx-2][1] + image[indx+2][1])/4.0 +
			image[indx][c] - ( image[indx+v][c] + image[indx-v][c] + image[indx-2][c] + image[indx+2][c])/4.0;
			
		}
	
}
 */

/*
// green is used to create an interpolation direction map saved in image[][3]
// 1 = vertical
// 0 = horizontal
void GrDemosaic::dcb_map()
{
	int current, row, col, c, u=width, v=2*u, indx;
	
	for (row=1; row < height-1; row++) {
		for (col=1, indx=row*width+col; col < width-1; col++, indx++) {
			
			if (image[indx][1] > ( image[indx-1][1] + image[indx+1][1] + image[indx-u][1] + image[indx+u][1])/4.0)
				image[indx][3] = ((MIN( image[indx-1][1], image[indx+1][1]) + image[indx-1][1] + image[indx+1][1]) <
								  (MIN( image[indx-u][1], image[indx+u][1]) + image[indx-u][1] + image[indx+u][1]));
			else
				image[indx][3] = ((MAX( image[indx-1][1], image[indx+1][1]) + image[indx-1][1] + image[indx+1][1]) >
								  (MAX( image[indx-u][1], image[indx+u][1]) + image[indx-u][1] + image[indx+u][1]));
		}
	}
}
 */

/*
// interpolated green pixels are corrected using the map
void GrDemosaic::dcb_correction()
{
	int current, row, col, u=width, v=2*u, indx;
	
	for (row=2; row < height-2; row++)
		for (col=2+(FC(row,2)&1),indx=row*width+col; col < u-2; col+=2,indx+=2) {
			
			current = 4*image[indx][3] +
			2*(image[indx+u][3] + image[indx-u][3] + image[indx+1][3] + image[indx-1][3]) +
			image[indx+v][3] + image[indx-v][3] + image[indx+2][3] + image[indx-2][3];
			
			image[indx][1] = ((16-current)*(image[indx-1][1] + image[indx+1][1])/2.0 + current*(image[indx-u][1] + image[indx+u][1])/2.0)/16.0;
			
		}
	
}
 */

/*
// missing colors are interpolated
void GrDemosaic::dcb_color()
{
	int row, col, c, d, u=width, indx;
	
	
	for (row=1; row < height-1; row++)
		for (col=1+(FC(row,1) & 1), indx=row*width+col, c=2-_cfaColorAtPixel(row, col); col < u-1; col+=2, indx+=2) {
			
			
			image[indx][c] = (
							  4*image[indx][1]
							  - image[indx+u+1][1] - image[indx+u-1][1] - image[indx-u+1][1] - image[indx-u-1][1]
							  + image[indx+u+1][c] + image[indx+u-1][c] + image[indx-u+1][c] + image[indx-u-1][c] )/4.0;
		}
	
	for (row=1; row<height-1; row++)
		for (col=1+(FC(row,2) & 1), indx=row*width+col,c=_cfaColorAtPixel(row, col + 1),d=2-c; col<width-1; col+=2, indx+=2) {
			
			image[indx][c] = (2*image[indx][1] - image[indx+1][1] - image[indx-1][1] + image[indx+1][c] + image[indx-1][c])/2.0;
			image[indx][d] = (2*image[indx][1] - image[indx+u][1] - image[indx-u][1] + image[indx+u][d] + image[indx-u][d])/2.0;
		}
}
*/

/*
// R and B smoothing using green contrast, all pixels except 2 pixel wide border
void GrDemosaic::dcb_pp()
{
	int u=width, indx, row, col;
	float g1, r1, b1;
	
	for (row=2; row < height-2; row++)
		for (col=2, indx=row*u+col; col < width-2; col++, indx++) {
			
			r1 = ( image[indx-1][0] + image[indx+1][0] + image[indx-u][0] + image[indx+u][0] + image[indx-u-1][0] + image[indx+u+1][0] + image[indx-u+1][0] + image[indx+u-1][0])/8.0;
			g1 = ( image[indx-1][1] + image[indx+1][1] + image[indx-u][1] + image[indx+u][1] + image[indx-u-1][1] + image[indx+u+1][1] + image[indx-u+1][1] + image[indx+u-1][1])/8.0;
			b1 = ( image[indx-1][2] + image[indx+1][2] + image[indx-u][2] + image[indx+u][2] + image[indx-u-1][2] + image[indx+u+1][2] + image[indx-u+1][2] + image[indx+u-1][2])/8.0;
			
			image[indx][0] = r1 + ( image[indx][1] - g1 );
			image[indx][2] = b1 + ( image[indx][1] - g1 );
			
		}
}
*/


/*
// interpolated green pixels are corrected using the map
// with contrast correction
void GrDemosaic::dcb_correction2()
{
	int current, row, col, c, u=width, v=2*u, indx;
//	ushort (*pix)[4];
	
	for (row=4; row < height-4; row++)
		for (col=4+(FC(row,2)&1),indx=row*width+col, c=_cfaColorAtPixel(row, col); col < u-4; col+=2,indx+=2) {
			
			current = 4*image[indx][3] + 
			2*(image[indx+u][3] + image[indx-u][3] + image[indx+1][3] + image[indx-1][3]) + 
			image[indx+v][3] + image[indx-v][3] + image[indx+2][3] + image[indx-2][3];
			
			image[indx][1] = ((16-current)*((image[indx-1][1] + image[indx+1][1])/2.0 + image[indx][c] - (image[indx+2][c] + image[indx-2][c])/2.0) + current*((image[indx-u][1] + image[indx+u][1])/2.0 + image[indx][c] - (image[indx+v][c] + image[indx-v][c])/2.0))/16.0;			   
			
		}
	
}
 */

/*
// restores red and blue from image2
void GrDemosaic::dcb_restore_from_buffer(float (*image2)[3])
{
	int indx;
	
	for (indx=0; indx < height*width; indx++) {
		image[indx][0]=image2[indx][0]; //R
		image[indx][2]=image2[indx][2]; //B
	}
}
*/

/*
void GrDemosaic::dcb_refinement()
{
	int row, col, c, u=width, v=2*u, w=3*u, indx, current;
	float f[5], g1, g2, tmp, tmp2=0, tmp3=0;
	
	for (row = 4; row < height - 4; row++)
	{
		for (col = 4 + (FC(row, 2) &1 ),indx = row * width + col, c = _cfaColorAtPixel(row,col); col < u - 4; col += 2, indx += 2)
		{
			current = 4 * image[indx][3] +
			2 * (image[indx+u][3] + image[indx-u][3] + image[indx+1][3] + image[indx-1][3])
			+ image[indx+v][3] + image[indx-v][3] + image[indx-2][3] + image[indx+2][3];
			
			if (image[indx][c] > SMALLEST_FLOAT)
			{
				
				f[0] = (image[indx-u][1] + image[indx+u][1])/(2*image[indx][c]);
				
				
				if (image[indx-v][c] > 0.0f)
					f[1] = 2*image[indx-u][1]/(image[indx-v][c] + image[indx][c]);
				else
					f[1] = f[0];
				
				if (image[indx-v][c] > 0.0f)
					f[2] = (image[indx-u][1] + image[indx-w][1])/(2*image[indx-v][c]);
				else
					f[2] = f[0];
				
				if (image[indx+v][c] > 0.0f)
					f[3] = 2*image[indx+u][1]/(image[indx+v][c] + image[indx][c]);
				else
					f[3] = f[0];
				
				if (image[indx+v][c] > 0.0f)
					f[4] = (image[indx+u][1] + image[indx+w][1])/(2*image[indx+v][c]);
				else
					f[4] = f[0];
				
				g1 = (5*f[0] + 3*f[1] + f[2] + 3*f[3] + f[4])/13.0;
				
				
				
				f[0] = (image[indx-1][1] + image[indx+1][1])/(2*image[indx][c]);
				
				if (image[indx-2][c] > 0.0f)
					f[1] = 2*image[indx-1][1]/(image[indx-2][c] + image[indx][c]);
				else
					f[1] = f[0];
				
				if (image[indx-2][c] > 0.0f)
					f[2] = (image[indx-1][1] + image[indx-3][1])/(2*image[indx-2][c]);
				else
					f[2] = f[0];
				
				if (image[indx+2][c] > 0.0f)
					f[3] = 2*image[indx+1][1]/(image[indx+2][c] + image[indx][c]);
				else
					f[3] = f[0];
				
				if (image[indx+2][c] > 0.0f)
					f[4] = (image[indx+1][1] + image[indx+3][1])/(2*image[indx+2][c]);
				else
					f[4] = f[0];
				
				g2 = (5*f[0] + 3*f[1] + f[2] + 3*f[3] + f[4])/13.0;
				
				
				image[indx][1] = (image[indx][c])*(current*g1 + (16-current)*g2)/16.0;
			}
			else
				image[indx][1] = image[indx][c];
			
			// get rid of overshooted pixels
			
			g1 = GR_MIN(image[indx+1+u][1], GR_MIN(image[indx+1-u][1], GR_MIN(image[indx-1+u][1], GR_MIN(image[indx-1-u][1], GR_MIN(image[indx-1][1], GR_MIN(image[indx+1][1], GR_MIN(image[indx-u][1], image[indx+u][1])))))));
			
			g2 = GR_MAX(image[indx+1+u][1], GR_MAX(image[indx+1-u][1], GR_MAX(image[indx-1+u][1], GR_MAX(image[indx-1-u][1], GR_MAX(image[indx-1][1], GR_MAX(image[indx+1][1], GR_MAX(image[indx-u][1], image[indx+u][1])))))));
			
			image[indx][1] =  ULIM(image[indx][1], g2, g1);
			
		}	
	}
}
*/

/*
// missing colors are interpolated using high quality algorithm by Luis Sanz Rodríguez
void GrDemosaic::dcb_color_full()
{
	int row,col,c,d,i,j,u=width,v=2*u,w=3*u,indx;
	float g1, g2;
	float f[4],g[4],(*chroma)[2];
	
	chroma = (float (*)[2]) calloc(width*height,sizeof *chroma);
	
	for (row=1; row < height-1; row++)
		for (col=1+(FC(row,1)&1),indx=row*width+col,c=_cfaColorAtPixel(row,col),d=c/2; col < u-1; col+=2,indx+=2)
			chroma[indx][d]=image[indx][c]-image[indx][1];
	
	for (row=3; row<height-3; row++)
		for (col=3+(FC(row,1)&1),indx=row*width+col,c=1-_cfaColorAtPixel(row,col)/2,d=1-c; col<u-3; col+=2,indx+=2)
		{
			f[0]=1.0/(float)(1.0+std::fabsf(chroma[indx-u-1][c]-chroma[indx+u+1][c])+std::fabsf(chroma[indx-u-1][c]-chroma[indx-w-3][c])+std::fabsf(chroma[indx+u+1][c]-chroma[indx-w-3][c]));
			f[1]=1.0/(float)(1.0+std::fabsf(chroma[indx-u+1][c]-chroma[indx+u-1][c])+std::fabsf(chroma[indx-u+1][c]-chroma[indx-w+3][c])+std::fabsf(chroma[indx+u-1][c]-chroma[indx-w+3][c]));
			f[2]=1.0/(float)(1.0+std::fabsf(chroma[indx+u-1][c]-chroma[indx-u+1][c])+std::fabsf(chroma[indx+u-1][c]-chroma[indx+w+3][c])+std::fabsf(chroma[indx-u+1][c]-chroma[indx+w-3][c]));
			f[3]=1.0/(float)(1.0+std::fabsf(chroma[indx+u+1][c]-chroma[indx-u-1][c])+std::fabsf(chroma[indx+u+1][c]-chroma[indx+w-3][c])+std::fabsf(chroma[indx-u-1][c]-chroma[indx+w+3][c]));
			g[0]=1.325*chroma[indx-u-1][c]-0.175*chroma[indx-w-3][c]-0.075*chroma[indx-w-1][c]-0.075*chroma[indx-u-3][c];
			g[1]=1.325*chroma[indx-u+1][c]-0.175*chroma[indx-w+3][c]-0.075*chroma[indx-w+1][c]-0.075*chroma[indx-u+3][c];
			g[2]=1.325*chroma[indx+u-1][c]-0.175*chroma[indx+w-3][c]-0.075*chroma[indx+w-1][c]-0.075*chroma[indx+u-3][c];
			g[3]=1.325*chroma[indx+u+1][c]-0.175*chroma[indx+w+3][c]-0.075*chroma[indx+w+1][c]-0.075*chroma[indx+u+3][c];
			chroma[indx][c]=(f[0]*g[0]+f[1]*g[1]+f[2]*g[2]+f[3]*g[3])/(f[0]+f[1]+f[2]+f[3]);
		}

	for (row=3; row<height-3; row++)
		for (col=3+(FC(row,2)&1),indx=row*width+col,c=_cfaColorAtPixel(row,col+1)/2; col<u-3; col+=2,indx+=2)
			for(d=0;d<=1;c=1-c,d++)
			{
				f[0]=1.0/(float)(1.0+std::fabsf(chroma[indx-u][c]-chroma[indx+u][c])+std::fabsf(chroma[indx-u][c]-chroma[indx-w][c])+std::fabsf(chroma[indx+u][c]-chroma[indx-w][c]));
				f[1]=1.0/(float)(1.0+std::fabsf(chroma[indx+1][c]-chroma[indx-1][c])+std::fabsf(chroma[indx+1][c]-chroma[indx+3][c])+std::fabsf(chroma[indx-1][c]-chroma[indx+3][c]));
				f[2]=1.0/(float)(1.0+std::fabsf(chroma[indx-1][c]-chroma[indx+1][c])+std::fabsf(chroma[indx-1][c]-chroma[indx-3][c])+std::fabsf(chroma[indx+1][c]-chroma[indx-3][c]));
				f[3]=1.0/(float)(1.0+std::fabsf(chroma[indx+u][c]-chroma[indx-u][c])+std::fabsf(chroma[indx+u][c]-chroma[indx+w][c])+std::fabsf(chroma[indx-u][c]-chroma[indx+w][c]));
				
				g[0]=0.875*chroma[indx-u][c]+0.125*chroma[indx-w][c];
				g[1]=0.875*chroma[indx+1][c]+0.125*chroma[indx+3][c];
				g[2]=0.875*chroma[indx-1][c]+0.125*chroma[indx-3][c];
				g[3]=0.875*chroma[indx+u][c]+0.125*chroma[indx+w][c];				
				
				chroma[indx][c]=(f[0]*g[0]+f[1]*g[1]+f[2]*g[2]+f[3]*g[3])/(f[0]+f[1]+f[2]+f[3]);
			}
	
	for(row=3; row<height-3; row++)
		for(col=3,indx=row*width+col; col<width-3; col++,indx++)
		{
			image[indx][0]=chroma[indx][0]+image[indx][1];
			image[indx][2]=chroma[indx][1]+image[indx][1];
			
			g1 = GR_MIN(image[indx+1+u][0], GR_MIN(image[indx+1-u][0], GR_MIN(image[indx-1+u][0], GR_MIN(image[indx-1-u][0], GR_MIN(image[indx-1][0], GR_MIN(image[indx+1][0], GR_MIN(image[indx-u][0], image[indx+u][0])))))));
			
			g2 = GR_MAX(image[indx+1+u][0], GR_MAX(image[indx+1-u][0], GR_MAX(image[indx-1+u][0], GR_MAX(image[indx-1-u][0], GR_MAX(image[indx-1][0], GR_MAX(image[indx+1][0], GR_MAX(image[indx-u][0], image[indx+u][0])))))));
			
			
			image[indx][0] =  ULIM(image[indx][0], g2, g1);
			
			
			
			g1 = GR_MIN(image[indx+1+u][2], GR_MIN(image[indx+1-u][2], GR_MIN(image[indx-1+u][2], GR_MIN(image[indx-1-u][2], GR_MIN(image[indx-1][2], GR_MIN(image[indx+1][2], GR_MIN(image[indx-u][2], image[indx+u][2])))))));
			
			g2 = GR_MAX(image[indx+1+u][2], GR_MAX(image[indx+1-u][2], GR_MAX(image[indx-1+u][2], GR_MAX(image[indx-1-u][2], GR_MAX(image[indx-1][2], GR_MAX(image[indx+1][2], GR_MAX(image[indx-u][2], image[indx+u][2])))))));
			
			image[indx][2] =  ULIM(image[indx][2], g2, g1);
		}
	
	free(chroma);
}
*/


void GrDemosaic::demosaicDCB(GrImage *cfaImage, GrImage *output)
{
	/*
	output->setTypeAndSize(GrImage::TYPE_RGB, cfaImage->getWidth(), cfaImage->getHeight());


	//	filters = 0x16161616;
	colors = 3;

	width = cfaImage->getWidth();
	height = cfaImage->getHeight();

	long n = cfaImage->getPixelCount();


	int iterations = 1;
	int dcb_enhance = 1;

	int i = 1;

	this->image = (float (*)[4])calloc(width*height, sizeof *image);
	
	output->clear();
	output->copyMosaicValues(cfaImage, cfaPattern);
     r32_t *src = output->getPtr();
	for (long j = 0; j < n; j++)
	{
		image[j][0] = *src++;
		image[j][1] = *src++;
		image[j][2] = *src++;
	}
	
	
	image2 = (float (*)[3])calloc(width*height, sizeof *image2);
	image3 = (float (*)[3])calloc(width*height, sizeof *image3);
	
	dcb_hor(image2);
	dcb_color2(image2);
	
	dcb_ver(image3);
	dcb_color3(image3);

	dcb_decide(image2, image3);
	dcb_copy_to_buffer(image2);

	while (i <= iterations)
	{
		dcb_nyquist();
		dcb_nyquist();
		dcb_nyquist();
		dcb_map();
		dcb_correction();
		i++;
	}

	
	dcb_color();
	dcb_pp();

	dcb_map();
	dcb_correction2();

	dcb_map();
	dcb_correction();
	
	dcb_map();
	dcb_correction();
	
	dcb_map();
	dcb_correction();	

	dcb_map();
	dcb_restore_from_buffer(image2);
	dcb_color();

	if (dcb_enhance)
	{	
		dcb_refinement();
		dcb_color_full();		
	}

	
     r32_t *des = output->getPtr();
	for (long j = 0; j < n; j++)
	{
		*des++ = image[j][0];
		*des++ = image[j][1];
		*des++ = image[j][2];
	}
	
	free(image);
	free(image2);
	free(image3);
	 */
}



void GrDemosaic::demosaicPixelShift(GrImage *cfaImage, GrImage *output)
{
    /*
	output->setTypeAndSize(GrColorModel::RGB, cfaImage->getWidth(), cfaImage->getHeight());


//	filters = 0x16161616;
	colors = 3;
	
	this->width = cfaImage->getWidth();
	this->height = cfaImage->getHeight();

	long n = cfaImage->getPixelCount();
	

	this->image = (float (*)[4])calloc((size_t)width * (size_t)height, sizeof *image);

	output->clear();
	copyMosaicValues(output, cfaImage, cfaPattern);
    r32_t *src = (r32_t *)output->getPixelDataPtr();
	
	for (long j = 0; j < n; j++)
	{
		image[j][0] = *src++;
		image[j][1] = *src++;
		image[j][2] = *src++;
	}
	
	my_colour_interpolate();


    r32_t *des = output->getPtr();
	for (long j = 0; j < n; j++)
	{
		*des++ = image[j][0];
		*des++ = image[j][1];
		*des++ = image[j][2];
	}

	free(image);
     */
}




#define ADSJFKAKSHASKJHDSKHKSFAJFDS


/* The "1/2 pixel shift" interpolation algorithm.
 * By B.W. van Schooten
 */
void GrDemosaic::my_colour_interpolate()
{
	int x,y;
	float *pix;
//	long lxxxx,rxxx,txxx,bxxx, valxxx;
	float tl,tr,br,bl;
	float rtl,rtr,rbr,rbl;
	float btl,btr,bbr,bbl;
	float gl,gr;
	float otherw=0.0; /* used by method 2 only */
	float totalw = 2 + otherw*2;
//	double pixweight,pixval;
	float red = 0.0f, blue = 0.0f;
	for (y=2; y<height-3; y++) {
		pix = image[y*width+1];
		for (x=2; x<width-3; x++) {
#ifdef ADSJFKAKSHASKJHDSKHKSFAJFDS
			if (_cfaColorAtPixel(y+2,x+2)==0) {
				red=image[x+2+width*(y+2)][0];
			} else if (_cfaColorAtPixel(y+1,x+1)==0) {
				red=image[x+1+width*(y+1)][0];
			} else if (_cfaColorAtPixel(y+2,x+1)==0) {
				red=image[x+1+width*(y+2)][0];
			} else if (_cfaColorAtPixel(y+1,x+2)==0) {
				red=image[x+2+width*(y+1)][0];
			}
			if (_cfaColorAtPixel(y+2,x+2)==2) {
				blue=image[x+2+width*(y+2)][2];
			} else if (_cfaColorAtPixel(y+1,x+1)==2) {
				blue=image[x+1+width*(y+1)][2];
			} else if (_cfaColorAtPixel(y+2,x+1)==2) {
				blue=image[x+1+width*(y+2)][2];
			} else if (_cfaColorAtPixel(y+1,x+2)==2) {
				blue=image[x+2+width*(y+1)][2];
			}
			/* interpolation from green pixels, dest pixels shifted by 1/2 */
			if (_cfaColorAtPixel(y+2,x+2)&1) { /* if `bottom right' is green */
				tl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				br = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				tr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				bl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				* pix   = red;
				*(pix+1)= (tl+br + otherw*tr + otherw*bl)/totalw;
				*(pix+2)= blue;
				*(pix+3)= 0;
			} else { /* else, `bottom left' is green */
				tr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				bl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				tl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				br = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				* pix   = red;
				*(pix+1)= (tr+bl + otherw*tl + otherw*br)/totalw;
				*(pix+2)= blue;
				*(pix+3)= 0;
			}
			/* now, we also interpolate red and blue in the same way */
			
			
#endif
			//#ifdef ADSJFKAKSHASKJHDSKHKSFAJFDS
			
			/* colour interpolation, dest pixels shifted by 1/2 */
			/*
			 * R G R G R G R G
			 *   
			 * G B G B G B G B
			 *   
			 * R G R G R G R G
			 *      1 2  
			 * G B G B G B G B
			 *      3 4
			 * R G R G R G R G
			 *
			 * G B G B G B G B
			 * 
			 */
			if        (_cfaColorAtPixel(y+2,x+2)==0) { /* 4 */
				*(pix+0)= 0;
				*(pix+1)= 0;
				*(pix+2)= 0;
				*(pix+3)= 0;
				gr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				gl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				
				btl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				btr = image[x+3+width*(y+1)][_cfaColorAtPixel(y+1,x+3)];
				bbl = image[x+1+width*(y+3)][_cfaColorAtPixel(y+3,x+1)];
				bbr = image[x+3+width*(y+3)][_cfaColorAtPixel(y+3,x+3)];
				
				rtl = image[x  +width*(y  )][_cfaColorAtPixel(y  ,x  )];
				rtr = image[x+2+width*(y  )][_cfaColorAtPixel(y  ,x+2)];
				rbl = image[x  +width*(y+2)][_cfaColorAtPixel(y+2,x  )];
				rbr = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				* pix   = (4*rbr + 2*rbl + 2*rtr + rtl)/9.0f;
				*(pix+1)= (gl+gr)/2.0f;
				*(pix+2)= (4*btl + 2*btr + 2*bbl + rbr)/9.0f;
				*(pix+3)= 0;
			} else if (_cfaColorAtPixel(y+1,x+1)==0) { /* 1 */
				gr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				gl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				
				rtl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				rtr = image[x+3+width*(y+1)][_cfaColorAtPixel(y+1,x+3)];
				rbl = image[x+1+width*(y+3)][_cfaColorAtPixel(y+3,x+1)];
				rbr = image[x+3+width*(y+3)][_cfaColorAtPixel(y+3,x+3)];
				
				btl = image[x  +width*(y  )][_cfaColorAtPixel(y  ,x  )];
				btr = image[x+2+width*(y  )][_cfaColorAtPixel(y  ,x+2)];
				bbl = image[x  +width*(y+2)][_cfaColorAtPixel(y+2,x  )];
				bbr = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				* pix   = (4*rtl + 2*rbl + 2*rtr + rbr)/9.0f;
				*(pix+1)= (gl+gr)/2.0f;
				*(pix+2)= (4*bbr + 2*btr + 2*bbl + rtl)/9.0f;
				*(pix+3)= 0;
			} else if (_cfaColorAtPixel(y+2,x+1)==0) { /* 3 */
				*(pix+0)= 0;
				*(pix+1)= 0;
				*(pix+2)= 0;
				*(pix+3)= 0;
				gl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				gr = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				
				btl = image[x  +width*(y+1)][_cfaColorAtPixel(y+1,x  )];
				btr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				bbl = image[x  +width*(y+3)][_cfaColorAtPixel(y+3,x  )];
				bbr = image[x+2+width*(y+3)][_cfaColorAtPixel(y+3,x+2)];
				
				rtl = image[x+1+width*(y  )][_cfaColorAtPixel(y  ,x+1)];
				rtr = image[x+3+width*(y  )][_cfaColorAtPixel(y  ,x+3)];
				rbl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				rbr = image[x+3+width*(y+2)][_cfaColorAtPixel(y+2,x+3)];
				* pix   = (4*rbl + 2*rtl + 2*rbr + rtr)/9.0f;
				*(pix+1)= (gl+gr)/2.0f;
				*(pix+2)= (4*btr + 2*btl + 2*bbr + rbl)/9.0f;
				*(pix+3)= 0;
			} else if (_cfaColorAtPixel(y+1,x+2)==0) { /* 2 */
				gl = image[x+1+width*(y+1)][_cfaColorAtPixel(y+1,x+1)];
				gr = image[x+2+width*(y+2)][_cfaColorAtPixel(y+2,x+2)];
				
				rtl = image[x  +width*(y+1)][_cfaColorAtPixel(y+1,x  )];
				rtr = image[x+2+width*(y+1)][_cfaColorAtPixel(y+1,x+2)];
				rbl = image[x  +width*(y+3)][_cfaColorAtPixel(y+3,x  )];
				rbr = image[x+2+width*(y+3)][_cfaColorAtPixel(y+3,x+2)];
				
				btl = image[x+1+width*(y  )][_cfaColorAtPixel(y  ,x+1)];
				btr = image[x+3+width*(y  )][_cfaColorAtPixel(y  ,x+3)];
				bbl = image[x+1+width*(y+2)][_cfaColorAtPixel(y+2,x+1)];
				bbr = image[x+3+width*(y+2)][_cfaColorAtPixel(y+2,x+3)];
				* pix   = (4*rtr + 2*rtl + 2*rbr + rbl)/9.0f;
				*(pix+1)= (gl+gr)/2.0f;
				*(pix+2)= (4*bbl + 2*btl + 2*bbr + rtr)/9.0f;
				*(pix+3)= 0;
			}
			
			
			//#endif
			
			pix+=4;
		}
	}
}




// Todo, Testfunktion sort4_network
/*
#define GRAIN_CMP_SWAP(v1, v2) if (v1 > v2) { tmp = v1; v1 = v2; v2 = tmp; }

void sort4_network(r32_t *a);

void sort4_network(r32_t *a)
{
 r32_t tmp;
	
	GRAIN_CMP_SWAP(a[0], a[1]); GRAIN_CMP_SWAP(a[2], a[3]);
	GRAIN_CMP_SWAP(a[0], a[2]); GRAIN_CMP_SWAP(a[1], a[3]);
	GRAIN_CMP_SWAP(a[1], a[2]);
}
*/



/*

 r32_t myMedian(r32_t *values, int length);

 r32_t myMedian(r32_t *values, int length)
{
	//   Order elements (only half of them)
	for (int i = 0; i < (length >> 1) + 1; ++i)
	{
		//   Find position of minimum element
		int min = i;
		for (int j = i + 1; j < length; ++j)
			if (values[j] < values[min])
				min = j;
		//   Put found minimum element in its place
		const r32_t temp = values[i];
		values[i] = values[min];
		values[min] = temp;
	}
	//   Get result - the middle element
	return values[length >> 1];
}
 */

/*

struct GrDebayerSample	// Todo
{
 i16_t type;
 i32_t offset;
 r32_t dist;
};


#define _SAMPLE_SORT(a, b)	if (samples[a].dist > samples[b].dist) { temp = samples[a]; samples[a] = samples[b]; samples[b] = temp; }


void _sampleSort4(GrDebayerSample *samples, i32_t *ot, r32_t *s);
void _sampleSort6(GrDebayerSample *samples, i32_t *ot, r32_t *s);
void _sampleSort8(GrDebayerSample *samples, i32_t *ot, r32_t *s);

void _sampleSort4(GrDebayerSample *samples, i32_t *ot, r32_t *s)
{
	for (int i = 0; i < 4; i++)
	{
		samples[i].offset = ot[samples[i].type];
		samples[i].dist = std::fabsf(*s - s[samples[i].offset]);
	}
	
 GrDebayerSample temp;
	_SAMPLE_SORT(0, 1);	_SAMPLE_SORT(2, 3);
	_SAMPLE_SORT(0, 2);	_SAMPLE_SORT(1, 3);
	_SAMPLE_SORT(1, 2);
}


void _sampleSort6(GrDebayerSample *samples, i32_t *ot, r32_t *s)
{
	for (int i = 0; i < 6; i++)
	{
		samples[i].offset = ot[samples[i].type];
		samples[i].dist = std::fabsf(*s - s[samples[i].offset]);
	}

 GrDebayerSample temp;
	_SAMPLE_SORT(1, 2);	_SAMPLE_SORT(4, 5);
	_SAMPLE_SORT(0, 2);	_SAMPLE_SORT(3, 5);
	_SAMPLE_SORT(0, 1);	_SAMPLE_SORT(3, 4);
	_SAMPLE_SORT(1, 4);	_SAMPLE_SORT(0, 3);
	_SAMPLE_SORT(2, 5);	_SAMPLE_SORT(1, 3); _SAMPLE_SORT(2, 4);
	_SAMPLE_SORT(2, 3);
}


void _sampleSort8(GrDebayerSample *samples, i32_t *ot, r32_t *s)
{
	for (int i = 0; i < 8; i++)
	{
		samples[i].offset = ot[samples[i].type];
		samples[i].dist = std::fabsf(*s - s[samples[i].offset]);
	}

 GrDebayerSample temp;
	_SAMPLE_SORT(0, 1);	_SAMPLE_SORT(2, 3);	_SAMPLE_SORT(4, 5);	_SAMPLE_SORT(6, 7);
	_SAMPLE_SORT(0, 2);	_SAMPLE_SORT(1, 3);	_SAMPLE_SORT(4, 6);	_SAMPLE_SORT(5, 7);
	_SAMPLE_SORT(1, 2);	_SAMPLE_SORT(5, 6);
	_SAMPLE_SORT(0, 4);	_SAMPLE_SORT(1, 5);	_SAMPLE_SORT(2, 6);	_SAMPLE_SORT(3, 7);
	_SAMPLE_SORT(2, 4);	_SAMPLE_SORT(3, 5);
	_SAMPLE_SORT(1, 2);	_SAMPLE_SORT(3, 4);	_SAMPLE_SORT(5, 6);
}

#undef _SAMPLE_SORT
*/



inline u8_t _demosaicDirectionMask(r32_t *p, i32_t o0, i32_t o1, i32_t o2, i32_t o3);
inline u8_t _demosaicDirectionMask(r32_t *p, i32_t o0, i32_t o1, i32_t o2, i32_t o3)
{
	static const bool flags[16] =
	{
		false,	//  0 - 0000
		true,	//  1 - 0001
		true,	//  2 - 0010
		true,	//  3 - 0011
		true,	//  4 - 0100
		false,	//  5 - 0101
		true,	//  6 - 0110
		true,	//  7 - 0111
		true,	//  8 - 1000
		true,	//  9 - 1001
		false,	// 10 - 1010
		true,	// 11 - 1011
		true,	// 12 - 1100
		true,	// 13 - 1101
		true,	// 14 - 1110
		false	// 15 - 1111
	};

    r32_t average = (p[o0] + p[o1] + p[o2] + p[o3]) / 4.0f;	// Todo, improvements with other combinations possible?
	
    u8_t mask = 0;
	if (p[o0] > average) mask |= 8;
	if (p[o1] > average) mask |= 4;
	if (p[o2] > average) mask |= 2;
	if (p[o3] > average) mask |= 1;

	if (flags[mask])
		return mask;
	
	return 0;
}



void GrDemosaic::nyquist(GrImage *image)
{
    GrCFAPixelLoop loop;
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 2, 2);

    GrImageAccess imageAccess(image);
    
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        GrRGB *d0 = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi - 2);
        GrRGB *d1 = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi + 2);
        GrRGB *d2 = (GrRGB *)imageAccess.ptrAt(loop.xStart - 2, yi);
        GrRGB *d3 = (GrRGB *)imageAccess.ptrAt(loop.xStart + 2, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
				d->mData[1] = (d0->mData[1] + d1->mData[1] + d2->mData[1] + d3->mData[1]) * 0.25f + d->mData[0] - (d0->mData[0] + d1->mData[0] + d2->mData[0] + d3->mData[0]) * 0.25f;
			else
				d->mData[1] = (d0->mData[1] + d1->mData[1] + d2->mData[1] + d3->mData[1]) * 0.25f + d->mData[2] - (d0->mData[2] + d1->mData[2] + d2->mData[2] + d3->mData[2]) * 0.25f;

			d += loop.xStep; d0 += loop.xStep; d1 += loop.xStep; d2 += loop.xStep; d3 += loop.xStep;
		}
	}
}



r32_t _missingColorsF1(r32_t *v);
r32_t _missingColorsF1(r32_t *v)
{
    r32_t f0, f1, f2, f3, g0, g1, g2, g3;
	
	f0 = 1.0f / (1.0f + std::fabsf(v[0] - v[1]) + std::fabsf(v[0] - v[2]) + std::fabsf(v[1] - v[2]));
	f1 = 1.0f / (1.0f + std::fabsf(v[3] - v[4]) + std::fabsf(v[3] - v[5]) + std::fabsf(v[4] - v[5]));
	f2 = 1.0f / (1.0f + std::fabsf(v[4] - v[3]) + std::fabsf(v[4] - v[6]) + std::fabsf(v[3] - v[7]));
	f3 = 1.0f / (1.0f + std::fabsf(v[1] - v[0]) + std::fabsf(v[1] - v[7]) + std::fabsf(v[0] - v[6]));
	
	g0 = 1.325f * v[0] - 0.175f * v[2] - 0.075f * v[8] -  0.075f * v[9];
	g1 = 1.325f * v[3] - 0.175f * v[5] - 0.075f * v[10] - 0.075f * v[11];
	g2 = 1.325f * v[4] - 0.175f * v[7] - 0.075f * v[12] - 0.075f * v[13];
	g3 = 1.325f * v[1] - 0.175f * v[6] - 0.075f * v[14] - 0.075f * v[15];

	return (f0 * g0 + f1 * g1 + f2 * g2 + f3 * g3) / (f0 + f1 + f2 + f3);
}


r32_t _missingColorsF2(r32_t *v);
r32_t _missingColorsF2(r32_t *v)
{
    r32_t f0, f1, f2, f3, g0, g1, g2, g3;
	
	f0 = 1.0f / (1.0f + std::fabsf(v[0] - v[1]) + std::fabsf(v[0] - v[2]) + std::fabsf(v[1] - v[2]));
	f1 = 1.0f / (1.0f + std::fabsf(v[3] - v[4]) + std::fabsf(v[3] - v[5]) + std::fabsf(v[4] - v[5]));
	f2 = 1.0f / (1.0f + std::fabsf(v[4] - v[3]) + std::fabsf(v[4] - v[6]) + std::fabsf(v[3] - v[6]));
	f3 = 1.0f / (1.0f + std::fabsf(v[1] - v[0]) + std::fabsf(v[1] - v[7]) + std::fabsf(v[0] - v[7]));

	g0 = 0.875f * v[0] + 0.125f * v[2];
	g1 = 0.875f * v[3] + 0.125f * v[5];
	g2 = 0.875f * v[4] + 0.125f * v[6];
	g3 = 0.875f * v[1] + 0.125f * v[7];

	return (f0 * g0 + f1 * g1 + f2 * g2 + f3 * g3) / (f0 + f1 + f2 + f3);
}


void GrDemosaic::missingColorsInterpolation(GrImage *image)
{
	//	Missing colors are interpolated using high quality algorithm by Luis Sanz Rodríguez

    GrCFAPixelLoop loop;
    GrImageAccess imageAccess(image);
	
    GrImage *chroma = new GrImage(GrColorModel::TwoChannel, width, height);
    GrImageAccess chromaAccess(chroma);

	
	// Step 1: Red and blue pixels to chroma map
	
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 0, 0);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *s = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        GrVec2f *c = (GrVec2f *)chromaAccess.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
 			if (loop.redRow)
                c->mX = s->mData[0] - s->mData[1];
			else
				c->mY = s->mData[2] - s->mData[1];
			
			s += loop.xStep;
			c += loop.xStep;
		}
	}

	
	// Step 2: Red at blue and blue at red
	
	{
		static const i32_t index[16] = { 16, 32, 0, 18, 30, 6, 48, 42, 2, 14, 4, 20, 44, 28, 46, 34 };

		loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 4, 4);
		GRAIN_CFA_PIXEL_LOOP_Y
		{
			loop.startRow(yi);
			
            GrVec2f *c = (GrVec2f *)chromaAccess.ptrAt(loop.xStart, yi);
			
			GRAIN_CFA_PIXEL_LOOP_X
			{
                r32_t v[16];

				if (loop.redRow)
				{
					for (i32_t i = 0; i < 16; i++)
						v[i] = c[ot7[index[i]]].mY;
					c->mY = _missingColorsF1(v);
				}
				else
				{
					for (i32_t i = 0; i < 16; i++)
						v[i] = c[ot7[index[i]]].mX;
					c->mX = _missingColorsF1(v);
				}
				
				c += loop.xStep;
			}
		}
	}

	// Step 3: Red and blue at green
	
	{
		static const i32_t index[8] = { 17, 31, 3, 25, 23, 27, 21, 45 };

		loop.set(cfaPattern, Gr::CFA_PIXEL_ALL_G, width, height, 4, 4);
		GRAIN_CFA_PIXEL_LOOP_Y
		{
			loop.startRow(yi);
			
            GrVec2f *c = (GrVec2f *)chromaAccess.ptrAt(loop.xStart, yi);
			
			GRAIN_CFA_PIXEL_LOOP_X
			{
                r32_t v[8];
				
				if (loop.redRow)
				{
					for (i32_t i = 0; i < 8; i++)
						v[i] = c[ot7[index[i]]].mY;
					c->mY = _missingColorsF2(v);

					for (i32_t i = 0; i < 8; i++)
						v[i] = c[ot7[index[i]]].mX;
					c->mX = _missingColorsF2(v);
				}
				else
				{
					for (i32_t i = 0; i < 8; i++)
						v[i] = c[ot7[index[i]]].mX;
					c->mX = _missingColorsF2(v);
					
					for (i32_t i = 0; i < 8; i++)
						v[i] = c[ot7[index[i]]].mY;
					c->mY = _missingColorsF2(v);
				}
				
				
				c += loop.xStep;
			}
		}
	}

	
	{
		static const i32_t index[8] = { 16, 18, 30, 32, 23, 25, 17, 31 };

		loop.set(cfaPattern, Gr::CFA_PIXEL_ALL, width, height, 3, 3);
		GRAIN_CFA_PIXEL_LOOP_Y
		{
			loop.startRow(yi);
			
            GrVec2f *c = (GrVec2f *)chromaAccess.ptrAt(loop.xStart, yi);
            GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);

			
            r32_t g1, g2;

			GRAIN_CFA_PIXEL_LOOP_X
			{
				d->mData[0] = c->mX + d->mData[1];
				d->mData[2] = c->mY + d->mData[1];
				
				g1 = g2 = d[ot7[index[0]]].mData[0];
				for (i32_t i = 1; i < 8; i++)
				{
                    r32_t v = d[ot7[index[i]]].mData[0];
					if (v < g1) g1 = v;
					else if (v > g2) g2 = v;
				}
				d->mData[0] = ULIM(d->mData[0], g2, g1);

				g1 = g2 = d[ot7[index[0]]].mData[2];
				for (i32_t i = 1; i < 8; i++)
				{
                    r32_t v = d[ot7[index[i]]].mData[2];
					if (v < g1) g1 = v;
					else if (v > g2) g2 = v;
				}
				d->mData[2] = ULIM(d->mData[2], g2, g1);


				c += loop.xStep;
				d += loop.xStep;
			}
		}
	}

	delete chroma;
}





#define _DIR_VER1	1
#define _DIR_VER2	2
#define _DIR_HOR1	4
#define _DIR_HOR2	8
#define _DIR_HIGH_CONTRAST	16
#define _DIR_HOR_ZIPPER	32
#define _DIR_VER_ZIPPER	64
#define _DIR_HIGH_CONTRAST2	128



typedef struct
{
    r32_t dirThreshold;
} GrDemosaicRoald2Settings; // TODO:!!!!


static GrDemosaicRoald2Settings demosaicRoald2Settings =
{
	0.001f
};



void GrDemosaic::demosaicRoald2(GrImage *cfaImage, GrImage *output) {

    fprintf(stderr, "demosaicRoald2 1\n");

    if (!cfaImage || !output)
        return;
    
    fprintf(stderr, "demosaicRoald2 2\n");
    if (!output->sameSize(cfaImage))
        return;
    
    fprintf(stderr, "demosaicRoald2 3 getComponentCount = %d\n", output->componentCount());
    if (output->componentCount() != 3)
        return;
    
    fprintf(stderr, "demosaicRoald2 4\n");
    if (!output->isInterleaved())
        return;
    
	
	width = cfaImage->width();
	height = cfaImage->height();

	
    GrImage *cfaBlurred = new GrImage(cfaImage);
    GrImage *green1Image = new GrImage(cfaImage);
    GrImage *green2Image = new GrImage(cfaImage);
    GrImage *green3Image = new GrImage(cfaImage);
    GrImage *green4Image = new GrImage(cfaImage);
	

	green1Image->copyData(cfaImage);
	cfaSimpleGreenInterpolation(green1Image, cfaPattern);

	
	green1Image->copyData(cfaImage);
	green2Image->copyData(cfaImage);
	green3Image->copyData(cfaImage);
	green4Image->copyData(cfaImage);
	
	output->clear();
	copyMosaicValues(output, cfaImage, cfaPattern);

    fprintf(stderr, "demosaicRoald2 5\n");

    GrImage *directionMap = new GrImage(GrColorModel::Lumina, width, height, GrDataType::UInt8);
	directionMap->clear();

    GrImage *directionWeight = new GrImage(GrColorModel::Lumina, width, height, GrDataType::UInt8);
	directionWeight->clear();


//    i32_t ot33e[3 * 3 - 1];
//	cfaImage->getOffsets(-1, 1, -1, 1, true, 0, 0, -1, 3 * 3 - 1, ot33e);


    GrCFAPixelLoop loop;



	////////////////// Pre blur
	
	cfaBlurred->copyData(cfaImage);

    GrImageAccess cfaImageAccess(cfaImage);
    GrImageAccess cfaBlurredAccess(cfaBlurred);
    GrImageAccess g1Access(green1Image);
    GrImageAccess g2Access(green2Image);
    GrImageAccess g3Access(green3Image);
    GrImageAccess g4Access(green4Image);
    GrImageAccess directionMapAccess(directionMap);
    GrImageAccess directionWeightAccess(directionWeight);

    
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 4, 4);

    GRAIN_CFA_PIXEL_LOOP_Y {

        printf("yi = %d\n", yi);
        loop.startRow(yi);
		
        r32_t *s = (r32_t *)cfaImageAccess.ptrAt(loop.xStart, yi);
        r32_t *d = (r32_t *)cfaBlurredAccess.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X {
            *d = 0.9f * *d + 0.1f * (d[ot5[2]] + d[ot5[10]] + d[ot5[14]] + d[ot5[22]]) * 0.25f;
            s += loop.xStep;
            d += loop.xStep;
		}
	}


    fprintf(stderr, "demosaicRoald2 6\n");


	//////////////// First green interpolation
	
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 4, 4);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);

        r32_t *s = (r32_t *)cfaBlurredAccess.ptrAt(loop.xStart, yi);
        r32_t *d0 = (r32_t *)g1Access.ptrAt(loop.xStart, yi);
        r32_t *d1 = (r32_t *)g2Access.ptrAt(loop.xStart, yi);
        r32_t *d2 = (r32_t *)g3Access.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)directionMapAccess.ptrAt(loop.xStart, yi);


		GRAIN_CFA_PIXEL_LOOP_X
		{
            r32_t values[5];
            r32_t min, max;

			values[0] = s[-2];
			values[1] = s[-1];
			values[2] = s[0];
			values[3] = s[1];
			values[4] = s[2];
			min = GR_MIN(values[1], values[3]);
			max = GR_MAX(values[1], values[3]);
			{
                r32_t aLeft = (values[2] - values[0]) * 0.5f;
                r32_t aRight = (values[4] - values[2]) * 0.5f;
                r32_t b = ((values[1] + aLeft) + (values[3] - aRight)) * 0.5f;
				values[2] = GR_IN_RANGE(b, min, max);
			}
			*d0 = values[2];

			values[0] = s[ot5[2]];
			values[1] = s[ot5[7]];
			values[2] = s[ot5[12]];
			values[3] = s[ot5[17]];
			values[4] = s[ot5[22]];
			min = GR_MIN(values[1], values[3]);
			max = GR_MAX(values[1], values[3]);
			{
                r32_t aAbove = (values[2] - values[0]) * 0.5f;
                r32_t aBelow = (values[4] - values[2]) * 0.5f;
                r32_t b = ((values[1] + aAbove) + (values[3] - aBelow)) * 0.5f;
				values[2] = GR_IN_RANGE(b, min, max);
			}
			*d1 = values[2];

			*d2 = (*d0 + *d1) * 0.5f;

			
            r32_t hMin = GR_MIN(s[-1], s[1]);
            r32_t hMax = GR_MAX(s[-1], s[1]);
            r32_t vMin = GR_MIN(s[ot5[7]], s[ot5[17]]);
            r32_t vMax = GR_MAX(s[ot5[7]], s[ot5[17]]);
			
			if (vMin > hMax || hMin > vMax)
				*dir |= _DIR_HIGH_CONTRAST;
			
            s += loop.xStep;
            d0 += loop.xStep;
            d1 += loop.xStep;
            d2 += loop.xStep;
            dir += loop.xStep;
		}
	}

    fprintf(stderr, "demosaicRoald2 7\n");

	
	////////////////////// Find directions
	
	
    r32_t threshold = demosaicRoald2Settings.dirThreshold;
	
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 4, 4);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        r32_t *s = (r32_t *)g3Access.ptrAt(loop.xStart, yi);
        r32_t *sh = (r32_t *)g1Access.ptrAt(loop.xStart, yi);
        r32_t *sv = (r32_t *)g2Access.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t*)directionMapAccess.ptrAt(loop.xStart, yi);
        GrVec2u8 *dirWeight = (GrVec2u8 *)directionWeightAccess.ptrAt(loop.xStart, yi);

		GRAIN_CFA_PIXEL_LOOP_X
		{
            u8_t mask0 = _demosaicDirectionMask(s, ot5[15], ot5[11], ot5[7], ot5[3]);
            u8_t mask1 = _demosaicDirectionMask(s, ot5[5], ot5[11], ot5[17], ot5[23]);
            u8_t mask2 = _demosaicDirectionMask(s, ot5[1], ot5[7], ot5[13], ot5[19]);
            u8_t mask3 = _demosaicDirectionMask(s, ot5[21], ot5[17], ot5[13], ot5[9]);
            u8_t mask0Rev = Gr::reflectLowNibble(mask0);
            u8_t mask1Rev = Gr::reflectLowNibble(mask1);

			
			if (mask0 == mask1 && std::fabsf(s[ot5[11]] - s[ot5[12]]) > threshold)
			{
				*dir |= _DIR_VER1;
				dirWeight->mY++;
			}
			
			if (mask2 == mask3 && std::fabsf(s[ot5[11]] - s[ot5[12]]) > threshold)
			{
				*dir |= _DIR_VER2;
				dirWeight->mY++;
			}
			
			if (mask2 == mask0Rev && std::fabsf(s[ot5[17]] - s[ot5[12]]) > threshold)
			{
				*dir |= _DIR_HOR1;
				dirWeight->mX++;
			}
			
			if (mask3 == mask1Rev && std::fabsf(s[ot5[17]] - s[ot5[12]]) > threshold)
			{
				*dir |= _DIR_HOR2;
				dirWeight->mX++;
			}
			
            u8_t mask = 0;
			if (s[ot5[10]] > s[ot5[11]]) mask |= 8;
			if (s[ot5[11]] > s[ot5[12]]) mask |= 4;
			if (s[ot5[12]] > s[ot5[13]]) mask |= 2;
			if (s[ot5[13]] > s[ot5[14]]) mask |= 1;
			if (mask == 5 || mask == 10)
				*dir |= _DIR_HOR_ZIPPER;
			
			mask = 0;
			if (s[ot5[2]]  > s[ot5[7]])  mask |= 8;
			if (s[ot5[7]]  > s[ot5[12]]) mask |= 4;
			if (s[ot5[12]] > s[ot5[17]]) mask |= 2;
			if (s[ot5[17]] > s[ot5[22]]) mask |= 1;
			if (mask == 5 || mask == 10)
				*dir |= _DIR_VER_ZIPPER;


            s += loop.xStep;
            dir += loop.xStep;
			dirWeight += loop.xStep;
            sh += loop.xStep;
            sv += loop.xStep;
		}
	}
	

    fprintf(stderr, "demosaicRoald2 8\n");

	////////////// Suppress zipper effects


	green4Image->copyData(green3Image);
	
	
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 4, 4);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        r32_t *s = (r32_t *)g1Access.ptrAt(loop.xStart, yi);
        GrVec2u8 *dirWeight = (GrVec2u8 *)directionWeightAccess.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)directionMapAccess.ptrAt(loop.xStart, yi);
        r32_t *d = (r32_t *)g4Access.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
            i32_t hCount = dirWeight->mX + dirWeight[ot5[6]].mX + dirWeight[ot5[8]].mX + dirWeight[ot5[16]].mX + dirWeight[ot5[18]].mX;
            i32_t vCount = dirWeight->mY + dirWeight[ot5[6]].mY + dirWeight[ot5[8]].mY + dirWeight[ot5[16]].mY + dirWeight[ot5[18]].mY;
			bool hZipper = false;
			bool vZipper = false;
			
			hZipper = *dir & _DIR_HOR_ZIPPER;
			vZipper = *dir & _DIR_VER_ZIPPER;
			
			if (hZipper && vZipper)
			{
				if (hCount >= vCount)
					*d = (s[ot5[11]] + s[ot5[13]]) * 0.5f;
				else
					*d = (s[ot5[7]] + s[ot5[17]]) * 0.5f;
			}
			else
			{
				if (hZipper && hCount)
					*d = (s[ot5[11]] + s[ot5[13]]) * 0.5f;
				if (vZipper && vCount)
					*d = (s[ot5[7]] + s[ot5[17]]) * 0.5f;
			}

            s += loop.xStep;
            d += loop.xStep;
            dir += loop.xStep;
            dirWeight += loop.xStep;
		}
	}
	
    fprintf(stderr, "demosaicRoald2 9\n");

	{
		output->clear();
		copyMosaicValues(output, cfaImage, cfaPattern);
		
        r32_t *s = (r32_t *)g4Access.ptrAt(0, 0);
        GrRGB *d = (GrRGB *)output->pixelDataPtr();
        i32_t n = cfaImage->pixelCount();
		while (n--)
		{
			d->mData[1] = *s;
            s++;
            d++;
		}
	}


    fprintf(stderr, "demosaicRoald2 10\n");

    missingColorsInterpolation(output);

	
	delete green1Image;
	delete green2Image;
	delete green3Image;
	delete green4Image;
	delete directionMap;
	delete cfaBlurred;
}





void GrDemosaic::dcbInterpolateRedAndBlue(GrImage *input, GrImage *output0, GrImage *output1)
{
    GrCFAPixelLoop loop;

    GrImageAccess inputAccess(input);
    GrImageAccess output0Access(output0);
    GrImageAccess output1Access(output1);

	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);

        GrRGB *s = (GrRGB *)inputAccess.ptrAt(loop.xStart, yi);
        GrRGB *d0 = (GrRGB *)output0Access.ptrAt(loop.xStart, yi);
        GrRGB *d1 = (GrRGB *)output1Access.ptrAt(loop.xStart, yi);

        i32_t l = ot3[3];	// Left
        i32_t r = ot3[5];	// Right
        i32_t a = ot3[1];	// Above
        i32_t b = ot3[7];	// Below

		GRAIN_CFA_PIXEL_LOOP_X
		{
			d0->mData[1] = (s[l].mData[1] + s[r].mData[1]) * 0.5f;
			d1->mData[1] = (s[a].mData[1] + s[b].mData[1]) * 0.5f;

			s += loop.xStep;
			d0 += loop.xStep;
            d1 += loop.xStep;
		}
	}
}



void GrDemosaic::dcbColor1(GrImage *input, GrImage *output0, GrImage *output1)
{
    GrCFAPixelLoop loop;

    GrImageAccess inputAccess(input);
    GrImageAccess output0Access(output0);
    GrImageAccess output1Access(output1);

	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *s = (GrRGB *)inputAccess.ptrAt(loop.xStart, yi);
        GrRGB *d0 = (GrRGB *)output0Access.ptrAt(loop.xStart, yi);
        GrRGB *d1 = (GrRGB *)output1Access.ptrAt(loop.xStart, yi);

		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
			{
				// Blue at red
				
				d0->mData[2] = (4 * d0->mData[1] -
						 d0[ot3[0]].mData[1] - d0[ot3[2]].mData[1] - d0[ot3[6]].mData[1] - d0[ot3[8]].mData[1] +
						 s[ot3[0]].mData[2] + s[ot3[2]].mData[2] + s[ot3[6]].mData[2] + s[ot3[8]].mData[2]) * 0.25f;
				d1->mData[2] =	(4 * d1->mData[1] -
						 d1[ot3[0]].mData[1] - d1[ot3[2]].mData[1] - d1[ot3[6]].mData[1] - d1[ot3[8]].mData[1] +
						 s[ot3[0]].mData[2] + s[ot3[2]].mData[2] + s[ot3[6]].mData[2] + s[ot3[8]].mData[2]) * 0.25f;		// Todo: Optimierung möglich!
			}
			else
			{
				// Red at blue
				
				d0->mData[0] = (4 * d0->mData[1] -
						d0[ot3[0]].mData[1] - d0[ot3[2]].mData[1] - d0[ot3[6]].mData[1] - d0[ot3[8]].mData[1] +
						s[ot3[0]].mData[0] + s[ot3[2]].mData[0] + s[ot3[6]].mData[0] + s[ot3[8]].mData[0]) * 0.25f;
				d1->mData[0] = (4 * d1->mData[1] -
						 d1[ot3[0]].mData[1] - d1[ot3[2]].mData[1] - d1[ot3[6]].mData[1] - d1[ot3[8]].mData[1] +
						 s[ot3[0]].mData[0] + s[ot3[2]].mData[0] + s[ot3[6]].mData[0] + s[ot3[8]].mData[0]) * 0.25f;		// Todo: Optimierung möglich!
			}
			
			s += loop.xStep;
            d0 += loop.xStep;
            d1 += loop.xStep;
		}
	}
	

	loop.set(cfaPattern, Gr::CFA_PIXEL_ALL_G, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *s = (GrRGB *)inputAccess.ptrAt(loop.xStart, yi);
        GrRGB *d0 = (GrRGB *)output0Access.ptrAt(loop.xStart, yi);
        GrRGB *d1 = (GrRGB *)output1Access.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
			{
				d0->mData[0] = (s[ot3[3]].mData[0] + s[ot3[5]].mData[0]) * 0.5f;
				d0->mData[2] = (2 * d0->mData[1] - d0[ot3[1]].mData[1] - d0[ot3[7]].mData[1] + s[ot3[1]].mData[2] + s[ot3[7]].mData[2]) * 0.5f;
				
				d1->mData[0] = (2 * d1->mData[1] - d1[ot3[3]].mData[1] - d1[ot3[5]].mData[1] + s[ot3[3]].mData[0] + s[ot3[5]].mData[0]) * 0.5f;
				d1->mData[2] = (s[ot3[1]].mData[2] + s[ot3[7]].mData[2]) * 0.5f;
			}
			else
			{
				d0->mData[0] = (2 * d0->mData[1] - d0[ot3[1]].mData[1] - d0[ot3[7]].mData[1] + s[ot3[1]].mData[0] + s[ot3[7]].mData[0]) * 0.5f;
				d0->mData[2] = (s[ot3[3]].mData[2] + s[ot3[5]].mData[2]) * 0.5f;

				d1->mData[0] = (s[ot3[1]].mData[0] + s[ot3[7]].mData[0]) * 0.5f;
				d1->mData[2] = (2 * d1->mData[1] - d1[ot3[3]].mData[1] - d1[ot3[5]].mData[1] + s[ot3[3]].mData[2] + s[ot3[5]].mData[2]) * 0.5f;
			}
			
			s += loop.xStep;
            d0 += loop.xStep;
            d1 += loop.xStep;
		}
	}
}



void GrDemosaic::dcbDecide(GrImage *input0, GrImage *input1, GrImage *output)
{
	//	Decides the primary green interpolation direction

	
    GrCFAPixelLoop loop;

    GrImageAccess input0Access(input0);
    GrImageAccess input1Access(input1);
    GrImageAccess outputAccess(output);

    
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 2, 2);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *s0 = (GrRGB *)input0Access.ptrAt(loop.xStart, yi);
        GrRGB *s1 = (GrRGB *)input1Access.ptrAt(loop.xStart, yi);
        GrRGB *d = (GrRGB *)outputAccess.ptrAt(loop.xStart, yi);
		
        r32_t current, current2, current3;

        i32_t o0 = ot5[22], o1 = ot5[2], o2 = ot5[10], o3 = ot5[14];	// Outer pixels
        i32_t i0 = ot5[18], i1 = ot5[8], i2 = ot5[16], i3 = ot5[6];	// Innter pixels
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
			{
				current =
					MAX(d[o0].mData[0], GR_MAX(d[o1].mData[0], GR_MAX(d[o2].mData[0], d[o3].mData[0]))) -
					MIN(d[o0].mData[0], GR_MIN(d[o1].mData[0], GR_MIN(d[o2].mData[0], d[o3].mData[0]))) +
					MAX(d[i0].mData[2], GR_MAX(d[i1].mData[2], GR_MAX(d[i2].mData[2], d[i3].mData[2]))) -
					MIN(d[i0].mData[2], GR_MIN(d[i1].mData[2], GR_MIN(d[i2].mData[2], d[i3].mData[2])));
				
				current2 =
					MAX(s0[o0].mData[2], GR_MAX(s0[o1].mData[2], GR_MAX(s0[o2].mData[2], s0[o3].mData[2]))) -
					MIN(s0[o0].mData[2], GR_MIN(s0[o1].mData[2], GR_MIN(s0[o2].mData[2], s0[o3].mData[2]))) +
					MAX(s0[i0].mData[0], GR_MAX(s0[i1].mData[0], GR_MAX(s0[i2].mData[0], s0[i3].mData[0]))) -
					MIN(s0[i0].mData[0], GR_MIN(s0[i1].mData[0], GR_MIN(s0[i2].mData[0], s0[i3].mData[0])));
				
				current3 =
					MAX(s1[o0].mData[2], GR_MAX(s1[o1].mData[2], GR_MAX(s1[o2].mData[2], s1[o3].mData[2]))) -
					MIN(s1[o0].mData[2], GR_MIN(s1[o1].mData[2], GR_MIN(s1[o2].mData[2], s1[o3].mData[2]))) +
					MAX(s1[i0].mData[0], GR_MAX(s1[i1].mData[0], GR_MAX(s1[i2].mData[0], s1[i3].mData[0]))) -
					MIN(s1[i0].mData[0], GR_MIN(s1[i1].mData[0], GR_MIN(s1[i2].mData[0], s1[i3].mData[0])));
			}
			else
			{
				current =
					MAX(d[o0].mData[2], GR_MAX(d[o1].mData[2], GR_MAX(d[o2].mData[2], d[o3].mData[2]))) -
					MIN(d[o0].mData[2], GR_MIN(d[o1].mData[2], GR_MIN(d[o2].mData[2], d[o3].mData[2]))) +
					MAX(d[i0].mData[0], GR_MAX(d[i1].mData[0], GR_MAX(d[i2].mData[0], d[i3].mData[0]))) -
					MIN(d[i0].mData[0], GR_MIN(d[i1].mData[0], GR_MIN(d[i2].mData[0], d[i3].mData[0])));

				current2 =
					MAX(s0[o0].mData[0], GR_MAX(s0[o1].mData[0], GR_MAX(s0[o2].mData[0], s0[o3].mData[0]))) -
					MIN(s0[o0].mData[0], GR_MIN(s0[o1].mData[0], GR_MIN(s0[o2].mData[0], s0[o3].mData[0]))) +
					MAX(s0[i0].mData[2], GR_MAX(s0[i1].mData[2], GR_MAX(s0[i2].mData[2], s0[i3].mData[2]))) -
					MIN(s0[i0].mData[2], GR_MIN(s0[i1].mData[2], GR_MIN(s0[i2].mData[2], s0[i3].mData[2])));
				
				current3 =
					MAX(s1[o0].mData[0], GR_MAX(s1[o1].mData[0], GR_MAX(s1[o2].mData[0], s1[o3].mData[0]))) -
					MIN(s1[o0].mData[0], GR_MIN(s1[o1].mData[0], GR_MIN(s1[o2].mData[0], s1[o3].mData[0]))) +
					MAX(s1[i0].mData[2], GR_MAX(s1[i1].mData[2], GR_MAX(s1[i2].mData[2], s1[i3].mData[2]))) -
					MIN(s1[i0].mData[2], GR_MIN(s1[i1].mData[2], GR_MIN(s1[i2].mData[2], s1[i3].mData[2])));
			}
			
			if (std::fabsf(current - current2) < std::fabsf(current - current3))
				d->mData[1] = s0->mData[1];
			else
				d->mData[1] = s1->mData[1];
			
			s0 += loop.xStep;
            s1 += loop.xStep;
            d += loop.xStep;
		}
	}
}




void GrDemosaic::dcbMap(GrImage *image, GrImage *dirMap)
{
	//	Green is used to create an interpolation direction map saved in dirMap
	//		1 = vertical
	//		0 = horizontal

	
    GrCFAPixelLoop loop;
    
    GrImageAccess imageAccess(image);
    GrImageAccess dirMapAccess(dirMap);

	loop.set(cfaPattern, Gr::CFA_PIXEL_ALL, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)dirMapAccess.ptrAt(loop.xStart, yi);

		GRAIN_CFA_PIXEL_LOOP_X
		{
            r32_t dl = d[ot3[3]].mData[1];	// Left
            r32_t dr = d[ot3[5]].mData[1];	// Right
            r32_t da = d[ot3[1]].mData[1];	// Above
            r32_t db = d[ot3[7]].mData[1];	// Below

            r32_t h = dl + dr;
            r32_t v = da + db;
			
			if (d->mData[1] > (h + v) / 4.0)
				*dir = ((MIN(dl, dr) + h) < (MIN(da, db) + v));
			else
				*dir = ((MAX(dl, dr) + h) > (MAX(da, db) + v));

			d += loop.xStep;
            dir += loop.xStep;
		}
	}
}



void GrDemosaic::dcbCorrection(GrImage *image, GrImage *dirMap)
{
	//	Interpolated green pixels are corrected using the map


    GrCFAPixelLoop loop;
	
    GrImageAccess imageAccess(image);
    GrImageAccess dirMapAccess(dirMap);

	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 2, 2);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)dirMapAccess.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
            i32_t current =
				4 * *dir +
				2 * (dir[ot5[7]] + dir[ot5[17]] + dir[ot5[11]] + dir[ot5[13]]) +
					 dir[ot5[2]] + dir[ot5[22]] + dir[ot5[10]] + dir[ot5[14]];

			d->mData[1] = ((r32_t)(16 - current) * (d[ot5[11]].mData[1] + d[ot5[13]].mData[1]) * 0.5f +
					(r32_t)current * (d[ot5[7]].mData[1] + d[ot5[17]].mData[1]) * 0.5f) / 16.0f;

			d += loop.xStep;
            dir += loop.xStep;
		}
	}
}


void GrDemosaic::dcbColor(GrImage *image)
{
	//	Missing colors are interpolated

	
    GrCFAPixelLoop loop;

    GrImageAccess imageAccess(image);
    
	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);

        i32_t o0 = ot3[0], o1 = ot3[2], o2 = ot3[6], o3 = ot3[8];
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
			{
				d->mData[2] = (4 * d->mData[1] -
						d[o0].mData[1] - d[o1].mData[1] - d[o2].mData[1] - d[o3].mData[1] +
						d[o0].mData[2] + d[o1].mData[2] + d[o2].mData[2] + d[o3].mData[2]) * 0.25f;
			}
			else
			{
				d->mData[0] = (4 * d->mData[1] -
						d[o0].mData[1] - d[o1].mData[1] - d[o2].mData[1] - d[o3].mData[1] +
						d[o0].mData[0] + d[o1].mData[0] + d[o2].mData[0] + d[o3].mData[0]) * 0.25f;
			}
			
			d += loop.xStep;
		}
	}

	
	loop.set(cfaPattern, Gr::CFA_PIXEL_ALL_G, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
		
        i32_t l = ot3[3], r = ot3[5], a = ot3[1], b = ot3[7];

		GRAIN_CFA_PIXEL_LOOP_X
		{
			if (loop.redRow)
			{
				d->mData[0] = d->mData[1] + (-d[r].mData[1] - d[l].mData[1] + d[r].mData[0] + d[l].mData[0]) * 0.5f;
				d->mData[2] = d->mData[1] + (-d[b].mData[1] - d[a].mData[1] + d[b].mData[2] + d[a].mData[2]) * 0.5f;
			}
			else
			{
				d->mData[2] = d->mData[1] + (-d[r].mData[1] - d[l].mData[1] + d[r].mData[2] + d[l].mData[2]) * 0.5f;
				d->mData[0] = d->mData[1] + (-d[b].mData[1] - d[a].mData[1] + d[b].mData[0] + d[a].mData[0]) * 0.5f;
			}
			
			d += loop.xStep;
		}
	}
}




void GrDemosaic::dcbPP(GrImage *image)
{
	//	R and B smoothing using green contrast, all pixels except 2 pixel wide border


    GrCFAPixelLoop loop;
    
    GrImageAccess imageAccess(image);

	loop.set(cfaPattern, Gr::CFA_PIXEL_ALL, width, height, 1, 1);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);

        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
		
        r32_t r1, g1, b1;

		GRAIN_CFA_PIXEL_LOOP_X
		{
			r1 = (d[ot3[3]].mData[0] + d[ot3[5]].mData[0] + d[ot3[1]].mData[0] + d[ot3[7]].mData[0] + d[ot3[0]].mData[0] + d[ot3[8]].mData[0] + d[ot3[2]].mData[0] + d[ot3[6]].mData[0]) * 0.125f;
			g1 = (d[ot3[3]].mData[1] + d[ot3[5]].mData[1] + d[ot3[1]].mData[1] + d[ot3[7]].mData[1] + d[ot3[0]].mData[1] + d[ot3[8]].mData[1] + d[ot3[2]].mData[1] + d[ot3[6]].mData[1]) * 0.125f;
			b1 = (d[ot3[3]].mData[2] + d[ot3[5]].mData[2] + d[ot3[1]].mData[2] + d[ot3[7]].mData[2] + d[ot3[0]].mData[2] + d[ot3[8]].mData[2] + d[ot3[2]].mData[2] + d[ot3[6]].mData[2]) * 0.125f;

			d->mData[0] = r1 + (d->mData[1] - g1);
			d->mData[2] = b1 + (d->mData[1] - g1);

			d += loop.xStep;
		}
	}
}



void GrDemosaic::dcbCorrection2(GrImage *image, GrImage *dirMap)
{
	//	Interpolated green pixels are corrected using the map with contrast correction

	
    GrCFAPixelLoop loop;
	
    GrImageAccess imageAccess(image);
    GrImageAccess dirMapAccess(dirMap);

	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 2, 2);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)dirMapAccess.ptrAt(loop.xStart, yi);
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
            i32_t current =
				4 * *dir +
				2 * (dir[ot5[7]] + dir[ot5[17]] + dir[ot5[11]] + dir[ot5[13]]) +
				dir[ot5[2]] + dir[ot5[22]] + dir[ot5[10]] + dir[ot5[14]];

			if (loop.redRow)
			{
				d->mData[1] = ((r32_t)(16 - current) * ((d[ot5[11]].mData[1] + d[ot5[13]].mData[1]) * 0.5f +
						d->mData[0] - (d[ot5[14]].mData[0] + d[ot5[10]].mData[0]) * 0.5f) +
						(r32_t)current * ((d[ot5[7]].mData[1] + d[ot5[17]].mData[1]) * 0.5f + d->mData[0] - (d[ot5[22]].mData[0] + d[ot5[2]].mData[0]) * 0.5f)) / 16.0f;
			}
			else
			{
				d->mData[1] = ((r32_t)(16 - current) * ((d[ot5[11]].mData[1] + d[ot5[13]].mData[1]) * 0.5f +
						d->mData[2] - (d[ot5[14]].mData[2] + d[ot5[10]].mData[2]) * 0.5f) +
						(r32_t)current * ((d[ot5[7]].mData[1] + d[ot5[17]].mData[1]) * 0.5f + d->mData[2] - (d[ot5[22]].mData[2] + d[ot5[2]].mData[2]) * 0.5f)) / 16.0f;
			}
			
			d += loop.xStep;
            dir += loop.xStep;
		}
	}
}




void GrDemosaic::dcbRefinement(GrImage *image, GrImage *dirMap)
{
    GrCFAPixelLoop loop;
	
    GrImageAccess imageAccess(image);
    GrImageAccess dirMapAccess(dirMap);

	loop.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 3, 3);
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
        GrRGB *d = (GrRGB *)imageAccess.ptrAt(loop.xStart, yi);
        u8_t *dir = (u8_t *)dirMapAccess.ptrAt(loop.xStart, yi);

        i32_t current;
        r32_t f[5], g1, g2;
		
		GRAIN_CFA_PIXEL_LOOP_X
		{
			current =
				4 * *dir +
				2 * (dir[ot5[17]] + dir[ot5[7]] + dir[ot5[11]] + dir[ot5[13]]) +
				dir[ot5[22]] + dir[ot5[2]] + dir[ot5[10]] + dir[ot5[14]];

			if (loop.redRow)
			{
				if (d->mData[0] > SMALLEST_FLOAT)
				{
					f[0] = (d[ot5[7]].mData[1] + d[ot5[17]].mData[1]) / (2.0f * d->mData[0]);
					f[1] = d[ot5[2]].mData[0] > 0.0f ? 2.0f * d[ot5[7]].mData[1] / (d[ot5[2]].mData[0] + d->mData[0]) : f[0];
					f[2] = d[ot5[2]].mData[0] > 0.0f ? (d[ot5[7]].mData[1] + d[ot7[3]].mData[1]) / (2.0f * d[ot5[2]].mData[0]) : f[0];
					f[3] = d[ot5[22]].mData[0] > 0.0f ? 2.0f * d[ot5[17]].mData[1] / (d[ot5[22]].mData[0] + d->mData[0]) : f[0];
					f[4] = d[ot5[22]].mData[0] > 0.0f ? (d[ot5[17]].mData[1] + d[ot7[45]].mData[1]) / (2.0f * d[ot5[22]].mData[0]) : f[0];
					g1 = (5.0f * f[0] + 3.0f * f[1] + f[2] + 3.0f * f[3] + f[4]) / 13.0f;
					
					f[0] = (d[ot5[11]].mData[1] + d[ot5[13]].mData[1]) / (2.0f * d->mData[0]);
					f[1] = d[ot5[10]].mData[0] > 0.0f ? 2.0f * d[ot5[11]].mData[1] / (d[ot5[10]].mData[0] + d->mData[0]) : f[0];
					f[2] = d[ot5[10]].mData[0] > 0.0f ? (d[ot5[11]].mData[1] + d[ot7[21]].mData[1]) / (2.0f * d[ot5[10]].mData[0]) : f[0];
					f[3] = d[ot5[14]].mData[0] > 0.0f ? 2.0f * d[ot5[13]].mData[1] / (d[ot5[14]].mData[0] + d->mData[0]) : f[0];
					f[4] = d[ot5[14]].mData[0] > 0.0f ? (d[ot5[13]].mData[1] + d[ot7[27]].mData[1]) / (2.0f * d[ot5[14]].mData[0]) : f[0];
					g2 = (5.0f * f[0] + 3.0f * f[1] + f[2] + 3.0f * f[3] + f[4]) / 13.0f;
					
					d->mData[1] = (d->mData[0]) * ((r32_t)current * g1 + (r32_t)(16 - current) * g2) / 16.0f;
				}
				else
					d->mData[1] = d->mData[0];
			}
			else
			{
				if (d->mData[2] > SMALLEST_FLOAT)
				{
					f[0] = (d[ot5[7]].mData[1] + d[ot5[17]].mData[1]) / (2.0f * d->mData[2]);
					f[1] = d[ot5[2]].mData[2] > 0.0f ? 2.0f * d[ot5[7]].mData[1] / (d[ot5[2]].mData[2] + d->mData[2]) : f[0];
					f[2] = d[ot5[2]].mData[2] > 0.0f ? (d[ot5[7]].mData[1] + d[ot7[3]].mData[1]) / (2.0f * d[ot5[2]].mData[2]) : f[0];
					f[3] = d[ot5[22]].mData[2] > 0.0f ? 2.0f * d[ot5[17]].mData[1] / (d[ot5[22]].mData[2] + d->mData[2]) : f[0];
					f[4] = d[ot5[22]].mData[2] > 0.0f ? (d[ot5[17]].mData[1] + d[ot7[45]].mData[1]) / (2.0f * d[ot5[22]].mData[2]) : f[0];
					g1 = (5.0f * f[0] + 3.0f * f[1] + f[2] + 3.0f * f[3] + f[4]) / 13.0f;
					
					f[0] = (d[ot5[11]].mData[1] + d[ot5[13]].mData[1]) / (2.0f * d->mData[2]);
					f[1] = d[ot5[10]].mData[2] > 0.0f ? 2.0f * d[ot5[11]].mData[1] / (d[ot5[10]].mData[2] + d->mData[2]) : f[0];
					f[2] = d[ot5[10]].mData[2] > 0.0f ? (d[ot5[11]].mData[1] + d[ot7[21]].mData[1]) / (2.0f * d[ot5[10]].mData[2]) : f[0];
					f[3] = d[ot5[14]].mData[2] > 0.0f ? 2.0f * d[ot5[13]].mData[1] / (d[ot5[14]].mData[2] + d->mData[2]) : f[0];
					f[4] = d[ot5[14]].mData[2] > 0.0f ? (d[ot5[13]].mData[1] + d[ot7[27]].mData[1]) / (2.0f * d[ot5[14]].mData[2]) : f[0];
					g2 = (5.0f * f[0] + 3.0f * f[1] + f[2] + 3.0f * f[3] + f[4]) / 13.0f;
					
					d->mData[1] = (d->mData[2]) * ((r32_t)current * g1 + (r32_t)(16 - current) * g2) / 16.0f;
				}
				else
					d->mData[1] = d->mData[2];
			}
			
			
			// Get rid of overshooted pixels
			
            r32_t v;
			g1 = g2 = d[ot3[0]].mData[1];
			v = d[ot3[1]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[2]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[3]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[5]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[6]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[7]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			v = d[ot3[8]].mData[1]; if (v < g1) g1 = v; if (v > g2) g2 = v;
			d->mData[1] = GR_IN_RANGE(d->mData[1], g1, g2);

			
			d += loop.xStep;
            dir += loop.xStep;
		}
	}
}




void GrDemosaic::demosaicDCB2(GrImage *cfaImage, GrImage *output)
{
    /*
	if (!output->setTypeAndSize(GrImage::TYPE_RGB, cfaImage->getWidth(), cfaImage->getHeight()))
		return;


    GrImage *image  = new GrImage(GrImage::TYPE_RGB, width, height);
    GrImage *image2 = new GrImage(image);
    GrImage *image3 = new GrImage(image);
    GrImage *dirMap = new GrImage(GrColorModel::Lumina, width, height, GrDataType::UInt8);

	// Todo: Error handling
	
	if (!image->usable())  { printf("Error: image is useless!\n"); return; }
	if (!image2->usable()) { printf("Error: image2 is useless!\n"); return; }
	if (!image3->usable()) { printf("Error: image3 is useless!\n"); return; }
	if (!dirMap->usable()) { printf("Error: dirMap is useless!\n"); return; }
	
	copyMosaicValues(image, cfaImage, cfaPattern);

	dcbInterpolateRedAndBlue(image, image2, image3);
	dcbColor1(image, image2, image3);
	dcbDecide(image2, image3, image);

    u8_t planesIndizes[2][2] = { { 0, 0 }, { 2, 2 } };
	image2->copyPlanes(image, planesIndizes, 2);
	

	nyquist(image);
	nyquist(image);
	nyquist(image);
	dcbMap(image, dirMap);
	dcbCorrection(image, dirMap);

	dcbColor(image);
	dcbPP(image);
	
	dcbMap(image, dirMap);
	dcbCorrection2(image, dirMap);

	dcbMap(image, dirMap);
	dcbCorrection(image, dirMap);
	dcbMap(image, dirMap);
	dcbCorrection(image, dirMap);
	dcbMap(image, dirMap);
	dcbCorrection(image, dirMap);

	dcbMap(image, dirMap);
	image->copyPlanes(image2, planesIndizes, 2);
	dcbColor(image);


	dcbRefinement(image, dirMap);
	missingColorsInterpolation(image);

	
	
//	output->copyData(dirMap);
//	output->scale(255.0);

	output->copyData(image);
	
	delete image;
	delete image2;
	delete image3;
	delete dirMap;
     */
}






void GrDemosaic::copyMosaicValues(GrImage *image, GrImage *cfaImage, i16_t cfaPattern) {
    
    if (image->colorModel() != GrColorModel::RGB || cfaImage->colorModel() != GrColorModel::Lumina)
        return;
        
    if (!image->sameSize(cfaImage))
        return;

    GrCFAPixelLoop loop;
    
    loop.set(cfaPattern, Gr::CFA_PIXEL_ALL, image->width(), image->height(), 0, 0);
    r32_t *s = (r32_t *)cfaImage->pixelDataPtr();
    GrRGB * d = (GrRGB *)image->pixelDataPtr();
    
    GRAIN_CFA_PIXEL_LOOP_Y {
        loop.startRow(yi);

        GRAIN_CFA_PIXEL_LOOP_X {
            switch (loop.getPixelType(xi, yi)) {
                case Gr::CFA_G_R:
                case Gr::CFA_G_B:
                    d->mData[1] = *s;
                    break;
                case Gr::CFA_R:
                    d->mData[0] = *s;
                    break;
                case Gr::CFA_B:
                    d->mData[2] = *s;
                    break;
            }
            
            s += loop.xStep;
            d += loop.xStep;
        }
    }
}



bool GrDemosaic::cfaSimpleGreenInterpolation(GrImage *image, i16_t cfaPattern) {

    if (!image)
        return false;

    if (image->componentCount() != 1 && image->componentCount() != 3)
        return false;

    i32_t width = image->width();
    i32_t height = image->height();
    i32_t depth = image->componentCount();
    
    GrCFAPixelLoop pixelLoopVars;
    pixelLoopVars.set(cfaPattern, Gr::CFA_PIXEL_R_AND_B, width, height, 1, 1);

    GrImageAccess imageAccess(image);

    i32_t greenOffset = depth == 3 ? 1 : 0;
    i32_t o0 = -width * depth + greenOffset;
    i32_t o1 = -depth + greenOffset;
    i32_t o2 = depth + greenOffset;
    i32_t o3 = width * depth + greenOffset;

    for (i32_t yi = pixelLoopVars.yStart; yi <= pixelLoopVars.yEnd; yi += pixelLoopVars.yStep)
    {
        bool oddRow = yi & 1;
        
        i32_t xStart = pixelLoopVars.xStarts[oddRow];
        i32_t xEnd = pixelLoopVars.xEnds[oddRow];
        i32_t xStep = pixelLoopVars.xSteps[oddRow];

        r32_t *p = (r32_t *)imageAccess.ptrAt(xStart, yi);
        i32_t pStep = xStep * depth;
        for (i32_t xi = xStart; xi <= xEnd; xi += xStep)
        {
            p[greenOffset] = (p[o0] + p[o1] + p[o2] + p[o3]) / 4.0f;
            p += pStep;
        }
    }
    
    return true;
}
