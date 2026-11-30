//
//  GrCDL.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrCDL.h"



void GrCDL::init() noexcept {

	mBlackPoint = 0.063f;
	mLift = 0.0f;
	mGamma = 2.0f;
	mGain = 2.0f;
	mLiftHSV.set(0.0f, 0.0f, 0.0f);
	mGammaHSV.set(0.0f, 0.0f, 0.5f);
	mGainHSV.set(0.0f, 0.0f, 0.5f);
}



void GrCDL::buildCDL_RGB(GrCDL_RGB &outCDLRGB) const noexcept {

	// Lift
	
	outCDLRGB.mLiftRGB = GrRGB(mLiftHSV);
	outCDLRGB.mLiftRGB += mLift;
	
	
	// Gamma
	
	GrHSV gammaInv;
	gammaInv.mData[0] = mGammaHSV.mData[0] + 0.5f;
	if (gammaInv.mData[0] > 1.0f)
		gammaInv.mData[0] -= 1.0f;
	
	gammaInv.mData[1] = mGammaHSV.mData[1];
	gammaInv.mData[2] = 1.0f - mGammaHSV.mData[2];
	gammaInv.mData[2] = GR_IN_RANGE(gammaInv.mData[2], 0.0001f, 1.0f);
	
	outCDLRGB.mGammaRGB = GrRGB(gammaInv);
	
	outCDLRGB.mGammaRGB *= mGamma;
	outCDLRGB.mGammaRGB.clamp(0.0001f, 1000.0f);
	
	
	// Gain
	
	outCDLRGB.mGainRGB = GrRGB(mGainHSV);
	outCDLRGB.mGainRGB *= mGain;
	
	
	// Shift values, necessary for black point
	
	outCDLRGB.mShift1RGB.mData[0] = mBlackPoint - outCDLRGB.mLiftRGB.mData[0];
	outCDLRGB.mShift1RGB.mData[1] = mBlackPoint - outCDLRGB.mLiftRGB.mData[1];
	outCDLRGB.mShift1RGB.mData[2] = mBlackPoint - outCDLRGB.mLiftRGB.mData[2];
	
	outCDLRGB.mShift2RGB.mData[0] = outCDLRGB.mLiftRGB.mData[0] + outCDLRGB.mShift1RGB.mData[0];
	outCDLRGB.mShift2RGB.mData[1] = outCDLRGB.mLiftRGB.mData[1] + outCDLRGB.mShift1RGB.mData[1];
	outCDLRGB.mShift2RGB.mData[2] = outCDLRGB.mLiftRGB.mData[2] + outCDLRGB.mShift1RGB.mData[2];
}

