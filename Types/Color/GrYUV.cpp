//
//  GrYUV.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrYUV.h"
#include "GrRGB.h"
#include "GrMat3.h"



const GrMat3f GrYUV::gToRGBMatrix601(1, 0, 1.4020f, 1, -0.3441f, -0.7141f, 1, 1.7720f, 0);
const GrMat3f GrYUV::gToRGBMatrix709(1, 0, 1.5748f, 1, -0.1873f, -0.4681f, 1, 1.8556f, 0);
const GrMat3f GrYUV::gFromRGBMatrix601(0.29899f, 0.58702f, 0.11399f, -0.16873f, -0.33127f, 0.50001f, 0.50001f, -0.41870f, -0.08131f);
const GrMat3f GrYUV::gFromRGBMatrix709(0.212593f, 0.715215f, 0.072192f, -0.114569f, -0.385436f, 0.500004f, 0.500004f, -0.454162f, -0.045842f);



GrYUV::GrYUV(const GrRGB &rgb, GrColorSpace colorSpace) noexcept {
	
	switch (colorSpace) {
		case GrColorSpace::Rec601:
			setRGB601(rgb);
			break;

		case GrColorSpace::Rec709:
		default:
			setRGB709(rgb);
			break;
	}
}



// Set



void GrYUV::setRGB601(const GrRGB &rgb) noexcept {

	GrColor::rgb_to_yuv601(rgb.mData, mData);
}



void GrYUV::setRGB709(const GrRGB &rgb) noexcept  {

	GrColor::rgb_to_yuv709(rgb.mData, mData);
}

