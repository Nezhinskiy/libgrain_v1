//
//  GrMusicNote.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrMusicNote_h__
#define __GrMusicNote_h__

#include "Gr.h"
#include "GrRect.h"
#include "GrVec3.h"
#include "GrMemFixedSizePool.h"


class GrMusicSegment;
class GrFile;
class GrMusicNote;


class GrMusicNoteRect : public GrRectd {

public:
	bool mVisible = false;
	GrVec2d mPosHandle;			// Position of the start handle in a segment view
	GrVec2d mLengthHandle;		// Position of the length handle in a segment view
};




class GrMusicNoteMemPool : public GrMemFixedSizePool {

public:
	GrMusicNoteMemPool(u32_t size) noexcept;
	virtual ~GrMusicNoteMemPool() noexcept;
	
	GrMusicNote *allocNote() noexcept;
};




class GrMusicNote {
	
	friend class GrMusicSegmentView;

public:
	enum {
		PROPERTY_UNKNOWN = -1,

		PROPERTY_UID = 0,
		PROPERTY_UID_FOLLOWING,
		PROPERTY_POS,
		PROPERTY_LENGTH,
		PROPERTY_VELOCITY,
		PROPERTY_RELEASE_VELOCITY,
		PROPERTY_FREQ,
		PROPERTY_STRING_INDEX,
		PROPERTY_VIBRATO_DELAY,
		PROPERTY_VIBRATO_ATTACK,
		PROPERTY_VIBRATO_LEVEL,
		PROPERTY_VIBRATO_FREQ,
		PROPERTY_AUDIO_POS,
		PROPERTY_VARIABLE_A,
		PROPERTY_VARIABLE_B,
		PROPERTY_VARIABLE_C,
		PROPERTY_VARIABLE_D,
		PROPERTY_VARIABLE_RANDOM_VELOCITY,
		PROPERTY_VARIABLE_RANDOM_PITCH,
		PROPERTY_VARIABLE_RANDOM_OCCURRENCE,
		PROPERTY_PARAMETER_SET,

		PROPERTY_COUNT
	};

	enum {
		VARIABLE_A = 0,
		VARIABLE_B,
		VARIABLE_C,
		VARIABLE_D,

        VARIABLE_RANDOM_OCCURRENCE,     //!< Random occurrence [0 - 1].
		VARIABLE_RANDOM_VELOCITY,	    //!< Random velocity [0 - 1].
		VARIABLE_RANDOM_PITCH,		    //!< Random pitch [0 - 1].
        VARIABLE_RANDOM_PAN,            //!< Random pitch [0 - 1].
		VARIABLE_RANDOM_DELAY,		    //!< Random delay intensity [0 - 1].

		VARIABLE_COUNT
	};
	
	enum {
		FLAG_SELECTED = 0x1 << 0,
		FLAG_VISIBLE = 0x1 << 1,
		FLAG_ON_ACTIVE_LAYER = 0x1 << 2
	};


public:
	u8_t mLayer = 0;								// [0 - GrMusicSegment::LAYER_MAX]
	u8_t mStringIndex = 0;							// For simulation of string instruments [0 - 255]
	i64_t mPos = 0;									// Time position relative to music segment
	i64_t mLength = GR_NOTE_LENGTH_QUARTER;			// Length in music time units
	GrVec3f mLocation = { 0.0f, 1.0f, 0.0f };		// Spatial location as angle, distance, elevation
	r32_t mFreq = 440.0f;							// Frequency in Hertz
	r32_t mVelocity = 0.8f;							// Velocity in [0 - 1]
	r32_t mReleaseVelocity = 0.2f;					// Release velocity [0 - 1]
	r32_t mVibratoDelay = 0.0f;						// Vibrato delay time in seconds
	r32_t mVibratoFadeIn = 0.5f;					// Vibrato fade in time in seconds
	r32_t mVibratoLevel = 0.0f;						// Vibrato level [0 - 1]
	r32_t mVibratoFreq = 5.0f;						// Vibrato frequency in Hertz
	r32_t mVariables[VARIABLE_COUNT] = { 0.0f };	// Variables [0 - 1]
	u8_t mParamSetA = 0;							// For complex parameter combinations which are stored externally
    u8_t mParamSetB = 0;
    u8_t mParamSetBlend = 0;


	//

	u16_t mFlags = 0x0;
	i32_t mConnectionCount = 0;

	GrMusicSegment *mSegment = nullptr;

	GrMusicNote *mFollowing = nullptr;		// For glissando, skipping, hammer on, pull of ...
	GrMusicNote *mPrev = nullptr;
	GrMusicNote *mNext = nullptr;
	
	GrMusicNote *mRemembered = nullptr;		// When note is beeing edited, then 'remembered' points to a note which contains the original note before editing
	
	i32_t mUid = -1;						// Used for references when saving/loading
	i32_t mUidFollowing = -1;				// dito

	GrMusicNoteRect _mNoteRect;			    // Rect for displaying the note in a segment view

	

public:
	GrMusicNote() noexcept;
	~GrMusicNote() noexcept {}


	void reset() noexcept;
	void remember() noexcept;

	
	// Getters, setters and helpers
	
	void set(i32_t layer, i64_t pos, i64_t length, r32_t freq, r32_t velocity) noexcept;

	// mLayer
	
	u8_t layer() const noexcept { return mLayer; }
	void setLayer(i32_t layer) noexcept { mLayer = layer < 0 ? 0 : layer > 15 ? 15 : layer; }
	
	// mStringIndex

	u8_t stringIndex() const noexcept { return mStringIndex; }
	void setStringIndex(i32_t stringIndex) noexcept {
		mStringIndex = stringIndex < 0 ? 0 : stringIndex > 255 ? 255 : stringIndex;
	}

	// mPos

	i64_t pos() const noexcept { return mPos; }
    i64_t endPos() const noexcept { return mPos + mLength; }
	void setPos(i64_t pos) noexcept { mPos = pos; }
	void stepPos(i64_t step) noexcept { mPos += step; }
	void snapPos(i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept;

	
	// mLength

	i64_t length() const noexcept { return mLength; }
	void setLength(i64_t length) noexcept { mLength = length < GR_NOTE_LENGTH_MIN ? GR_NOTE_LENGTH_MIN : length; }
	void setLengthByPos(i64_t pos) noexcept;


	// mLocation
	
	GrVec3f spatialLocation() const noexcept { return mLocation; }
	r32_t angle() const noexcept { return mLocation.mX; }
	r32_t distance() const noexcept { return mLocation.mY; }
	r32_t elevation() const noexcept { return mLocation.mZ; }

	void setLocation(const GrVec3f &location) noexcept {
		setAngle(location.mX);
		setDistance(location.mY);
		setElevation(location.mZ);
	}

	void setLocation(r32_t angle, r32_t distance, r32_t elevation) noexcept {
		setAngle(angle);
		setDistance(distance);
		setElevation(elevation);
	}

	void setAngle(r32_t angle) noexcept { mLocation.mX = Gr::limitDegree360(angle); }
	void rotateAngle(r32_t angle) noexcept { setAngle(mLocation.mX + angle); }
	void setDistance(r32_t distance) noexcept {
		mLocation.mY = distance < 0.0f ? 0.0f : distance > 1.0f ? 1.0f : distance;
	}
	void setElevation(r32_t elevation) noexcept {
		mLocation.mZ = elevation < -1.0f ? -1.0f : elevation > 1.0f ? 1.0f : elevation;
	}


	// mFreq

	r32_t freq() const noexcept { return mFreq; }
    r32_t pitch() const noexcept;
	void setFreq(r32_t freq) noexcept { mFreq = freq; }
	void setPitch(r32_t pitch) noexcept;
	void stepPitch(r32_t pitch) noexcept;
	void snapPitch() noexcept;


	// mVelocity, mReleaseVelocity

	r32_t velocity() const noexcept { return mVelocity; }
	void setVelocity(r32_t velocity) noexcept {
		mVelocity = velocity < 0.001f ? 0.001f : velocity > 1.0f ? 1.0f : velocity;
	}

	r32_t releaseVelocity() const noexcept { return mReleaseVelocity; }
	void setReleaseVelocity(r32_t velocity) noexcept {
		mReleaseVelocity = velocity < 0.001f ? 0.001f : velocity > 1.0f ? 1.0f : velocity;
	}


	// mVibrato

	r32_t vibratoDelay() const noexcept { return mVibratoDelay; }
	r32_t vibratoFadeIn() const noexcept { return mVibratoFadeIn; }
	r32_t vibratoLevel() const noexcept { return mVibratoLevel; }
	r32_t vibratoFreq() const noexcept { return mVibratoFreq; }

	void setVibratoDelay(r32_t delay) noexcept { mVibratoDelay = delay < 0.0f ? 0.0f : delay; }
	void setVibratoFadeIn(r32_t fadeIn) noexcept { mVibratoFadeIn = fadeIn < 0.0f ? 0.0f : fadeIn; }
	void setVibratoLevel(r32_t level) noexcept { mVibratoLevel = level < 0.0f ? 0.0f : level; }
	void setVibratoFreq(r32_t freq) noexcept { mVibratoFreq = freq < 0.001f ? 0.001f : freq; }

	// mVariables
	
	r32_t variableA() const noexcept { return mVariables[0]; }
	r32_t variableB() const noexcept { return mVariables[1]; }
	r32_t variableC() const noexcept { return mVariables[2]; }
	r32_t variableD() const noexcept { return mVariables[3]; }
	r32_t variableValue(i32_t index) const noexcept {
		return index >= 0 && index < VARIABLE_COUNT ? mVariables[index] : 0.0f;
	}
	void setVariable(i32_t index, r32_t value) noexcept {
		if (index >= 0 && index < VARIABLE_COUNT) mVariables[index] = value;
	}

	// mParamSet

	u16_t paramSetA() const noexcept { return mParamSetA; }
	void setParamSetA(u16_t paramSet) noexcept { mParamSetA = paramSet; }
    u16_t paramSetB() const noexcept { return mParamSetB; }
    void setParamSetB(u16_t paramSet) noexcept { mParamSetB = paramSet; }

	// mFlags

	u16_t flags() const noexcept { return mFlags; }
	bool isSelected() const noexcept { return mFlags & FLAG_SELECTED; }
	bool isOnActiveLayer() const noexcept { return mFlags & FLAG_ON_ACTIVE_LAYER; }
	bool isVisible() const noexcept { return mFlags & FLAG_VISIBLE; }

	void select() noexcept { mFlags |= FLAG_SELECTED; }
	void deselect() noexcept { mFlags &= ~FLAG_SELECTED; }
	void toggleSelection() noexcept { mFlags ^= FLAG_SELECTED; }
	void setSelected(bool flag) noexcept { flag ? mFlags |= FLAG_SELECTED : mFlags &= ~FLAG_SELECTED; }
	void setOnActiveLayerFlag() noexcept { mFlags |= FLAG_ON_ACTIVE_LAYER; }
	void clearOnActiveLayerFlag() noexcept { mFlags &= ~FLAG_ON_ACTIVE_LAYER; }
	void setOnActiveLayerFlag(bool flag) noexcept {
		flag ? mFlags |= FLAG_ON_ACTIVE_LAYER : mFlags &= ~FLAG_ON_ACTIVE_LAYER;
	}
	void show() noexcept { mFlags |= FLAG_VISIBLE; }
	void hide() noexcept { mFlags &= ~FLAG_VISIBLE; }
	void setVisible(bool flag) noexcept { flag ? mFlags |= FLAG_VISIBLE : mFlags &= ~FLAG_VISIBLE; }

	// mConnectionCount

	i32_t connectionCount() const noexcept { return mConnectionCount; }

	// mFollowing

	bool hasFollower() const noexcept { return mFollowing != nullptr; }

	// Helpers

	const GrMusicNote *lastFollowingNote() const noexcept;
	void pitchString(i32_t strSize, char *outStr) const noexcept;
	r32_t tuningAsCent() const noexcept;

	// Data file

	void writeToDataFile(GrFile *file) const noexcept;
	bool readFromDataFile(GrFile *file, i16_t *propertyIDTable, i32_t propertyCount) noexcept;
};



#endif  /* __GrMusicNote_h__ */
