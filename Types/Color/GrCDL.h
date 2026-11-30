//
//  GrCDL.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief Color Decision List (CDL) Description.
 *
 *  A Color Decision List (CDL) is a standardized method for communicating color adjustments and corrections in video editing and color grading workflows.
 *  CDLs encapsulate sets of instructions that define color transformations, enhancements, and corrections to be applied to video footage.
 *  They include parameters such as lift, gamma, and gain that control the shadows, midtones, and highlights of the image.
 *
 *  CDLs enable consistent color grading across different software applications and systems involved in post-production.
 *  They provide a reliable way to transfer and apply color adjustments between platforms, ensuring that the intended visual style is maintained.
 *  In the film and broadcast industries, CDLs facilitate collaboration and accurate color reproduction from one stage of production to another.
 *
 *  By using CDLs, colorists and editors can efficiently achieve the desired color look while maintaining uniformity and accuracy in color grading workflows.
 */

#ifndef __GrCDL_h__
#define __GrCDL_h__

#include "GrOb.h"
#include "GrRGB.h"
#include "GrHSV.h"



class GrCDL_RGB {

public:
	GrRGB mLiftRGB;
	GrRGB mGammaRGB;
	GrRGB mGainRGB;
	GrRGB mShift1RGB;
	GrRGB mShift2RGB;
};



class GrCDL {

public:
	r32_t mBlackPoint = 0.063f;
	r32_t mLift = 0.0f;
	r32_t mGamma = 2.0f;
	r32_t mGain = 2.0f;
	GrHSV mLiftHSV = { 0.0f, 0.0f, 0.0f };
	GrHSV mGammaHSV = { 0.0f, 0.0f, 0.5f };
	GrHSV mGainHSV = { 0.0f, 0.0f, 0.5f };

	
public:
	GrCDL() noexcept {}
	~GrCDL() noexcept {}

	void init() noexcept;
	void buildCDL_RGB(GrCDL_RGB &outCDL_RGB) const noexcept;
};


#endif  /* __GrCDL_h__ */
