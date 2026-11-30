//
//  GrQTMovieAtom.h
//  grainlib
//
//  Created by Roald Christesen on 07.02.16.
//

#ifndef __GrQTMovieAtom_h__
#define __GrQTMovieAtom_h__

#include "Gr.h"
#include "GrChain.h"
#include "GrMat3.h"



typedef struct {
	u32_t mTrackDuration;
	u32_t mMediaTime;
	r64_t mMediaRate;
} GrQTMovieTimeEditListItem;



typedef struct {
	u32_t mSize;
	fourcc_t mType;
	u8_t mVersion;
	u8_t mFlags[3];
	u8_t *mData;
} GrQTMovieDataReferenceItem;



typedef struct {
	u32_t mSampleCount;
	u32_t mSampleDuration;
} GrQTMovieTimeToSampleItem;



typedef struct {
	u32_t mFirstChunk;
	u32_t mSamplesPerChunk;
	u32_t mSampleDescriptionID;
} GrQTMovieSamplesToChunkItem;



// General Structure of a Sample Description

typedef struct {
	u32_t mDescriptionSize;
	u32_t mDataFormat;
	u16_t mDataReferenceIndex;
} GrQTMovieGeneralSampleDescription;



// Video Sample Description

typedef struct {
	GrQTMovieGeneralSampleDescription mGeneralDescription;
	
	u16_t mVersion;
	u16_t mRevisionLevel;
	fourcc_t mVendor;
	u32_t mTemporalQuality;
	u32_t mSpatialQuality;
	u16_t mWidth;
	u16_t mHeight;
	r32_t mHorizontalResolution;
	r32_t mVerticalResolution;
	u32_t mDataSize;
	u16_t mFrameCount;
	char mCompressorName[33];
	u16_t mDepth;
	i16_t mColorTableID;
	
	// Extensions
	bool mAtomFound_gama;
	bool mAtomFound_fiel;
	bool mAtomFound_mjqt;
	bool mAtomFound_mjht;
	bool mAtomFound_esds;
	bool mAtomFound_avcC;
	bool mAtomFound_pasp;
	bool mAtomFound_colr;
	bool mAtomFound_clap;
	
	r32_t mGamma;
	fourcc_t mColorParameterType;
	u16_t mPrimariesIndex;
	u16_t mTransferFunctionIndex;
	u16_t mMatrixIndex;

	u8_t mFieldCount;
	u8_t mFieldOrdering;
	u32_t mHSpacing;
	u32_t mVSpacing;
	i32_t mApertureWidthN;
	i32_t mApertureWidthD;
	i32_t mApertureHeightN;
	i32_t mApertureHeightD;
	i32_t mHorizOffN;
	i32_t mHorizOffD;
	i32_t mVertOffN;
	i32_t mVertOffD;
} GrQTMovieVideoSampleDescription;



// Sound Sample Description

typedef struct {
	GrQTMovieGeneralSampleDescription mGeneralDescription;
	
	// Version 0
	u16_t mVersion;
	u16_t mRevisionLevel;
	fourcc_t mVendor;
	u16_t mNumberOfChannels;
	u16_t mSampleSize;
	i16_t mCompressionID;
	u16_t mPacketSize;
	r64_t mSampleRate;
	
	// Version 1
	u32_t mSamplesPerPacket;
	u32_t mBytesPerPacket;
	u32_t mBytesPerFrame;
	u32_t mBytesPerSample;
	
	// Version 2
	u32_t mReserved[4];
	
} GrQTMovieSoundSampleDescription;



typedef struct {
	GrQTMovieGeneralSampleDescription mGeneralDescription;
	
	// Version 0
	u16_t mVersion;
	u16_t mRevisionLevel;
	fourcc_t mVendor;
	u16_t mAlways3;
	u16_t mAlways16;
	i16_t mAlwaysMinus2;
	u16_t mAlways0;
	u32_t mAlways65536;
	
	// Version 1
	u32_t mSizeOfStructOnly;
	r64_t mAudioSampleRate;
	u32_t mNumAudioChannels;
	u32_t mAlways7F000000;
	
	// Version 2
	u32_t mConstBitsPerChannel;
	u32_t mFormatSpecificFlags;
	u32_t mConstBytesPerAudioPacket;
	u32_t mConstLPCMFramesPerAudioPacket;
	
} GrQTMovieSoundSampleDescription2;



// Timecode Sample Description

typedef struct {
	GrQTMovieGeneralSampleDescription mGeneralDescription;
	
	i32_t mFlags;
	u32_t mTimeScale;
	u32_t mFrameDuration;
	u8_t mNumberOfFrames;
	// TODO: sourceReference;
	
} GrQTMovieTimecodeSampleDescription;



class GrMovieDecoder;
class GrMovieFile;



/*
 *	Atom
 *
 ********************************************************************************/


class GrQTMovieAtom : public GrChainElement {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	GrQTMovieAtom *mParent;
	fourcc_t mType;
	u64_t mSize;
	u32_t mDepth;

	bool mFull;
	bool mContainer;

	i64_t mFilePos;		// Position in file
	char mTypeStr[GR_FOURCC_STRING_LENGTH];

	GrMovieDecoder *mDecoder;
	
	GrChain mChildAtomsChain;


public:
	GrQTMovieAtom(GrMovieDecoder *decoder);
	GrQTMovieAtom(GrQTMovieAtom *parentAtom, fourcc_t atomType, u64_t atomSize, u64_t atomFilePos);
	~GrQTMovieAtom();

	void writeLogTree(i32_t *index, i16_t indent = 0, FILE *stream = stderr);


	fourcc_t getType() { return mType; }
	void setType(fourcc_t type) { mType = type; }
	const char *getTypeStr() { return mTypeStr; }

	u64_t getSize() { return mSize; }
	void setSize(u64_t size) { mSize = size; }

	i32_t getDepth() { return mDepth; }
	void setDepth(i32_t depth) { mDepth = depth; }
	
	bool isFull() { return mFull; }
	void setFull(bool full) { mFull = full; }
	
	bool isContainer() { return mContainer; }
	void setContainer(bool container) { mContainer = container; }
	
	GrMovieFile *getMovieFile();
	
	i32_t getChildAtomsCount() { return mChildAtomsChain.getElementCount(); }
	
	GrQTMovieAtom *addChildAtom(fourcc_t atomType, u64_t atomSize, u64_t atomFilePos);
	GrQTMovieAtom *getFirstChildAtom();
	
	bool isParentAtomOfType(fourcc_t atomType);
	GrQTMovieAtom *getParentAtom();
	GrQTMovieAtom *getAncestorAtomByType(fourcc_t atomType);
	GrQTMovieAtom *getChildAtomByType(fourcc_t atomType);
	GrQTMovieAtom *getDescendantAtomByTypePath(const char *atomTypePath);
	GrQTMovieAtom *getChildOfAncestorAtomByType(fourcc_t childAtomType, fourcc_t ancestorAtomType);
	
	GrQTMovieAtom *getPrevAtom() { return (GrQTMovieAtom *)GrChainElement::getPrev(); }
	GrQTMovieAtom *getNextAtom() { return (GrQTMovieAtom *)GrChainElement::getNext(); }
};



/*
 *	Full Atom
 *
 ********************************************************************************/


class GrQTMovieFullAtom : public GrQTMovieAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

public:
	u8_t mFullVersion;
	u8_t mFullFlags[3];
	
public:
	GrQTMovieFullAtom(GrQTMovieAtom *parentAtom, fourcc_t atomType, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieFullAtom();
};



/*
 *	File Type Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_ftyp : public GrQTMovieAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

public:
	enum {
		BRAND_MAX_COUNT = 16
	};

protected:
	u8_t mMinorVersion[4];
	i32_t mBrandsCount;
	fourcc_t mBrands[BRAND_MAX_COUNT];
	bool mMainBrandIsQuickTime;
	bool mQuickTimeBrandFound;
	bool mARRIBrandFound;

public:
	GrQTMovieAtom_ftyp(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_ftyp();
	
	void addBrand(fourcc_t brand);

};



/*
 *	Movie Header Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_mvhd : public GrQTMovieFullAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mCreationTime;
	u32_t mModificationTime;
	u32_t mTimeScale;
	u32_t mDuration;
	r64_t mPreferredRate;
	r32_t mPreferredVolume;
	GrMat3f mMatrix;
	u32_t mPreviewTime;
	u32_t mPreviewDuration;
	u32_t mPosterTime;
	u32_t mSelectionTime;
	u32_t mSelectionDuration;
	u32_t mCurrentTime;
	u32_t mNextTrackID;
	
public:
	GrQTMovieAtom_mvhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_mvhd();
};



/*
 *	Track Header Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_tkhd : public GrQTMovieFullAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mCreationTime;
	u32_t mModificationTime;
	u32_t mTrackID;
	u32_t mDuration;
	u16_t mLayer;
	u16_t mAlternateGroup;
	r32_t mVolume;
	GrMat3f mMatrix;
	r32_t mTrackWidth;
	r32_t mTrackHeight;
	
public:
	GrQTMovieAtom_tkhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_tkhd();
};



/*
 *	Track Clean Aperture Dimensions Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_clef : public GrQTMovieFullAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	r32_t mWidth;
	r32_t mHeight;

public:
	GrQTMovieAtom_clef(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_clef();
};



/*
 *	Track Production Aperture Dimensions Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_prof : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	r32_t mWidth;
	r32_t mHeight;
	
public:
	GrQTMovieAtom_prof(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_prof();
};



/*
 *	Track Encoded Pixels Dimensions Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_enof : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	r32_t mWidth;
	r32_t mHeight;
	
public:
	GrQTMovieAtom_enof(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_enof();
};



/*
 *	Edit List Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_elst : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	GrQTMovieTimeEditListItem *mItems;

public:
	GrQTMovieAtom_elst(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_elst();
};



/*
 *	Media Header Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_mdhd : public GrQTMovieFullAtom {

	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mCreationTime;
	u32_t mModificationTime;
	u32_t mTimeScale;
	u32_t mDuration;
	u16_t mLanguage;
	u16_t mQuality;
	
public:
	GrQTMovieAtom_mdhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_mdhd();
};



/*
 *	Handler Reference Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_hdlr : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	fourcc_t mComponentType;
	fourcc_t mComponentSubType;
	fourcc_t mComponentManufacturer;
	u32_t mComponentFlags;
	u32_t mComponentFlagsMask;
	char *mComponentName;
	
public:
	GrQTMovieAtom_hdlr(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_hdlr();

	fourcc_t getComponentSubType() { return mComponentSubType; }
};



/*
 *	Video Media Information Header Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_vmhd : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u16_t mGraphicsMode;
	u16_t mOpColor[3];
	
public:
	GrQTMovieAtom_vmhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_vmhd();
};



/*
 *	Data Reference Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_dref : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	GrQTMovieDataReferenceItem *mItems;
	
public:
	GrQTMovieAtom_dref(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_dref();
};



/*
 *	Sample Description Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_stsd : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	fourcc_t mComponentSubType;
	
	u32_t mNumberOfEntries;
	size_t mDescriptionEntrySize;		// Size of one entry of the description
	void *mDescriptionData;				// Accessed through methods getVideoSampleDescriptionPtr...,
	
public:
	GrQTMovieAtom_stsd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_stsd();

	GrQTMovieGeneralSampleDescription *getGeneralSampleDescriptionPtr(u32_t index) const noexcept;
	GrQTMovieVideoSampleDescription *getVideoSampleDescriptionPtr(u32_t index) const noexcept;
	GrQTMovieSoundSampleDescription *getSoundSampleDescriptionPtr(u32_t index) const noexcept;
	GrQTMovieTimecodeSampleDescription *getTimecodeSampleDescriptionPtr(u32_t index) const noexcept;
};



/*
 *	Time-to-Sample Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_stts : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	GrQTMovieTimeToSampleItem *mItems;

	// Computed values
	u32_t mSampleDuration;		// When greater than 0, then all samples have the same duration
	u32_t mTotalSampleCount;	// Count the total number of samples

public:
	GrQTMovieAtom_stts(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_stts();
};



/*
 *	Sample-to-Chunk Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_stsc : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	GrQTMovieSamplesToChunkItem *mItems;
	
public:
	GrQTMovieAtom_stsc(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_stsc();
};



/*
 *	Sample Size Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_stsz : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mSampleSize;
	u32_t mNumberOfEntries;
	u32_t *mSampleSizeTable;
	
	// Not a atom variables
	u64_t mTotalSampleSize;

public:
	GrQTMovieAtom_stsz(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_stsz();
};



/*
 *	Chunk Offset Atom - 32 bit
 *
 ********************************************************************************/


class GrQTMovieAtom_stco : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	u64_t *mChunkOffsetTable;
	
public:
	GrQTMovieAtom_stco(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_stco();
};



/*
 *	Chunk Offset Atom - 64 bit
 *
 ********************************************************************************/


class GrQTMovieAtom_co64 : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mNumberOfEntries;
	u64_t *mChunkOffsetTable;
	
public:
	GrQTMovieAtom_co64(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_co64();
};




/*
 *	Sound Media Information Header Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_smhd : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	r32_t mBalance;
	u16_t mReserved;
	
public:
	GrQTMovieAtom_smhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_smhd();
};



/*
 *	Base Media Info Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_gmin : public GrQTMovieFullAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u16_t mGraphicsMode;
	u16_t mOpColor[3];
	r32_t mBalance;
	u16_t mReserved;
	
public:
	GrQTMovieAtom_gmin(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_gmin();
};



/*
 *	User Data Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_udta : public GrQTMovieAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:

public:
	GrQTMovieAtom_udta(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_udta();
};



/*
 *	Track Load Settings Atom
 *
 ********************************************************************************/


class GrQTMovieAtom_load : public GrQTMovieAtom {
	
	friend class GrQTMovieDecoder;
	friend class GrQTMovieTrack;

protected:
	u32_t mPreloadStartTime;
	u32_t mPreloadDuration;
	u32_t mPreloadFlags;
	u32_t mDefaultHints;
	
public:
	GrQTMovieAtom_load(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos);
	virtual ~GrQTMovieAtom_load();
};



#endif  /* __GrQTMovieAtom_h__ */
