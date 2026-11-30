//
//  GrCIEXYZ.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrCIEXYZ.h"
#include "GrRGB.h"
#include "GrCIExyY.h"



const GrMat3f GrCIEXYZ::gToRGBMatrices[RGB_MATRIX_COUNT] = {

	GrMat3f(3.1338561f, -1.6168667f, -0.4906146f,
			-0.9787684f, 1.9161415f, 0.0334540f,
			0.0719453f, -0.2289914f, 1.4052427f),	// D50_sRGB
	
	GrMat3f(2.3638081f, -0.8676030f, -0.4988161f,
			-0.5005940f, 1.3962369f, 0.1047562f,
			0.0141712f, -0.0306400f, 1.2323842f),	// D50_CIE
	
	GrMat3f(1.9624274f, -0.6105343f, -0.3413404f,
			-0.9787684f, 1.9161415f, 0.0334540f,
			0.0286869f, -0.1406752f, 1.3487655f),	// D50_Adobe1998
	
	GrMat3f(2.8510695f, -1.3605261f, -0.4708281f,
			-1.0927680f, 2.0348871f, 0.0227598f,
			0.1027403f, -0.2964984f, 1.4510659f),	// D50_Apple
	
	GrMat3f(1.3459433f, -0.2556075f, -0.0511118f,
			-0.5445989f, 1.5081673f, 0.0205351f,
			0, 0, 1.2118128f),						// D50_KodakProPhoto
	
	GrMat3f(3.2404542f, -1.5371385f, -0.4985314f,
			-0.9692660f, 1.8760108f, 0.0415560f,
			0.0556434f, -0.2040259f, 1.0572252f),	// D65_sRGB
	
	GrMat3f(2.0413690f, -0.5649464f, -0.3446944f,
			-0.9692660f, 1.8760108f, 0.0415560f,
			0.0134474f, -0.1183897f, 1.0154096f),	// D65_Adobe1998
	
	GrMat3f(2.9515373f, -1.2894116f, -0.4738445f,
			-1.0851093f, 1.9908566f, 0.0372026f,
			0.0854934f, -0.2694964f, 1.0912975f)	// D65_Apple
};



const GrMat3f GrCIEXYZ::gFromRGBMatrices[RGB_MATRIX_COUNT] = {
	
	GrMat3f(0.4360747f, 0.3850649f, 0.1430804f,
			0.2225045f, 0.7168786f, 0.0606169f,
			0.0139322f, 0.0971045f, 0.7141733f),	// D50_sRGB

	GrMat3f(0.4868870f, 0.3062984f, 0.1710347f,
			0.1746583f, 0.8247541f, 0.0005877f,
			-0.0012563f, 0.0169832f, 0.8094831f),	// D50_CIE
	
	GrMat3f(0.6097559f, 0.2052401f, 0.1492240f,
			0.3111242f, 0.6256560f, 0.0632197f,
			0.0194811f, 0.0608902f, 0.7448387f),	// D50_Adobe1998
	
	GrMat3f(0.4755678f, 0.3396722f, 0.1489800f,
			0.2551812f, 0.6725693f, 0.0722496f,
			0.0184697f, 0.1133771f, 0.6933632f),	// D50_Apple
	
	GrMat3f(0.7976749f, 0.1351917f, 0.0313534f,
			0.2880402f, 0.7118741f, 0.0000857f,
			0, 0, 0.8252100f),						// D50_KodakProPhoto
	
	GrMat3f(0.4124564f, 0.3575761f, 0.1804375f,
			0.2126729f, 0.7151522f, 0.0721750f,
			0.0193339f, 0.1191920f, 0.9503041f),	// D65_sRGB
	
	GrMat3f(0.5767309f, 0.1855540f, 0.1881852f,
			0.2973769f, 0.6273491f, 0.0752741f,
			0.0270343f, 0.0706872f, 0.9911085f),	// D65_Adobe1998
	
	GrMat3f(0.4497288f, 0.3162486f, 0.1844926f,
			0.2446525f, 0.6720283f, 0.0833192f,
			0.0251848f, 0.1411824f, 0.9224628f),	// D65_Apple
};



GrCIEXYZ::GrCIEXYZ(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {

	rgb.transform(toRGBMatrix(colorSpace, calibrationReference), *this);
}



GrCIEXYZ::GrCIEXYZ(const GrCIExyY &xyY) noexcept {

	xyY.toCIEXYZ(*this);
}



const GrMat3f GrCIEXYZ::fromRGBMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
	
	i32_t matrixIndex = -1;
	switch (calibrationReference) {
		case GrColorCalibrationReference::D50:
			switch (colorSpace) {
				case GrColorSpace::sRGB:			matrixIndex = (i32_t)RGBMatrixType::D50_sRGB; break;
				case GrColorSpace::CIE:				matrixIndex = (i32_t)RGBMatrixType::D50_CIE; break;
				case GrColorSpace::AdobeRGB_1998:	matrixIndex = (i32_t)RGBMatrixType::D50_Adobe1998; break;
				case GrColorSpace::Apple:			matrixIndex = (i32_t)RGBMatrixType::D50_Apple; break;
				case GrColorSpace::ProPhoto:		matrixIndex = (i32_t)RGBMatrixType::D50_KodakProPhoto; break;
				default: break;
			}
			break;
			
		case GrColorCalibrationReference::D65:
			switch (colorSpace) {
				case GrColorSpace::sRGB:			matrixIndex = (i32_t)RGBMatrixType::D65_sRGB; break;
				case GrColorSpace::AdobeRGB_1998:	matrixIndex = (i32_t)RGBMatrixType::D65_Adobe1998; break;
				case GrColorSpace::Apple:			matrixIndex = (i32_t)RGBMatrixType::D65_Apple; break;
				default: break;
			}
			break;
			
		default: break;
	}

	matrixIndex = Gr::checkIndexInt32(matrixIndex, 0, RGB_MATRIX_COUNT - 1, (i32_t)RGBMatrixType::D50_sRGB);
	return GrCIEXYZ::gFromRGBMatrices[matrixIndex];
}



const GrMat3f GrCIEXYZ::toRGBMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
	
	i32_t matrixIndex = -1;
	switch (calibrationReference) {
		case GrColorCalibrationReference::D50:
			switch (colorSpace) {
				case GrColorSpace::sRGB:			matrixIndex = (i32_t)RGBMatrixType::D50_sRGB; break;
				case GrColorSpace::CIE:				matrixIndex = (i32_t)RGBMatrixType::D50_CIE; break;
				case GrColorSpace::AdobeRGB_1998:	matrixIndex = (i32_t)RGBMatrixType::D50_Adobe1998; break;
				case GrColorSpace::Apple:			matrixIndex = (i32_t)RGBMatrixType::D50_Apple; break;
				case GrColorSpace::ProPhoto:		matrixIndex = (i32_t)RGBMatrixType::D50_KodakProPhoto; break;
				default: break;
			}
			break;
			
		case GrColorCalibrationReference::D65:
			switch (colorSpace) {
				case GrColorSpace::sRGB:			matrixIndex = (i32_t)RGBMatrixType::D65_sRGB; break;
				case GrColorSpace::AdobeRGB_1998:	matrixIndex = (i32_t)RGBMatrixType::D65_Adobe1998; break;
				case GrColorSpace::Apple:			matrixIndex = (i32_t)RGBMatrixType::D65_Apple; break;
				default: break;
			}
			break;
			
		default: break;
	}

	matrixIndex = Gr::checkIndexInt32(matrixIndex, 0, RGB_MATRIX_COUNT - 1, (i32_t)RGBMatrixType::D50_sRGB);
	return GrCIEXYZ::gToRGBMatrices[matrixIndex];
}



/*
 *	Set
 *
 ********************************************************************************/



void GrCIEXYZ::setKelvin(r32_t temperature) noexcept {

	//	From http://www.physics.sfasu.edu/astro/color/blackbodyc.txt

	r64_t fColorMatch[][3] = {
		{ 0.0014, 0.0000, 0.0065 },
		{ 0.0022, 0.0001, 0.0105 },
		{ 0.0042, 0.0001, 0.0201 },
		{ 0.0076, 0.0002, 0.0362 },
		{ 0.0143, 0.0004, 0.0679 },
		{ 0.0232, 0.0006, 0.1102 },
		{ 0.0435, 0.0012, 0.2074 },
		{ 0.0776, 0.0022, 0.3713 },
		{ 0.1344, 0.0040, 0.6456 },
		{ 0.2148, 0.0073, 1.0391 },
		{ 0.2839, 0.0116, 1.3856 },
		{ 0.3285, 0.0168, 1.6230 },
		{ 0.3483, 0.0230, 1.7471 },
		{ 0.3481, 0.0298, 1.7826 },
		{ 0.3362, 0.0380, 1.7721 },
		{ 0.3187, 0.0480, 1.7441 },
		{ 0.2908, 0.0600, 1.6692 },
		{ 0.2511, 0.0739, 1.5281 },
		{ 0.1954, 0.0910, 1.2876 },
		{ 0.1421, 0.1126, 1.0419 },
		{ 0.0956, 0.1390, 0.8130 },
		{ 0.0580, 0.1693, 0.6162 },
		{ 0.0320, 0.2080, 0.4652 },
		{ 0.0147, 0.2586, 0.3533 },
		{ 0.0049, 0.3230, 0.2720 },
		{ 0.0024, 0.4073, 0.2123 },
		{ 0.0093, 0.5030, 0.1582 },
		{ 0.0291, 0.6082, 0.1117 },
		{ 0.0633, 0.7100, 0.0782 },
		{ 0.1096, 0.7932, 0.0573 },
		{ 0.1655, 0.8620, 0.0422 },
		{ 0.2257, 0.9149, 0.0298 },
		{ 0.2904, 0.9540, 0.0203 },
		{ 0.3597, 0.9803, 0.0134 },
		{ 0.4334, 0.9950, 0.0087 },
		{ 0.5121, 1.0000, 0.0057 },
		{ 0.5945, 0.9950, 0.0039 },
		{ 0.6784, 0.9786, 0.0027 },
		{ 0.7621, 0.9520, 0.0021 },
		{ 0.8425, 0.9154, 0.0018 },
		{ 0.9163, 0.8700, 0.0017 },
		{ 0.9786, 0.8163, 0.0014 },
		{ 1.0263, 0.7570, 0.0011 },
		{ 1.0567, 0.6949, 0.0010 },
		{ 1.0622, 0.6310, 0.0008 },
		{ 1.0456, 0.5668, 0.0006 },
		{ 1.0026, 0.5030, 0.0003 },
		{ 0.9384, 0.4412, 0.0002 },
		{ 0.8544, 0.3810, 0.0002 },
		{ 0.7514, 0.3210, 0.0001 },
		{ 0.6424, 0.2650, 0.0000 },
		{ 0.5419, 0.2170, 0.0000 },
		{ 0.4479, 0.1750, 0.0000 },
		{ 0.3608, 0.1382, 0.0000 },
		{ 0.2835, 0.1070, 0.0000 },
		{ 0.2187, 0.0816, 0.0000 },
		{ 0.1649, 0.0610, 0.0000 },
		{ 0.1212, 0.0446, 0.0000 },
		{ 0.0874, 0.0320, 0.0000 },
		{ 0.0636, 0.0232, 0.0000 },
		{ 0.0468, 0.0170, 0.0000 },
		{ 0.0329, 0.0119, 0.0000 },
		{ 0.0227, 0.0082, 0.0000 },
		{ 0.0158, 0.0057, 0.0000 },
		{ 0.0114, 0.0041, 0.0000 },
		{ 0.0081, 0.0029, 0.0000 },
		{ 0.0058, 0.0021, 0.0000 },
		{ 0.0041, 0.0015, 0.0000 },
		{ 0.0029, 0.0010, 0.0000 },
		{ 0.0020, 0.0007, 0.0000 },
		{ 0.0014, 0.0005, 0.0000 },
		{ 0.0010, 0.0004, 0.0000 },
		{ 0.0007, 0.0002, 0.0000 },
		{ 0.0005, 0.0002, 0.0000 },
		{ 0.0003, 0.0001, 0.0000 },
		{ 0.0002, 0.0001, 0.0000 },
		{ 0.0002, 0.0001, 0.0000 },
		{ 0.0001, 0.0000, 0.0000 },
		{ 0.0001, 0.0000, 0.0000 },
		{ 0.0001, 0.0000, 0.0000 },
		{ 0.0000, 0.0000, 0.0000 }
	};
	
	r64_t ax = 0.0, ay = 0.0, az = 0.0;	// accumulators
	i32_t bandCount = 81;
	
	// Loop over wavelength bands
	// Integration by trapezoid method
	
	for (i32_t band = 0; band < bandCount; band++) {
		r64_t weight = 1.0;
		if ((band == 0) || (band == bandCount - 1))
			weight = 0.5;		// Properly weight end points
		
		r64_t wavelength = 380.0 + (r32_t)band * 5.0;		// Wavelength in nm
		
		// Generate a black body spectrum
		
		r64_t con = 1240.0 / 8.617e-5;
		r64_t dis = 3.74183e-16 * (1.0 / std::pow(wavelength, 5.0)) / (std::exp(con/(wavelength * temperature)) - 1.0);
		
		// Simple integration over bands

			ax = ax + weight * dis * fColorMatch[band][0];
		ay = ay + weight * dis * fColorMatch[band][1];
		az = az + weight * dis * fColorMatch[band][2];
	}
	
	// Re-normalize the color scale
	
	r64_t max = GR_MAX3(ax, ay, az);
	mData[0] = (r32_t)(ax / max);
	mData[1] = (r32_t)(ay / max);
	mData[2] = (r32_t)(az / max);
}




/*
 *	Get
 *
 ********************************************************************************/


GrVec2f GrCIEXYZ::CIExy() const noexcept {

	/*	Formula:
	 
	 http://de.wikipedia.org/wiki/CIE-Normvalenzsystem
	 
	 |X|   |0.4124	0.3576	0.1805|   |R|
	 |Y| = |0.2126	0.7152	0.0722| x |G|
	 |Z|   |0.0193  0.1192  0.9505|   |B|
	 
	 x = X / (X + Y + Z)
	 y = Y / (X + Y + Z)
	 
	 */
	
	r32_t sum = mData[0] + mData[1] + mData[2];
	if (sum > FLT_EPSILON)
		return GrVec2f(mData[0] / sum, mData[1] / sum);
	else
		return GrVec2f();
}



bool GrCIEXYZ::colorTemp(r32_t *temp) const noexcept {

	//	From: XYZtoCorColorTemp.c
	//	By Bruce Justin Lindbloom
	
	static const r64_t rt[31] = {
		// Reciprocal temperature (K)
		
		DBL_MIN,  10.0e-6,  20.0e-6,  30.0e-6,  40.0e-6,  50.0e-6,
		60.0e-6,  70.0e-6,  80.0e-6,  90.0e-6, 100.0e-6, 125.0e-6,
		150.0e-6, 175.0e-6, 200.0e-6, 225.0e-6, 250.0e-6, 275.0e-6,
		300.0e-6, 325.0e-6, 350.0e-6, 375.0e-6, 400.0e-6, 425.0e-6,
		450.0e-6, 475.0e-6, 500.0e-6, 525.0e-6, 550.0e-6, 575.0e-6,
		600.0e-6
	};
	
	static const r64_t uvt[31][3] = {
		{ 0.18006, 0.26352, -0.24341 },
		{ 0.18066, 0.26589, -0.25479 },
		{ 0.18133, 0.26846, -0.26876 },
		{ 0.18208, 0.27119, -0.28539 },
		{ 0.18293, 0.27407, -0.30470 },
		{ 0.18388, 0.27709, -0.32675 },
		{ 0.18494, 0.28021, -0.35156 },
		{ 0.18611, 0.28342, -0.37915 },
		{ 0.18740, 0.28668, -0.40955 },
		{ 0.18880, 0.28997, -0.44278 },
		{ 0.19032, 0.29326, -0.47888 },
		{ 0.19462, 0.30141, -0.58204 },
		{ 0.19962, 0.30921, -0.70471 },
		{ 0.20525, 0.31647, -0.84901 },
		{ 0.21142, 0.32312, -1.0182 },
		{ 0.21807, 0.32909, -1.2168 },
		{ 0.22511, 0.33439, -1.4512 },
		{ 0.23247, 0.33904, -1.7298 },
		{ 0.24010, 0.34308, -2.0637 },
		{ 0.24792, 0.34655, -2.4681 },
		{ 0.25591, 0.34951, -2.9641 },
		{ 0.26400, 0.35200, -3.5814 },
		{ 0.27218, 0.35407, -4.3633 },
		{ 0.28039, 0.35577, -5.3762 },
		{ 0.28863, 0.35714, -6.7262 },
		{ 0.29685, 0.35823, -8.5955 },
		{ 0.30505, 0.35907, -11.324 },
		{ 0.31320, 0.35968, -15.628 },
		{ 0.32129, 0.36011, -23.325 },
		{ 0.32931, 0.36038, -40.770 },
		{ 0.33724, 0.36051, -116.45 }
	};
	
	r64_t us, vs, p, di = 0.0, dm;
	i32_t i;
	
	
	if ((mData[0] < FLT_MIN) && (mData[1] < FLT_MIN) && (mData[2] < FLT_MIN))
		return false;     // Protect against possible divide-by-zero failure
	
	us = (4.0 * mData[0]) / (mData[0] + 15.0 * mData[1] + 3.0 * mData[2]);
	vs = (6.0 * mData[1]) / (mData[0] + 15.0 * mData[1] + 3.0 * mData[2]);
	dm = 0.0;
	
	for (i = 0; i < 31; i++) {
		di = (vs - uvt[i][1]) - uvt[i][2] * (us - uvt[i][0]);
		if ((i > 0) && (((di < 0.0) && (dm >= 0.0)) || ((di >= 0.0) && (dm < 0.0))))
			break;  // Found lines bounding (us, vs) : i-1 and i
		dm = di;
	}
	
	if (i == 31)
		return false;     // Bad XYZ input, color temp would be less than minimum of 1666.7 degrees, or too far towards blue
	
	di = di / std::sqrt(1.0 + uvt[i][2] * uvt[i][2]);
	dm = dm / std::sqrt(1.0 + uvt[i - 1][2] * uvt[i - 1][2]);
	p = dm / (dm - di);     // p = interpolation parameter, 0.0 : i - 1, 1.0 : i
	p = 1.0 / (GR_LERP(rt[i - 1], rt[i], p));
	
	*temp = (r32_t)p;
	
	return true;
}



void GrCIEXYZ::transform(const GrMat3f &matrix, GrRGB &outRGB) const noexcept {

//	matrix.transform3(mData, outRGB.getCompPtr());	TODO: uncomment!
}

