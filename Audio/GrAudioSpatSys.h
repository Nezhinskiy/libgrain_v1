//
//  GrAudioSpatSys.h
//  GrLib
//
//  Created by Roald Christesen on 14.06.21.
//

/**
 *  @brief Classes for spatial audio positioning.
 */

#ifndef __GrAudioSpatSys_h__
#define __GrAudioSpatSys_h__

#include "GrAudio.h"
#include "GrArray.h"
#include "GrRefList.h"
#include "GrFile.h"
#include "GrString.h"



/**
 *  @brief Single speaker in a spatial audio configuration.
 */
class GrAudioSpatSpeaker {

friend class GrAudioSpatSys;

protected:
	r32_t mAngle = 0.0f;
	r32_t mLevel = 0.0f;
    r32_t _mCoefA;   // Used for setups with non circular arrangements, TODO: Implement!
	
public:
	GrAudioSpatSpeaker(r32_t angle) noexcept {
		mAngle = angle;
	}
	
	r32_t getAngle() const noexcept { return mAngle; }
	void setAngle(r32_t angle) noexcept { mAngle = Gr::limitDegree360(angle); }

	r32_t getLevel() const noexcept { return mLevel; }
	void setLevel(r32_t level) noexcept { mLevel = level; }
};



/**
 *  @brief Ring of speakers in a spatial audio configuration.
 */
class GrAudioSpatRing {

friend class GrAudioSpatSys;

public:
	enum {
		MAX_SPEAKERS = 64
	};

protected:
	r32_t mDistance = 1.0;
    GrRefObList mSpeakers;
	r32_t mSpeakerAttenuation = 0.5f;   // TODO: Check!
	r32_t mCenterAttenuation = 1.5f;    // TODO: Check!


public:
	GrAudioSpatRing(r32_t distance) noexcept;
	~GrAudioSpatRing() noexcept;
	
	
    GrRefObList *getSpeakers() { return &mSpeakers; }

	void setDistance(r32_t distance) noexcept { mDistance = distance; }
	r32_t getDistance() const noexcept { return mDistance; }

	GrAudioSpatSpeaker *addSpeaker(r32_t angle) noexcept;

	i32_t getSpeakerCount() noexcept { return (i32_t)mSpeakers.length(); }
	GrAudioSpatSpeaker *getSpeaker(i32_t index) noexcept;
	
	void updateLevels(const GrVec3f &location, r32_t f) noexcept;
	

	void sortSpeakers() noexcept { mSpeakers.sort(); };
	static i32_t sortSpeakersByAngle(const void *a, const void *b) {
		if (a != nullptr && b != nullptr) {
			auto *sa = *(GrAudioSpatSpeaker **)a;
			auto *sb = *(GrAudioSpatSpeaker **)b;
			return sa->getAngle() > sb->getAngle() ? 1 : -1;
		}
		return 0;
	}
};



/**
 *  @brief Plane of speaker rings in a spatial audio configuration.
 */
class GrAudioSpatPlane {

friend class GrAudioSpatSys;

public:
	enum {
		MAX_RINGS = 4,
		LAST_RING_INDEX = MAX_RINGS - 1
	};

protected:
	r32_t mElevation = 0.0f;
    GrRefObList mRings;
	r32_t mRingAttenuation = 0.5f;


public:
	GrAudioSpatPlane(r32_t elevation) noexcept;
	~GrAudioSpatPlane() noexcept;
	
	
    GrRefObList *getRings() { return &mRings; }

	void setElevation(r32_t elevation) noexcept { mElevation = elevation; }
	r32_t getElevation() const noexcept { return mElevation; }

	GrAudioSpatRing *addRing(r32_t distance) noexcept;
	GrAudioSpatRing *getRing(i32_t index) noexcept;
	i32_t getRingCount() noexcept { return (i32_t)mRings.length(); }
	i32_t getSpeakerCountForRing(i32_t ringIndex) noexcept;
	
	GrAudioSpatSpeaker *addSpeaker(i32_t ringIndex, r32_t angle) noexcept;

	i32_t getSpeakerCount() const noexcept;

	void updateLevels(const GrVec3f &location, r32_t f = 1.0f) noexcept;

	void sortRings() noexcept { mRings.sort(); }
	static i32_t sortRingsByDistance(const void *a, const void *b) {
		if (a && b) {
			auto *ra = *(GrAudioSpatRing **)a;
			auto *rb = *(GrAudioSpatRing **)b;
			return ra->getDistance() > rb->getDistance() ? 1 : -1;
		}
		return 0;
	}

};



/**
 *  @brief Spatial audio configuration.
 *
 *  A spatial audio configuration describes a setup of speakers organized in rings on planes.
 *  This kind of configuration is well-suited for speaker setups in large rooms, where nearly perfect
 *  ring placements can be achieved. In setups where the rings cannot form perfect circles and
 *  instead have rectangular shapes or irregular arrangements, each individual speaker can be
 *  assigned a coefficient that determines the level of audio it should produce.
 */

class GrAudioSpatSys : public GrRefOb {

public:
	enum {
		MAX_PLANES = 64,
		MAX_SPEAKERS = 512,
		PLANE_USE_UNDEFINED = -2,
		PLANE_USE_MIN = -1,
		PLANE_USE_MAX = 1000,
	};

	
protected:
    GrString mName;
    GrRefObList mPlanes;
	r32_t mPlaneAttenuation = 0.5f;
	bool mCacheUpdateNeeded = true;
	

	// Cached data, valid after call to updateCache()

	i32_t _mCachePlaneCount = 0;
	i32_t _mCacheSpeakerCount = 0;
	GrAudioSpatPlane *_mCachePlanes[MAX_PLANES];
	r32_t _mCacheElevations[MAX_PLANES];
	GrAudioSpatSpeaker *_mCacheSpeakers[MAX_SPEAKERS];


public:
	GrAudioSpatSys() noexcept;
	~GrAudioSpatSys() noexcept;

	
	virtual const char *className() const noexcept override { return "GrAudioSpatSys"; }
	
	void print() noexcept;

	bool initQuadra() noexcept;
	bool initCube() noexcept;
	bool init5() noexcept;
	
	
    GrRefObList *getPlanes() { return &mPlanes; }

	GrAudioSpatPlane *addPlane(r32_t elevation) noexcept;
	GrAudioSpatSpeaker *addSpeaker(i32_t planeIndex, i32_t ringIndex, r32_t angle) noexcept;

	i32_t getPlaneCount() noexcept;
	GrAudioSpatPlane *getPlane(i32_t planeIndex) noexcept;
	

	i32_t getSpeakerCount() const noexcept;
	r32_t getSpeakerLevel(i32_t index) const noexcept {	// TODO: name it amplitud instead of level
		if (index >= 0 && index < _mCacheSpeakerCount)
			return _mCacheSpeakers[index] ? _mCacheSpeakers[index]->getLevel() : 0.0f;
		return 0.0f;
	}

	void clearSpeakerLevels() noexcept;
	void setLocation(const GrVec3f &location) noexcept;
	
	
    gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite) noexcept;
    void saveData(GrFile *file);

    
    // Internal
	
	void updateCache() noexcept;
	
	void sortPlanes() noexcept { mPlanes.sort(); };
	static i32_t sortPlaneByElevation(const void *a, const void *b) {
		if (a && b) {
			auto *pa = *(GrAudioSpatPlane **)a;
			auto *pb = *(GrAudioSpatPlane **)b;
			return pa->getElevation() > pb->getElevation() ? 1 : -1;
		}
		return 0;
	}
};



#endif  /* __GrAudioSpatSys_h__ */
