//
//  GrAudioSpatSys.cpp
//  GrLib
//
//  Created by Roald Christesen on 14.06.21.
//

#include "GrAudioSpatSys.h"



/*
 *	GrAudioSpatRing
 *
 ********************************************************************************/


GrAudioSpatRing::GrAudioSpatRing(r32_t distance) noexcept {
	
	mDistance = distance;
	mSpeakers.setCapacity(MAX_SPEAKERS);
    mSpeakers.setSortCompareFunction(sortSpeakersByAngle);
}



GrAudioSpatRing::~GrAudioSpatRing() noexcept {

    GrRefListIterator iterator(mSpeakers);
	while (auto speaker = (GrAudioSpatSpeaker *)iterator.next()) {
		delete speaker;
	}
}
	


GrAudioSpatSpeaker *GrAudioSpatRing::addSpeaker(r32_t angle) noexcept {

    if (mSpeakers.addRef(new GrAudioSpatSpeaker(angle)) == Gr::SUCCESS) {
        return (GrAudioSpatSpeaker *)mSpeakers.lastRef();
    }
	
	return nullptr;
}



GrAudioSpatSpeaker *GrAudioSpatRing::getSpeaker(i32_t index) noexcept {
	
	return (GrAudioSpatSpeaker *)mSpeakers.refAtIndex(index);
};



void GrAudioSpatRing::updateLevels(const GrVec3f &location, r32_t f) noexcept {

	i32_t speakerCount = getSpeakerCount();

	if (speakerCount < 1)
		return;

	if (speakerCount == 1) {
		getSpeaker(0)->setLevel(f);
		return;
	}

	i32_t speakerIndex = -1;
	r32_t minAngle = FLT_MAX;
	bool clockWiseFlag = false;
	
	
	r32_t sourceAngle = location.mX;
	r32_t sourceDistance = location.mY;


	// Reset all levels

	for (i32_t i = 0; i < speakerCount; i++) {
		getSpeaker(i)->setLevel(0.0f);
	}


	// Find nearest speaker

	for (i32_t i = 0; i < speakerCount; i++) {

		GrAudioSpatSpeaker *speaker = getSpeaker(i);
		r32_t a = Gr::shortestAngleOnCircle(sourceAngle, speaker->getAngle());
		r32_t absA = a >= 0.0 ? a : -a;

		if (absA < minAngle) {
			speakerIndex = i;
			minAngle = absA;
			clockWiseFlag = a >= 0.0;
		}
	}
		
	i32_t speakerIndex2 = clockWiseFlag ? speakerIndex - 1 : speakerIndex + 1;
	if (speakerIndex2 < 0)
		speakerIndex2 = speakerCount - 1;
	else if (speakerIndex2 >= speakerCount)
		speakerIndex2 = 0;


	GrAudioSpatSpeaker *speaker1 = getSpeaker(speakerIndex);
	GrAudioSpatSpeaker *speaker2 = getSpeaker(speakerIndex2);
	r32_t angle1 = speaker1->getAngle();
	r32_t angle2 = speaker2->getAngle();
	r32_t w1 = std::fabs(Gr::shortestAngleOnCircle(sourceAngle, angle1));
	r32_t w2 = std::fabs(Gr::shortestAngleOnCircle(sourceAngle, angle2));
	r32_t angleSpan = std::fabs(Gr::shortestAngleOnCircle(angle1, angle2));
	r32_t sf1 = (1.0f - w1 / angleSpan);
	r32_t sf2 = (1.0f - w2 / angleSpan);
	r32_t attenuation = 1.0 + (1.0 - std::fabs(sf1 - 0.5f) * 2.0) * mSpeakerAttenuation;

	speaker1->setLevel(sf1 * f * attenuation);
	speaker2->setLevel(sf2 * f * attenuation);

	if (sourceDistance < 1.0f) {
	
		r32_t l = 1.0f / speakerCount * mCenterAttenuation;
		r32_t tInv = sourceDistance;
		r32_t t = 1.0f - sourceDistance;
		
		for (i32_t i = 0; i < getSpeakerCount(); i++) {
			GrAudioSpatSpeaker *speaker = getSpeaker(i);
			if (speaker)
				speaker->setLevel(speaker->getLevel() * tInv + l * t * f);
		}
	}
}



/*
 *	GrAudioSpatPlane
 *
 ********************************************************************************/


GrAudioSpatPlane::GrAudioSpatPlane(r32_t elevation) noexcept {
	
	mRings.setCapacity(MAX_RINGS);
	mElevation = elevation;
}



GrAudioSpatPlane::~GrAudioSpatPlane() noexcept {
	
    GrRefListIterator iter(mRings);
	while (auto ring = (GrAudioSpatRing *)iter.next()) {
		delete ring;
	}
}



GrAudioSpatRing *GrAudioSpatPlane::addRing(r32_t distance) noexcept {

    if (mRings.addRef(new GrAudioSpatRing(distance)) == Gr::SUCCESS) {
        return (GrAudioSpatRing *)mRings.lastRef();
	}
	
	return nullptr;
}



GrAudioSpatRing *GrAudioSpatPlane::getRing(i32_t index) noexcept {
	
	return (GrAudioSpatRing *)mRings.refAtIndex(index);
}



GrAudioSpatSpeaker *GrAudioSpatPlane::addSpeaker(i32_t ringIndex, r32_t angle) noexcept {

	GrAudioSpatSpeaker *speaker = nullptr;

	if (GrAudioSpatRing *ring = getRing(ringIndex)) {
		speaker = ring->addSpeaker(angle);
	}

	return speaker;
}



i32_t GrAudioSpatPlane::getSpeakerCount() const noexcept {

	i32_t n = 0;
	
    GrRefListIterator iter(mRings);
	while (auto ring = (GrAudioSpatRing *)iter.next()) {
		n += ring->getSpeakerCount();
	}

	return n;
}



i32_t GrAudioSpatPlane::getSpeakerCountForRing(i32_t ringIndex) noexcept {
	
	GrAudioSpatRing *ring = getRing(ringIndex);
	return ring ? ring->getSpeakerCount() : 0;
	
}



void GrAudioSpatPlane::updateLevels(const GrVec3f &location, r32_t f) noexcept {

    r32_t distance = location.mY;
	bool lastRingFlag = false;
	GrAudioSpatRing *prevRing = nullptr;

	i32_t n = getRingCount();

    for (i32_t i = 0; i < n; i++) {
    
		if (i == n - 1)
			lastRingFlag = true;

		if (GrAudioSpatRing *ring = getRing(i)) {
			
			bool insideRingFlag = (distance <= ring->getDistance());
			if (insideRingFlag) {
				if (prevRing) {
					r32_t d1 = prevRing->getDistance();
					r32_t d2 = ring->getDistance();
					r32_t span = d2 - d1;
					r32_t rf = span > 0.0f ? (distance - d1) / span : 1.0f;
					r32_t attenuation = 1.0 + (1.0 - std::fabs(rf - 0.5f) * 2.0) * mRingAttenuation;

					prevRing->updateLevels(location, f * (1.0f - rf) * attenuation);
					ring->updateLevels(location, f * rf * attenuation);
					return;
				}
				else {
					ring->updateLevels(location, f);
					return;
				}
			}
			if (lastRingFlag) {
				ring->updateLevels(location, f);
				return;
			}

			prevRing = ring;
		}
	}
}



/*
 *	GrAudioSpatSys
 *
 ********************************************************************************/


GrAudioSpatSys::GrAudioSpatSys() noexcept {
	
    mPlanes.setCapacity(MAX_PLANES);
}



GrAudioSpatSys::~GrAudioSpatSys() noexcept {
	
}



void GrAudioSpatSys::print() noexcept {

	// TODO:!

	updateCache();
	
    GrRefListIterator iter(mPlanes);
	while (auto plane = (GrAudioSpatPlane *)iter.next()) {
        printf("GrAudioSpatPlane %lld\n", iter.index());
		printf("   speakers = %d, elevation = %f\n", plane->getSpeakerCount(), plane->getElevation());
/*
		for (i32_t i = 0; i < plane->getSpeakerCount(); i++) {
			GrAudioSpatSpeaker *speaker = sp->getSpeaker(i);
			if (speaker) {
				printf("   speaker %d: ring index = %d, angle = %f\n", i,  speaker->getRingIndex(), speaker->getAngle());
			}
		}
 */
	}
}



bool GrAudioSpatSys::initQuadra() noexcept {
	
	if (GrAudioSpatPlane *plane = addPlane(0.0f)) {

		plane->addRing(1.0f);
		for (i32_t i = 0; i < 4; i++) {

			if (!plane->addSpeaker(0, -45.0f + i * 90))
				return false;
		}

        updateCache();

        return true;
	}

	return false;
}



bool GrAudioSpatSys::initCube() noexcept {

	GrAudioSpatPlane *plane1 = addPlane(-0.5f);
	if (!plane1)
		return false;

	GrAudioSpatPlane *plane2 = addPlane(0.5f);
	if (!plane2)
		return false;

	plane1->addRing(1.0f);
	plane2->addRing(1.2f);

	for (i32_t i = 0; i < 4; i++) {
		if (!addSpeaker(0, 0, -45.0f + i * 90))
			return false;
		if (!addSpeaker(1, 0, -45.0f + i * 90))
			return false;
	}
	
	updateCache();
	
	return true;
}



bool GrAudioSpatSys::init5() noexcept {

	GrAudioSpatPlane *plane1 = addPlane(-0.6f);
	if (!plane1)
		return false;

	GrAudioSpatPlane *plane2 = addPlane(0.0f);
	if (!plane2)
		return false;

	GrAudioSpatPlane *plane3 = addPlane(1.0f);
	if (!plane3)
		return false;

	plane1->addRing(1.0f);
	plane2->addRing(1.0f);
	plane2->addRing(2.5f);
	plane2->addRing(4.0f);
	plane3->addRing(0.0f);

	for (i32_t i = 0; i < 5; i++) {
		addSpeaker(0, 0, 360.0f / 5 * i);
	}

	for (i32_t i = 0; i < 10; i++) {
		addSpeaker(1, 0, 360.0f / 10 * i);
	}

	for (i32_t i = 0; i < 4; i++) {
		addSpeaker(1, 1, -45.0f + i * 90);
	}

	for (i32_t i = 0; i < 3; i++) {
		addSpeaker(1, 2, 360.0f / 3 * i);
	}
	
	addSpeaker(2, 0, 0.0f);
	
	updateCache();
	
	return true;
}



GrAudioSpatPlane *GrAudioSpatSys::addPlane(r32_t elevation) noexcept {

	// TODO: Check, if elevation is valid ~ greater then previous plane

    if (mPlanes.addRef(new GrAudioSpatPlane(elevation)) == Gr::SUCCESS) {
        return (GrAudioSpatPlane *)mPlanes.lastRef();
    }

	return nullptr;
}



GrAudioSpatSpeaker *GrAudioSpatSys::addSpeaker(i32_t planeIndex, i32_t ringIndex, r32_t angle) noexcept {
	
	GrAudioSpatSpeaker *speaker = nullptr;

	if (GrAudioSpatPlane *plane = getPlane(planeIndex)) {
		speaker = plane->addSpeaker(ringIndex, angle);
	}
	
	return speaker;
}



i32_t GrAudioSpatSys::getPlaneCount() noexcept {
	
	return (i32_t)mPlanes.length();
}



GrAudioSpatPlane *GrAudioSpatSys::getPlane(i32_t planeIndex) noexcept {
	
	return (GrAudioSpatPlane *)mPlanes.refAtIndex(planeIndex);
}



i32_t GrAudioSpatSys::getSpeakerCount() const noexcept {

	i32_t n = 0;
	
    GrRefListIterator iter(mPlanes);
	while (auto plane = (GrAudioSpatPlane *)iter.next()) {
		n += plane->getSpeakerCount();
	}

	return n;
}



void GrAudioSpatSys::clearSpeakerLevels() noexcept {

	for (i32_t i = 0; i < _mCacheSpeakerCount; i++)
		_mCacheSpeakers[i]->mLevel = 0.0f;
}



void GrAudioSpatSys::setLocation(const GrVec3f &location) noexcept {
	
	r32_t elevation = location.mZ;

	clearSpeakerLevels();


	// 1. Which plane(s)?
	
	i32_t planeIndex = PLANE_USE_UNDEFINED;

	if (elevation <= _mCacheElevations[0]) {
		planeIndex = PLANE_USE_MIN;		// Minimum plane only
	}
	else if (elevation >= _mCacheElevations[_mCachePlaneCount - 1]) {
		planeIndex = PLANE_USE_MAX;		// Maximum plane only
	}
	else {
		for (i32_t i = 0; i < _mCachePlaneCount - 1; i++) {
			if (elevation > _mCacheElevations[i] && elevation <= _mCacheElevations[i + 1]) {
				planeIndex = i;
				break;
			}
		}
	}


	// 2. Which rings(s)?

	if (planeIndex == PLANE_USE_MIN) {
		_mCachePlanes[0]->updateLevels(location);
	}
	else if (planeIndex == PLANE_USE_MAX) {
		_mCachePlanes[_mCachePlaneCount - 1]->updateLevels(location);
	}
	else if (planeIndex >= 0) {
		r32_t e1 = _mCacheElevations[planeIndex];
		r32_t e2 = _mCacheElevations[planeIndex + 1];
		r32_t span = (e2 - e1);
		r32_t f = span > FLT_EPSILON ? (elevation - e1) / span : 1.0f;
		r32_t attenuation = 1.0 + (1.0 - std::fabs(f - 0.5f) * 2.0) * mPlaneAttenuation;

		_mCachePlanes[planeIndex]->updateLevels(location, (1.0 - f) * attenuation);
		_mCachePlanes[planeIndex + 1]->updateLevels(location, f * attenuation);
	}
}



void GrAudioSpatSys::updateCache() noexcept {

	if (mCacheUpdateNeeded) {
	
		// Build cached data

		_mCachePlaneCount = 0;
		_mCacheSpeakerCount = 0;

		sortPlanes();
        GrRefListIterator planeIter(getPlanes());
		while (auto plane = (GrAudioSpatPlane *)planeIter.next()) {
			
			plane->sortRings();
            GrRefListIterator ringIter(plane->getRings());
			while (auto ring = (GrAudioSpatRing *)ringIter.next()) {
				
				ring->sortSpeakers();
                GrRefListIterator speakerIter(ring->getSpeakers());
				while (auto speaker = (GrAudioSpatSpeaker *)speakerIter.next()) {
					_mCacheSpeakers[_mCacheSpeakerCount] = speaker;
					_mCacheSpeakerCount++;
				}
			}

			_mCachePlanes[_mCachePlaneCount] = plane;
			_mCacheElevations[_mCachePlaneCount] = plane->getElevation();
			_mCachePlaneCount++;
		}
				

		//

		mCacheUpdateNeeded = false;
	}
}



gr_err_t GrAudioSpatSys::saveDataFile(const GrString &filePath, bool canOverwrite) noexcept {
    
    gr_err_t result = Gr::SUCCESS;
    GrFile *file = nullptr;
    
    try {
        file = new GrFile(filePath);
        Gr::exc(!file, Gr::ERR_CLASS_INSTANTIATION_FAILED);

        file->startWriteOverwrite();
        file->writeLine("#GrainFile", "AudioSpatSys");

        saveData(file);
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }

    delete file;

    return result;
}



void GrAudioSpatSys::saveData(GrFile *file) {
    
    GrFile::checkBeforeWriting(file);

    file->writeClass("AudioSpatSys");
/*
    file->beginOpenLineMode();
    file->writeLineString("Name", mName);
    file->writeLineInt32("Version", mVersion);
    file->writeLineInt32("Modules", moduleCount());
    file->writeLineInt32("Wires", wireCount());
    file->writeNewLine();

 GrRefList *mPlanes = nullptr;
    r32_t mPlaneAttenuation = 0.5f;

    // Write all modules

 GrRefListIterator moduleIterator(mModules);
    while (GrSynthModule *synthModule = (GrSynthModule *)moduleIterator.next()) {
        synthModule->saveData(file);
    }
    
    // Write all wires
        
 GrRefListIterator wireIterator(mWires);
    while (GrSynthWire *synthWire = (GrSynthWire *)wireIterator.next()) {
        synthWire->saveData(file);
    }
*/
    file->writeClassEnd();
}
