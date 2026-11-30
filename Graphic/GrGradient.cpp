//
//  GrGradient.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.01.13.
//

//  TODO: Read from and save to file
//  TODO: Serialize

#include "Gr.h"
#include "GrGradient.h"
#include "GrGraphicContext.h"
#include "GrRGBLUT1.h"
#include "GrHSV.h"
#include "GrRGB.h"
#include "GrRect.h"
#include "GrFile.h"
#include "GrCSVString.h"
#include "GrApp.h"



/*
 *	GrGradientStop
 *
 ****************************************************************************************/


GrGradientStop::GrGradientStop() noexcept {

}



GrGradientStop::GrGradientStop(r32_t pos, const GrRGB &color) noexcept
    : mPos(pos), mColor(color.red(), color.green(), color.blue(), 1.0f) {
}



GrGradientStop::GrGradientStop(r32_t pos, const GrRGBA &color) noexcept
    : mPos(pos), mColor(color) {
}



/*
 *	GrGradient
 *
 ****************************************************************************************/


GrGradient::GrGradient() noexcept : GrRefOb()  {
	
	_init();
}



GrGradient::GrGradient(const GrGradient *gradient) noexcept : GrRefOb() {
	
	_init();
	set(gradient);
}



GrGradient::~GrGradient() noexcept {

	delete mLUT;

	if (mCGGradient)
		CGGradientRelease(mCGGradient);
}



void GrGradient::_init() noexcept {

	mustUpdate();
}



void GrGradient::set(const GrGradient *gradient) noexcept {

	if (gradient) {
		removeAllStops();
		for (i32_t i = 0; i < gradient->stopCount(); i++) {
			addStop(gradient->immutableStopPtrAtIndex(i));
		}
	}
}



void GrGradient::buildKelvinGradient(r32_t k0, r32_t k1, r32_t s, r32_t v, i32_t resolution) noexcept {

	removeAllStops();

	GR_CLAMP(resolution, 4, 64);
	GrRGB rgb;
	GrHSV hsv;
	
	for (i32_t i = 0; i < resolution; i++) {

		// Smooth the gradient

		rgb.setKelvin(k0 + (k1 - k0) / (resolution - 1) * i);
		hsv.set(rgb);
		hsv.mData[1] *= s;
		hsv.mData[2] *= v;
		rgb.set(hsv);

		addStop((r32_t)i / (resolution - 1), rgb);
	}
}



void GrGradient::buildHueGradient(r32_t s, r32_t v, i32_t resolution) noexcept {

	removeAllStops();

	GR_CLAMP(resolution, 4, 64);
	GrRGB rgb;

	for (i32_t i = 0; i < resolution; i++) {
		
		// Smooth the gradient

		rgb.setHSV((r32_t)i / (resolution - 1), s, v);
		addStop((r32_t)i / (resolution - 1), rgb);
	}
}



void GrGradient::buildHSVGradient(const GrHSV &hsvA, const GrHSV &hsvB) noexcept {

	removeAllStops();
	addStop(0, hsvA);
	addStop(1, hsvB);
}



i32_t GrGradient::selectedStopCount() const noexcept {

	i32_t n = 0;

    for (auto &stop : mStops) {
        if (stop.isSelected()) {
            n++;
        }
    }
	
	return n;}



i32_t GrGradient::firstSelectedStopIndex() const noexcept {

    i32_t index = 0;
    for (auto &stop : mStops) {
        if (stop.isSelected()) {
            return index;
        }
        index++;
	}
	
	return -1;
}



i32_t GrGradient::lastSelectedStopIndex() const noexcept {

    i32_t index = (i32_t)mStops.size() - 1;
    for (auto rit = mStops.rbegin(); rit != mStops.rend(); ++rit) {
        if (rit->isSelected()) {
            return index;
        }
        index--;
    }

    return -1;
}



i32_t GrGradient::selectedStopIndices(i32_t *outFirstIndex, i32_t *outLastIndex) const noexcept {

	if (stopCount() < 1)
		return 0;

	i32_t firstIndex = firstSelectedStopIndex();
	if (firstIndex < 0)
		firstIndex = 0;

	i32_t lastIndex = lastSelectedStopIndex();
	if (lastIndex <= firstIndex)
		lastIndex = stopCount() - 1;
	
	if (outFirstIndex)
		*outFirstIndex = firstIndex;
	if (outLastIndex)
		*outLastIndex = lastIndex;
	
	return lastIndex - firstIndex + 1;
}



void GrGradient::selectAllStops() noexcept {
	
	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop)
			stop->select();
	}
}



void GrGradient::deselectAllStops() noexcept {

	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop)
			stop->deselect();
	}
}



void GrGradient::revertStopSelection() noexcept {
	
	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop)
			stop->toggleSelection();
	}
}



void GrGradient::selectStopEach(i32_t step) noexcept {

	i32_t firstIndex = 0;
	i32_t lastIndex = 0;

	if (selectedStopIndices(&firstIndex, &lastIndex) > 0) {
		i32_t index = firstIndex;
		i32_t counter = 0;

		while (index++ <= lastIndex) {

			GrGradientStop *stop = stopPtrAtIndex(index);
			if (!stop)
				break;
			
			stop->mSelected = counter % step;
			counter++;
		}
	}
}



bool GrGradient::smoothSelectedStops() noexcept {

	bool changed = false;

	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop) {
			if (stop->isSelected()) {
				stop->mStepCount = 0;
				stop->mCoef = 1.3f;
				changed = true;
			}
		}
	}
	
	if (changed)
		mustUpdate();

	return changed;
}



bool GrGradient::stepSelectedStops(i16_t stepCount) noexcept {
	
	bool changed = false;
	
	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop) {
			if (stop->isSelected()) {
				stop->mStepCount = stepCount;
				changed = true;
			}
		}
	}

	if (changed)
		mustUpdate();
	
	return changed;
}



void GrGradient::removeAllStops() noexcept {

	mStops.clear();
	mustUpdate();
}



void GrGradient::removeStop(i32_t index) noexcept {

	if (canAccessStop(index)) {
        mStops.erase(mStops.begin() + index);
        mustUpdate();
	}
}



void GrGradient::removeSelectedStops() noexcept {

    i32_t n = 0;
    for (auto stop = mStops.begin(); stop != mStops.end();) {
        if (stop->isSelected()) {
            stop = mStops.erase(stop);
            n++;
        }
        else {
            stop++;
        }
    }
    
    if (n > 0) {
        mustUpdate();
    }
}



void GrGradient::addStop(r32_t pos, const GrRGB &rgb) noexcept {
	
    addStop(pos, GrRGBA(rgb.mData[0], rgb.mData[1], rgb.mData[2], 1.0f));
}



void GrGradient::addStop(r32_t pos, const GrRGBA &rgba) noexcept {
    
    mStops.push_back(GrGradientStop(pos, rgba));
    mustUpdate();
}



void GrGradient::addStop(const GrGradientStop *stop) noexcept {
	
    if (stop != nullptr) {
        mStops.push_back(*stop);
        mustUpdate();
    }
}



GrGradientStop *GrGradient::stopPtrAtIndex(i32_t index) noexcept {
	
	return index >= 0 && index < mStops.size() ? &mStops[index] : nullptr;
}



const GrGradientStop *GrGradient::immutableStopPtrAtIndex(i32_t index) const noexcept {
    
    return index >= 0 && index < mStops.size() ? &mStops[index] : nullptr;
}



void GrGradient::colorAtIndex(i32_t index, GrRGBA &outColor) const noexcept {

    if (auto stop = immutableStopPtrAtIndex(index)) {
		stop->color(outColor);
	}
    else {
        outColor = GrRGBA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}



void GrGradient::lookUpColor(r32_t pos, GrRGB &outColor) noexcept {

    GrRGBA rgba;

    lookUpColor(pos, rgba);

    outColor.mData[0] = rgba.red();
    outColor.mData[1] = rgba.green();
    outColor.mData[2] = rgba.blue();
}



void GrGradient::lookUpColor(r32_t pos, GrRGBA &outColor) noexcept {

	i32_t stopCount = this->stopCount();
	if (stopCount < 1) {
        // No stops available, return black as color.
        outColor = GrRGBA(0.0f, 0.0f, 0.0f, 1.0f);
		return;
	}

//    pos = Gr::clampReal32(pos);
	sortStops();

	if (stopCount == 1) {
		colorAtIndex(0, outColor);
		return;
	}

    if (auto firstStop = immutableStopPtrAtIndex(0)) {
		if (pos <= firstStop->mPos) {
            outColor = firstStop->mColor;
			return;
		}
	}

    if (auto lastStop = immutableStopPtrAtIndex(lastStopIndex())) {
		if (pos >= lastStop->mPos) {
            outColor = lastStop->mColor;
			return;
		}
	}


	for (i32_t i = 1; i < stopCount; i++) {
		
        GrGradientStop *rStop = stopPtrAtIndex(i);
		if (!rStop)
			break;

		if (rStop->mPos > pos) {
            GrGradientStop *lStop = stopPtrAtIndex(i - 1);
			if (!lStop)
				break;

			r32_t d = rStop->mPos - lStop->mPos;
			r32_t t = std::fabs(d) > FLT_EPSILON ? (pos - lStop->mPos) / d : FLT_MAX;
			r32_t blend;

			if (lStop->mStepCount < 1) {
				r32_t c;
				bool right = false;

				if (t <= 0.5f) {	// Influenced by left stop
					t += t;
					c = Gr::clampReal32(lStop->mCoef, 0.001f, 1.999f);
				}
				else {				// Influenced by right stop
					t = (1.0f - t);
                    t += t;
					c = Gr::clampReal32(rStop->mCoef, 0.001f, 1.999f);
					right = true;
				}

                blend = powf(t, c) / 2;
				if (right)
                    blend = 1.0f - blend;
			}
			else {
                blend = ((i32_t)(t * lStop->mStepCount)) / lStop->mStepCount;
			}

            outColor.setBlend(lStop->mColor, rStop->mColor, blend);

            break;
		}
	}
}



bool GrGradient::setColorAtIndex(i32_t index, const GrRGB &rgb) noexcept {
	
	if (canAccessStop(index)) {
		sortStops();
		
		GrGradientStop *stop = stopPtrAtIndex(index);
		if (!stop)
			return false;

		stop->mColor.set(rgb, 1.0);
		mustUpdate();
		return true;
	}

	return false;
}



bool GrGradient::setColorAtIndex(i32_t index, const GrHSV &hsvColor) noexcept {
	
	return setColorAtIndex(index, GrRGB(hsvColor));
}



void GrGradient::rememberSelectedStops() noexcept {

	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop) {
			if (stop->isSelected()) {
				stop->remember();
			}
		}
	}
}



bool GrGradient::moveSelectedStops(r32_t delta) noexcept {

	r32_t min = FLT_MAX;
	r32_t max = -FLT_MAX;
	
	for (i32_t i = 0; i < stopCount(); i++) {

		GrGradientStop *stop = stopPtrAtIndex(i);
		if (!stop)
			return false;	// Fatal error
		
		if (stop->isSelected()) {
			r32_t pos = stop->rememberedPos();
			if (pos < min)
				min = pos;
			if (pos > max)
				max = pos;
		}
		
		if (delta < 0 && min <= 0)
			return false;
		if (delta > 0 && max >= 1)
			return false;

		if (min + delta < 0) {
			delta = -min;
		}
		else if (max + delta > 1) {
			delta = 1.0f - max;
		}
	}

	for (i32_t i = 0; i < stopCount(); i++) {

		GrGradientStop *stop = stopPtrAtIndex(i);
		if (!stop)
			return false;	// Fatal error

		if (stop->isSelected()) {
			stop->mPos = stop->rememberedPos() + delta;
			mustUpdate();
		}
	}
	
	return true;
}



bool GrGradient::setColorOfSelectedStops(const GrRGB &rgb) noexcept {
	
	bool changed = false;

	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (!stop)
			break;	// Fatal error

		if (stop->isSelected()) {
			stop->mColor.set(rgb);
			changed = true;
		}
	}

	if (changed)
		mustUpdate();

	return changed;
}



bool GrGradient::setCoefOfSelectedStops(r32_t coef) noexcept {
	
	bool changed = false;

	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (!stop)
			break;	// Fatal error
		
		if (stop->isSelected()) {
			stop->mCoef = coef;
			changed = true;
		}
	}
	
	if (changed)
		mustUpdate();
	
	return changed;
}



bool GrGradient::setStepCountOfSelectedStops(i16_t stepCount) noexcept {
	
	bool changed = false;
	
	for (i32_t i = 0; i < stopCount(); i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (!stop)
			break;	// Fatal error
		
		if (stop->isSelected()) {
			stop->mStepCount = stepCount;
			changed = true;
		}
	}

	if (changed)
		mustUpdate();
	
	return changed;
}



void GrGradient::mustUpdate() noexcept {

	mMustSort = true;
	mLUTMustUpdate = true;
	mCGGradientMustUpdate = true;
}



bool GrGradient::reset() noexcept {
	
	removeAllStops();
	addStop(0, GrRGB(0, 0, 1));
	addStop(1, GrRGB(1, 1, 1));
	return true;
}



bool GrGradient::flip() noexcept {

	if (stopCount() < 2)
		return true;

    for (auto &stop : mStops) {
        stop.mPos = 1.0f - stop.mPos;
    }

	mustUpdate();
	return true;
}



bool GrGradient::distribute() noexcept {
	
	i32_t firstIndex = 0;
	i32_t lastIndex = 0;
	
	i32_t range = GrGradient::selectedStopIndices(&firstIndex, &lastIndex);
	if (range > 2) {

		GrGradientStop *firstStop = stopPtrAtIndex(firstIndex);
		GrGradientStop *lastStop = stopPtrAtIndex(lastIndex);

		if (firstStop && lastStop) {
			r32_t pos = firstStop->mPos;
			r32_t distance = lastStop->mPos - pos;
			r32_t step = distance / (range - 1);
			pos += step;
		
			for (i32_t i = firstIndex + 1; i < lastIndex; i++) {
				GrGradientStop *stop = stopPtrAtIndex(i);
				if (stop)
					stop->mPos = pos;
				pos += step;
			}
		
			mustUpdate();
			return true;
		}
	}

	return false;
}



bool GrGradient::stretch() noexcept {

	if (stopCount() < 2)
		return false;

    auto firstStop = firstStopPtr();
    auto lastStop = lastStopPtr();
	
	if (firstStop && lastStop) {

		r32_t length = lastStop->mPos - firstStop->mPos;
		if (length <= 0)
			return false;
		
		r32_t t = -firstStop->mPos;	// Translate
		r32_t s = 1.0f / length;
		
		for (i32_t i = 0; i < stopCount(); i++) {
			GrGradientStop *stop = stopPtrAtIndex(i);
			if (stop)
				stop->mPos = (stop->mPos + t) * s;
		}
	}
	
	mustUpdate();
	return true;
}



CGGradientRef GrGradient::cgGradient(GrGraphicContext &gc) noexcept {
	
	sortStops();
	updateLUT();

	i32_t cgColorCount = this->cgColorCount();

	CGFloat cgGradientLocations[cgColorCount];
	CGFloat cgGradientColors[cgColorCount][4];
	i32_t cgColorIndex = 0;

	auto lStop = stopPtrAtIndex(0);

	for (i32_t stopIndex = 1; stopIndex < stopCount(); stopIndex++) {

        auto rStop = stopPtrAtIndex(stopIndex);

		GrRGBA color;
		r32_t cgStopLocation;

		r32_t leftPos = lStop->mPos;
		r32_t rightPos = rStop->mPos;

		if (lStop->mStepCount > 0) {

			GrRGBA leftColor = lStop->mColor;
			GrRGBA rightColor = rStop->mColor;

			i32_t stepN = lStop->mStepCount;
			r32_t pos = leftPos;
			r32_t posStep = (rightPos - leftPos) / stepN;
			r32_t posOffset = posStep / 100;

			for (i32_t stepIndex = 0; stepIndex < stepN; stepIndex++) {

				cgGradientLocations[cgColorIndex] = pos;

				r32_t blend = (r32_t)stepIndex / stepN;
				color.setBlend(leftColor, rightColor, blend);
				
				cgGradientColors[cgColorIndex][0] = color.red();
				cgGradientColors[cgColorIndex][1] = color.green();
				cgGradientColors[cgColorIndex][2] = color.blue();
                cgGradientColors[cgColorIndex][3] = color.alpha();
	
				pos += posStep;
				cgColorIndex++;
					
				cgStopLocation = pos - posOffset;
				cgGradientLocations[cgColorIndex] = cgStopLocation;
				cgGradientColors[cgColorIndex][0] = color.red();
				cgGradientColors[cgColorIndex][1] = color.green();
				cgGradientColors[cgColorIndex][2] = color.blue();
                cgGradientColors[cgColorIndex][3] = color.alpha();

				cgColorIndex++;
			}
		}
		else {
			
			for (i32_t j = 0; j < mCGResolution; j++) {
					
				cgStopLocation = Gr::remapclamped(0, mCGResolution - 1, leftPos, rightPos, j);
				cgGradientLocations[cgColorIndex] = cgStopLocation;
				
				lookUpColor(cgStopLocation, color);
				
				cgGradientColors[cgColorIndex][0] = color.red();
				cgGradientColors[cgColorIndex][1] = color.green();
				cgGradientColors[cgColorIndex][2] = color.blue();
				cgGradientColors[cgColorIndex][3] = color.alpha();

				cgColorIndex++;
			}
		}


		if (stopIndex == stopCount() - 1) {		// Last stop

			cgGradientLocations[cgColorIndex] = rStop->mPos;

			cgGradientColors[cgColorIndex][0] = rStop->mColor.red();
			cgGradientColors[cgColorIndex][1] = rStop->mColor.green();
			cgGradientColors[cgColorIndex][2] = rStop->mColor.blue();
            cgGradientColors[cgColorIndex][3] = 0.1f;    // rStop->mColor.alpha();

			cgColorIndex++;
		}
		
		lStop = rStop;
	}
	
	if (GrApp::isDebugMode()) {
		if (cgColorIndex != cgColorCount)
			GrApp::addError(ERR_NS_GRADIENT_CREATION_FAILED, "GrGradient");
	}
	
    CGGradientRef cgGradient = CGGradientCreateWithColorComponents(gc.cgColorSpace(),
																   (CGFloat *)cgGradientColors,
																   cgGradientLocations,
																   cgColorCount);
	return cgGradient;
}



i32_t GrGradient::cgColorCount() noexcept {

	i32_t n = 1;	// The very last stop
	
	for (i32_t i = 0; i < stopCount() - 1; i++) {
		GrGradientStop *stop = stopPtrAtIndex(i);
		if (stop)
			n += stop->mStepCount > 0 ? stop->mStepCount * 2 : mCGResolution;
	}
	
	return n;
}



void GrGradient::sortStops() noexcept {

	if (mMustSort) {
        
        std::sort(mStops.begin(), mStops.end(), sortCompareFunction);
		mMustSort = false;
		mLUTMustUpdate = true;
	}
}


bool GrGradient::sortCompareFunction(const GrGradientStop &a, const GrGradientStop &b) {
	
	return a.mPos < b.mPos;
}



/*
 *	lut
 *
 ****************************************************************************************/



void GrGradient::setLUTResolution(i32_t resolution) noexcept {

	if (mLUT) {
		if (resolution != mLUTResolution) {
			mLUT->setResolution(resolution);
			mLUTResolution = resolution;
			mLUTMustUpdate = true;
		}
	}
}



bool GrGradient::updateLUT() noexcept {

	if (mLUTMustUpdate) {

		sortStops();

		if (!mLUT) {
			mLUT = new GrRGBLUT1(mLUTResolution);
			if (!mLUT)
				return false;
		}

		mLUT->updateByGradient(this);
		mLUTMustUpdate = false;
	}
	
	return true;
}



bool GrGradient::lutLookUp(r32_t pos, GrRGB &outRGB) noexcept {

	if (!updateLUT())
		return false;

	mLUT->lookUp(pos, outRGB);
	return true;
}



gr_err_t GrGradient::saveDataFile(const GrString &filePath, bool canOverwrite) const noexcept {

	gr_err_t errCode = Gr::SUCCESS;
    GrFile *file = nullptr;

	try {
        // TODO:!!!!!
/*		file = GrFile::createWriteableFile(filePath, canOverwrite);

 file->writeLine("#GrainFile", "Gradient");
 file->writeLineInt32("Size", getStopCount());
 file->writeKey("Content");
 file->writeNewLine();

		for (i32_t i = 0; i < getStopCount(); i++) {
			GrGradientStop *stop = getStopPtrAtIndex(i);
			if (stop) {
 file->writeTextReal32(stop->mPos, 4, ',');
 file->writeTextRGB(stop->mColor, ',', ',');
 file->writeTextReal32(stop->mCoef, 4, ',');
 file->writeTextInt32(stop->mStepCount, '\n');
			}
		}
 */
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}

	delete file;
	return errCode;
}



gr_err_t GrGradient::setFromDataFile(const GrString &filePath) noexcept {
/* TODO: Check!
	static const GrKeyValue keyTable[] = {
		{ (char *)"Size", DATA_FILE_KEY_SIZE },
		{ (char *)"Content", DATA_FILE_KEY_CONTENT }
	};

	static i32_t keyTableSize = 2;
	
	
	gr_err_t errCode = Gr::SUCCESS;
 GrFile *file = nullptr;

	try {
 file = GrFile::openReadableFile(filePath);

 i32_t version = 0;
		if (!file->checkFileType("#GrainFile", "Gradient", version))
            Gr::exc(Gr::ERR_FILE_BAD_CONTENT);

 i32_t keyID = -1;
 i32_t size = 0;

		bool run = true;
		do {
 file->readLine();
		
			keyID = file->getKeyID(keyTable, keyTableSize);
			if (keyID >= 0) {
				switch (keyID) {
					case DATA_FILE_KEY_SIZE:
 file->nextInt32(size);
						break;

					case DATA_FILE_KEY_CONTENT:
					default:
						run = false;
				}
			}
		} while (run);


		removeAllStops();


		// Read the stops

		for (i32_t i = 0; i < size; i++) {
			
 file->readLine();

			GrGradientStop stop;

 file->nextReal32(stop.mPos);
 file->nextRGB(stop.mColor);
 file->nextReal32(stop.mCoef);
 file->nextInt16(stop.mStepCount);
			
			addStop(&stop);
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	delete file;
	return errCode;
 */
	return 0;
}



/*
 *	Draw
 *
 ****************************************************************************************/



void GrGradient::draw(GrGraphicContext &gc, const GrVec2d &startPos, const GrVec2d &endPos) noexcept {
	
	draw(gc, startPos, endPos, true, true);
}



void GrGradient::draw(GrGraphicContext &gc, const GrVec2d &startPos, const GrVec2d &endPos, bool drawBefore, bool drawAfter) noexcept {
	
	if (stopCount() > 1) {

		updateLUT();

		if (mCGGradientMustUpdate) {

			if (mCGGradient)
				CGGradientRelease(mCGGradient);

			mCGGradient = cgGradient(gc);
			mCGGradientMustUpdate = false;
		}
	
		if (mCGGradient) {

			CGGradientDrawingOptions options = 0x0;
			
			if (drawBefore)
				options |= kCGGradientDrawsBeforeStartLocation;
			if (drawAfter)
				options |= kCGGradientDrawsAfterEndLocation;
				
			CGContextDrawLinearGradient(gc.cgContext(),
										mCGGradient,
										startPos.cgPoint(),
										endPos.cgPoint(),
										options);
		}
	}
}



void GrGradient::drawInRect(GrGraphicContext &gc, const GrRectd &rect, GrDirection direction) noexcept {
	
	drawInRect(gc, rect, direction, true, true);
}



void GrGradient::drawInRect(GrGraphicContext &gc, const GrRectd &rect, GrDirection direction, bool drawBefore, bool drawAfter) noexcept {

	GrVec2f startPos;
	GrVec2f endPos;

	switch (direction) {
		case GrDirection::LeftToRight:
			startPos.mX = rect.mX;
			startPos.mY = rect.mY;
			endPos.mX = rect.x2();
			endPos.mY = rect.mY;
			break;

		case GrDirection::RightToLeft:
			startPos.mX = rect.x2();
			startPos.mY = rect.mY;
			endPos.mX = rect.mX;
			endPos.mY = rect.mY;
			break;
				
		case GrDirection::TopToBottom:
			startPos.mX = rect.mX;
			startPos.mY = rect.mY;
			endPos.mX = rect.mX;
			endPos.mY = rect.y2();
			break;

		case GrDirection::BottomToTop:
			startPos.mX = rect.mX;
			startPos.mY = rect.y2();
			endPos.mX = rect.mX;
			endPos.mY = rect.mY;
			break;

		case GrDirection::DiagonalRightUp:
			startPos.mX = rect.mX;
			startPos.mY = rect.y2();
			endPos.mX = rect.x2();
			endPos.mY = rect.mY;
			break;

		case GrDirection::DiagonalRightDown:
			startPos.mX = rect.mX;
			startPos.mY = rect.mY;
			endPos.mX = rect.x2();
			endPos.mY = rect.y2();
			break;

		case GrDirection::DiagonalLeftUp:
			startPos.mX = rect.x2();
			startPos.mY = rect.y2();
			endPos.mX = rect.mX;
			endPos.mY = rect.mY;
			break;

		case GrDirection::DiagonalLeftDown:
			startPos.mX = rect.x2();
			startPos.mY = rect.mY;
			endPos.mX = rect.mX;
			endPos.mY = rect.y2();
			break;
	}
		
	draw(gc, startPos, endPos, drawBefore, drawAfter);
}

