//
//  GrQTMovieAtom.mm
//  grainlib
//
//  Created by Roald Christesen on 07.02.16.
//

#include "GrQTMovieAtom.h"
#include "GrMovieDecoder.h"
#include "GrQTMovieDecoder.h"
#include "GrMovieFile.h"



GrQTMovieAtom::GrQTMovieAtom(GrMovieDecoder *decoder) : GrChainElement() {

	mParent = nullptr;

	mType = GR_FOURCC_UNDEFINED;
	mSize = 0;
	mDepth = 0;
	
	mFull = false;
	mContainer = false;
	
	mFilePos = 0;
	mTypeStr[0] = 0;

	mDecoder = decoder;
}



GrQTMovieAtom::GrQTMovieAtom(GrQTMovieAtom *parentAtom, fourcc_t atomType, u64_t atomSize, u64_t atomFilePos) : GrChainElement() {
	
	mParent = parentAtom;

	mType = atomType;
	mSize = atomSize;
	mDepth = parentAtom ? parentAtom->mDepth + 1 : 0;
	
	mFull = false;
	mContainer = false;

	mFilePos = atomFilePos;
	Gr::fourCCToStr(atomType, mTypeStr);

	mDecoder = parentAtom ? parentAtom->mDecoder : nullptr;
}



GrQTMovieAtom::~GrQTMovieAtom() {
	
}



/* TODO:
void GrQTMovieAtom::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	log.startLabelRight(name, "GrQTMovieAtom");

	log.booleanYesNo("mParent", mParent);
	log.booleanYesNo("mParent", mParent);
	log.fourCC("mType", mType);
	log.size("mSize", mSize);

	log.uint32("mDepth", mDepth);
	log.boolean("mFull", mFull);
	log.boolean("mContainer", mContainer);

	log.boolean("mContainer", mContainer);
	log.int64("mFilePos", mFilePos);
	log.booleanYesNo("mDecoder", mDecoder);

	log.uint32("element count", mChildAtomsChain.getElementCount());
}
*/



/* TODO:
void GrQTMovieAtom::writeLogTree(i32_t *index, i16_t indent, FILE *stream) {

	GrLog log(stream, indent);

	log.startLine();
	if (index) {
		log.putInt32(*index);
		log.putColon();
	}
	log.str(mTypeStr);
	log.putComma();
	log.putSize(mSize);
	log.putStr(" bytes, depth: ");
	log.putUInt32(mDepth);
	log.putStr(", elements: ");
	log.putInt32(mChildAtomsChain.getElementCount());

	if (index)
		*index += 1;
	
	GrQTMovieAtom *childAtom = getFirstChildAtom();
	while (childAtom) {
		childAtom->writeLogTree(index, indent + 1, stream);
		childAtom = childAtom->getNextAtom();
	}
}
*/



GrMovieFile *GrQTMovieAtom::getMovieFile() {
	return mDecoder ? mDecoder->getMovieFile() : nullptr;
}




GrQTMovieAtom *GrQTMovieAtom::addChildAtom(fourcc_t atomType, u64_t atomSize, u64_t atomFilePos) {

	if (atomSize < 8) {
		mDecoder->addError(Gr::ERR_QUICKTIME_BAD_ATOM_SIZE, "GrQTMovieAtom::addChildAtom()");
		return nullptr;
	}


	GrQTMovieAtom *atom = nullptr;

	switch (atomType) {

		case 'wide':
		case 'trak':
		case 'meta':	// TODO: Implement 'meta'
		case 'mdat':
		case 'moov':
		case 'tapt':
		case 'edts':
		case 'mdia':
		case 'minf':
		case 'dinf':
		case 'stbl':
		case 'gmhd':
		case 'tmcd':	// TODO: Is there an atom named 'tmcd'?
		case 'stss':
		case 'free':
		case 'skip':
		case 'tref':
			atom = new GrQTMovieAtom(this, atomType, atomSize, atomFilePos);
			break;

		case 'ftyp': atom = new GrQTMovieAtom_ftyp(this, atomSize, atomFilePos); break;
		case 'mvhd': atom = new GrQTMovieAtom_mvhd(this, atomSize, atomFilePos); break;
		case 'tkhd': atom = new GrQTMovieAtom_tkhd(this, atomSize, atomFilePos); break;
		case 'clef': atom = new GrQTMovieAtom_clef(this, atomSize, atomFilePos); break;
		case 'prof': atom = new GrQTMovieAtom_prof(this, atomSize, atomFilePos); break;
		case 'enof': atom = new GrQTMovieAtom_enof(this, atomSize, atomFilePos); break;
		case 'elst': atom = new GrQTMovieAtom_elst(this, atomSize, atomFilePos); break;
		case 'mdhd': atom = new GrQTMovieAtom_mdhd(this, atomSize, atomFilePos); break;
		case 'hdlr': atom = new GrQTMovieAtom_hdlr(this, atomSize, atomFilePos); break;
		case 'vmhd': atom = new GrQTMovieAtom_vmhd(this, atomSize, atomFilePos); break;
		case 'dref': atom = new GrQTMovieAtom_dref(this, atomSize, atomFilePos); break;
		case 'stsd': atom = new GrQTMovieAtom_stsd(this, atomSize, atomFilePos); break;
		case 'stts': atom = new GrQTMovieAtom_stts(this, atomSize, atomFilePos); break;
		case 'stsc': atom = new GrQTMovieAtom_stsc(this, atomSize, atomFilePos); break;
		case 'stsz': atom = new GrQTMovieAtom_stsz(this, atomSize, atomFilePos); break;
		case 'stco': atom = new GrQTMovieAtom_stco(this, atomSize, atomFilePos); break;
		case 'co64': atom = new GrQTMovieAtom_co64(this, atomSize, atomFilePos); break;
		case 'smhd': atom = new GrQTMovieAtom_smhd(this, atomSize, atomFilePos); break;
		case 'gmin': atom = new GrQTMovieAtom_gmin(this, atomSize, atomFilePos); break;
		case 'udta': atom = new GrQTMovieAtom_udta(this, atomSize, atomFilePos); break;
		case 'load': atom = new GrQTMovieAtom_load(this, atomSize, atomFilePos); break;

		default:
			break;
	}
	
	try {
		mDecoder->setFilePos(atomFilePos + atomSize);
	}
	catch (...) {
		mDecoder->addError(Gr::ERR_FILE_CANT_SET_POS, "GrQTMovieAtom::addChildAtom()");
	}

	if (atom) {
		mChildAtomsChain.addElement(atom);
	}
	
	return atom;
}



GrQTMovieAtom *GrQTMovieAtom::getFirstChildAtom() {
	return (GrQTMovieAtom *)mChildAtomsChain.getFirstElement();
}



bool GrQTMovieAtom::isParentAtomOfType(fourcc_t atomType) {
	return mParent->mType == atomType;
}



GrQTMovieAtom *GrQTMovieAtom::getParentAtom() {
	return mParent;
}



GrQTMovieAtom *GrQTMovieAtom::getAncestorAtomByType(fourcc_t atomType) {

	GrQTMovieAtom *ancestorAtom = mParent;
	while (ancestorAtom) {
		if (ancestorAtom->mType == atomType)
			return ancestorAtom;
		
		ancestorAtom = ancestorAtom->mParent;
	}
	
	return nullptr;
}



GrQTMovieAtom *GrQTMovieAtom::getChildAtomByType(fourcc_t atomType) {

	GrQTMovieAtom *childAtom = (GrQTMovieAtom *)mChildAtomsChain.getFirstElement();
	while (childAtom) {
		if (childAtom->mType == atomType)
			return childAtom;
		
		childAtom = childAtom->getNextAtom();
	}
	
	return nullptr;
}



GrQTMovieAtom *GrQTMovieAtom::getDescendantAtomByTypePath(const char *atomTypePath) {
	
	if (!atomTypePath)
		return nullptr;
	
	size_t length = strlen(atomTypePath);
	
	if ((length + 1) % 5)		// Check valid atomTypeChain length, can be 4, 9, 14, 19, 24 ....
		return nullptr;

	if (length < 4)
		return nullptr;

	i32_t n = (i32_t)(length + 1) / 5;	// Number of atom types
	
	GrQTMovieAtom *currentAtom = this;
	
	char *s = (char *)atomTypePath;
	for (i32_t i = 0; i < n; i++) {
		fourcc_t atomType = Gr::fourCCFromString(s);
		currentAtom = currentAtom->getChildAtomByType(atomType);
		if (!currentAtom)
			return nullptr;
		
//		printf("%s found\n", currentAtom->typeStr);
		
		s += 5;
	}
	
	return currentAtom;
}



GrQTMovieAtom *GrQTMovieAtom::getChildOfAncestorAtomByType(fourcc_t childAtomType, fourcc_t ancestorAtomType) {
	GrQTMovieAtom *ancestorAtom = getAncestorAtomByType(ancestorAtomType);
	if (!ancestorAtom)
		return nullptr;
	
	return ancestorAtom->getChildAtomByType(childAtomType);
}



/*
 *	GrQTMovieFullAtom
 *
 ********************************************************************************/


GrQTMovieFullAtom::GrQTMovieFullAtom(GrQTMovieAtom *parentAtom, fourcc_t atomType, u64_t atomSize, u64_t atomFilePos) : GrQTMovieAtom(parentAtom, atomType, atomSize, atomFilePos) {

	mFull = true;

	u8_t buffer[4];
	
	getMovieFile()->read(4, buffer);
	
	mFullVersion = buffer[0];
	mFullFlags[0] = buffer[1];
	mFullFlags[1] = buffer[2];
	mFullFlags[2] = buffer[3];
}



GrQTMovieFullAtom::~GrQTMovieFullAtom() {}



/* TODO:
void GrQTMovieFullAtom::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieAtom::writeLog(name ? name : "GrQTMovieFullAtom", indent, stream);
	
	GrLog log(stream, indent + 1);

	char buffer[100];
	sprintf(buffer, "version: %d, flags: %d, %d, %d\n",
 mFullVersion, mFullFlags[0], mFullFlags[1], mFullFlags[2]);
	log.str(buffer);
}
*/



/*
 *	GrQTMovieAtom_ftyp
 *
 ********************************************************************************/


GrQTMovieAtom_ftyp::GrQTMovieAtom_ftyp(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieAtom(parentAtom, 'ftyp', atomSize, atomFilePos) {

	mBrandsCount = 0;
	mMainBrandIsQuickTime = false;
	mQuickTimeBrandFound = false;
	mARRIBrandFound = false;

	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		if (!movieFile)
			GR_THROW(Gr::ERR_NULL_DATA);

		fourcc_t brand = movieFile->readFourCC();	// Major Brand
		addBrand(brand);

		movieFile->read(4, mMinorVersion);
			
		i32_t n = (i32_t)((atomSize - 16) / sizeof(fourcc_t));
		for (i32_t i = 0; i < n; i++) {
			brand = movieFile->readFourCC();
			addBrand(brand);
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_ftyp()");
}



GrQTMovieAtom_ftyp::~GrQTMovieAtom_ftyp() {}



/* TODO:
void GrQTMovieAtom_ftyp::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {

	GrQTMovieAtom::writeLog(name ? name : "GrQTMovieAtom_ftyp - File type compatibility Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.int32("mBrandsCount", mBrandsCount);
	log.right();
	for (i32_t i = 0; i < mBrandsCount; i++) {
		log.fourCC(nullptr, mBrands[i]);
	}
	log.left();
	
	char buffer[100];
	sprintf(buffer, "minorVersion %d %d %d %d\n",
 mMinorVersion[0], mMinorVersion[1], mMinorVersion[2], mMinorVersion[3]);
	log.str(buffer);
	
	log.booleanYesNo("mMainBrandIsQuickTime", mMainBrandIsQuickTime);
	log.booleanYesNo("mQuickTimeBrandFound", mQuickTimeBrandFound);
	log.booleanYesNo("mARRIBrandFound", mARRIBrandFound);
}
*/



void GrQTMovieAtom_ftyp::addBrand(fourcc_t brand) {

	if (mBrandsCount < BRAND_MAX_COUNT) {
		mBrands[mBrandsCount] = brand;
		
		switch (brand) {
			case 'qt  ':
				mBrandsCount == 0 ? mMainBrandIsQuickTime = true : mQuickTimeBrandFound = true;
				break;
			case 'ARRI':
				mARRIBrandFound = true;
				break;
		}
		
		mBrandsCount++;
	}
	else
		mDecoder->addError(GrQTMovieDecoder::ERR_IN_FTYP_ATOM_TO_MANY_BRANDS, "GrQTMovieAtom_ftyp::addBrand()");
}



/*
 *	GrQTMovieAtom_mvhd
 *
 ********************************************************************************/


GrQTMovieAtom_mvhd::GrQTMovieAtom_mvhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'mvhd', atomSize, atomFilePos) {
	
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mCreationTime = movieFile->readUInt32();
		mModificationTime = movieFile->readUInt32();
		mTimeScale = movieFile->readUInt32();
		mDuration = movieFile->readUInt32();
		mPreferredRate = movieFile->readFixPoint16_16();
		mPreferredVolume = movieFile->readFixPoint8_8();

		movieFile->skip(10);	// Reserved
		
		movieFile->readQTMovieMat3(mMatrix);

		mPreviewTime = movieFile->readUInt32();
		mPreviewDuration = movieFile->readUInt32();
		mPosterTime = movieFile->readUInt32();
		mSelectionTime = movieFile->readUInt32();
		mSelectionDuration = movieFile->readUInt32();
		mCurrentTime = movieFile->readUInt32();
		mNextTrackID = movieFile->readUInt32();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_mvhd::GrQTMovieAtom_mvhd()");
}



GrQTMovieAtom_mvhd::~GrQTMovieAtom_mvhd() {}



/* TODO:
void GrQTMovieAtom_mvhd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQuickTimeAtom_mvhd - Movie Header Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.quickTimeTime("mCreationTime", mCreationTime);
	log.quickTimeTime("mModificationTime", mModificationTime);
	log.uint32("mTimeScale", mTimeScale);
	log.uint32("mDuration", mDuration);

	log.real64("mPreferredRate", mPreferredRate);
	log.real32("mPreferredVolume", mPreferredVolume);

	log.mat3("mMatrix", mMatrix);

	log.uint32("mPreviewTime", mPreviewTime);
	log.uint32("mPreviewDuration", mPreviewDuration);
	log.uint32("mPosterTime", mPosterTime);
	log.uint32("mSelectionTime", mSelectionTime);
	log.uint32("mSelectionDuration", mSelectionDuration);
	log.uint32("mCurrentTime", mCurrentTime);
	log.uint32("mNextTrackID", mNextTrackID);
}
*/



/*
 *	GrQTMovieAtom_tkhd
 *
 ********************************************************************************/


GrQTMovieAtom_tkhd::GrQTMovieAtom_tkhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'tkhd', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mCreationTime = movieFile->readUInt32();
		mModificationTime = movieFile->readUInt32();

		mTrackID = movieFile->readUInt32();
		movieFile->skip(4);	// Reserved
		mDuration = movieFile->readUInt32();
		movieFile->skip(8);	// Reserved
		mLayer = movieFile->readUInt16();
		mAlternateGroup = movieFile->readUInt16();
		mVolume = movieFile->readFixPoint8_8();
		movieFile->skip(2);	// Reserved

		movieFile->readQTMovieMat3(mMatrix);
		
		mTrackWidth = movieFile->readFixPoint16_16();
		mTrackHeight = movieFile->readFixPoint16_16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_tkhd::GrQTMovieAtom_tkhd()");
}



GrQTMovieAtom_tkhd::~GrQTMovieAtom_tkhd() {}



/* TODO:
void GrQTMovieAtom_tkhd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {

	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_tkhd - Track Header Atom", indent, stream);

	GrLog log(stream, indent + 1);
	
	log.quickTimeTime("mCreationTime", mCreationTime);
	log.quickTimeTime("mModificationTime", mModificationTime);

	log.uint32("mTrackID", mTrackID);
	log.uint32("mDuration", mDuration);
	log.uint32("mLayer", mLayer);
	log.uint32("mAlternateGroup", mAlternateGroup);

	log.real32("mVolume", mVolume);
	log.matrix3("mMatrix", mMatrix);

	log.real32("mTrackWidth", mTrackWidth);
	log.real32("mTrackHeight", mTrackHeight);
}
 */



/*
 *	GrQTMovieAtom_clef
 *
 ********************************************************************************/


GrQTMovieAtom_clef::GrQTMovieAtom_clef(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'clef', atomSize, atomFilePos) {

	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();

		mWidth = movieFile->readFixPoint16_16();
		mHeight = movieFile->readFixPoint16_16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_clef::GrQTMovieAtom_clef()");
}



GrQTMovieAtom_clef::~GrQTMovieAtom_clef() {}



/* TODO:
void GrQTMovieAtom_clef::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {

	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_clef - Track Clean Aperture Dimensions Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.real32("mWidth", mWidth);
	log.real32("mHeight", mHeight);
}
 */



/*
 *	GrQTMovieAtom_prof
 *
 ********************************************************************************/


GrQTMovieAtom_prof::GrQTMovieAtom_prof(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'prof', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mWidth = movieFile->readFixPoint16_16();
		mHeight = movieFile->readFixPoint16_16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_prof::GrQTMovieAtom_prof");
}



GrQTMovieAtom_prof::~GrQTMovieAtom_prof() {}



/* TODO:
void GrQTMovieAtom_prof::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_prof - Track Production Aperture Dimensions Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.real32("mWidth", mWidth);
	log.real32("mHeight", mHeight);
}
 */



/*
 *	GrQTMovieAtom_enof
 *
 ********************************************************************************/


GrQTMovieAtom_enof::GrQTMovieAtom_enof(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'enof', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mWidth = movieFile->readFixPoint16_16();
		mHeight = movieFile->readFixPoint16_16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_enof::GrQTMovieAtom_enof()");
}



GrQTMovieAtom_enof::~GrQTMovieAtom_enof() {}



/* TODO:
void GrQTMovieAtom_enof::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_enof - Track Encoded Pixels Dimensions Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.real32("mWidth", mWidth);
	log.real32("mHeight", mHeight);
}
*/



/*
 *	GrQTMovieAtom_elst
 *
 ********************************************************************************/


GrQTMovieAtom_elst::GrQTMovieAtom_elst(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'elst', atomSize, atomFilePos) {

	mNumberOfEntries = 0;
	mItems = nullptr;
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();

		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mItems = (GrQTMovieTimeEditListItem *)malloc(sizeof(GrQTMovieTimeEditListItem) * mNumberOfEntries);
			if (!mItems)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				GrQTMovieTimeEditListItem *item = &mItems[i];
				item->mTrackDuration = movieFile->readUInt32();
				item->mMediaTime = movieFile->readUInt32();
				item->mMediaRate = movieFile->readFixPoint16_16();
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_elst::GrQTMovieAtom_elst()");
}



GrQTMovieAtom_elst::~GrQTMovieAtom_elst() {
	free(mItems);
}



/* TODO:
void GrQTMovieAtom_elst::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_elst - Edit List Atom", indent, stream);

	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mItems && mNumberOfEntries > 0) {

		char buffer[200];
		log.right();

		for (u32_t i = 0; i < mNumberOfEntries; i++) {
		
			sprintf(buffer, "%d: trackDuration: %d, mediaTime: %d, mediaRate: %f\n",
					i, mItems[i].mTrackDuration, mItems[i].mMediaTime, mItems[i].mMediaRate);
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_mvhd
 *
 ********************************************************************************/


GrQTMovieAtom_mdhd::GrQTMovieAtom_mdhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'mdhd', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mCreationTime = movieFile->readUInt32();
		mModificationTime = movieFile->readUInt32();
		mTimeScale = movieFile->readUInt32();
		mDuration = movieFile->readUInt32();
		mLanguage = movieFile->readUInt16();
		mQuality = movieFile->readUInt16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_mdhd::GrQTMovieAtom_mdhd()");
}



GrQTMovieAtom_mdhd::~GrQTMovieAtom_mdhd() {}



/* TODO:
void GrQTMovieAtom_mdhd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_mdhd - Media Header Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.quickTimeTime("mCreationTime", mCreationTime);
	log.quickTimeTime("mModificationTime", mModificationTime);

	log.uint32("mTimeScale", mTimeScale);
	log.uint32("mDuration", mDuration);
	log.uint32("mLanguage", mLanguage);
	log.uint32("mQuality", mQuality);
}
*/



/*
 *	GrQTMovieAtom_hdlr
 *
 ********************************************************************************/


GrQTMovieAtom_hdlr::GrQTMovieAtom_hdlr(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'hdlr', atomSize, atomFilePos) {
	
	mComponentName = nullptr;
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mComponentType = movieFile->readFourCC();
		mComponentSubType = movieFile->readFourCC();
		mComponentManufacturer = movieFile->readFourCC();

		mComponentFlags = movieFile->readUInt32();
		mComponentFlagsMask = movieFile->readUInt32();

		i32_t length = (i32_t)atomSize - 32;
		mComponentName = (char *)malloc(length + 1);
		if (mComponentName) {
			movieFile->readStr(length, mComponentName);
			mComponentName[length] = 0;
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_hdlr::GrQTMovieAtom_hdlr()");
}



GrQTMovieAtom_hdlr::~GrQTMovieAtom_hdlr() {
	free(mComponentName);
}



/* TODO:
void GrQTMovieAtom_hdlr::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_hdlr - Handler Reference Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.fourCC("mComponentType", mComponentType);
	log.fourCC("mComponentSubType", mComponentSubType);
	log.fourCC("mComponentManufacturer", mComponentManufacturer);

	log.uint32("mComponentFlags", mComponentFlags);
	log.uint32("mComponentFlagsMask", mComponentFlagsMask);
	log.str("mComponentName", mComponentName);
}
*/



/*
 *	GrQTMovieAtom_hdlr
 *
 ********************************************************************************/


GrQTMovieAtom_vmhd::GrQTMovieAtom_vmhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'vmhd', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();

		mGraphicsMode = movieFile->readUInt16();
		movieFile->readUInt16Array(3, mOpColor);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_vmhd::GrQTMovieAtom_vmhd()");
}



GrQTMovieAtom_vmhd::~GrQTMovieAtom_vmhd() {
}



/* TODO:
void GrQTMovieAtom_vmhd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_vmhd - Video Media Information Header Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.uint32("mGraphicsMode", mGraphicsMode);
	log.uint32("mOpColor[0])", mOpColor[0]);
	log.uint32("mOpColor[1])", mOpColor[1]);
	log.uint32("mOpColor[2])", mOpColor[2]);
}
*/



/*
 *	GrQTMovieAtom_dref
 *
 ********************************************************************************/


GrQTMovieAtom_dref::GrQTMovieAtom_dref(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'dref', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mItems = nullptr;
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mItems = (GrQTMovieDataReferenceItem *)malloc(sizeof(GrQTMovieDataReferenceItem) * mNumberOfEntries);
			if (!mItems)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);

			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				mItems[i].mData = nullptr;
			}
			
			for (i32_t i = 0; i < mNumberOfEntries; i++) {
				GrQTMovieDataReferenceItem *item = &mItems[i];
				item->mSize = movieFile->readUInt32();
				item->mType = movieFile->readFourCC();
				item->mVersion = movieFile->readUInt8();
				movieFile->read(3, item->mFlags);
				
				if (item->mSize > 12) {
					u32_t dataSize = item->mSize - 12;
					item->mData = (u8_t *)malloc(dataSize);
					if (!item->mData)
						GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
					movieFile->read(dataSize, item->mData);
				}
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_dref::GrQTMovieAtom_dref");
}



GrQTMovieAtom_dref::~GrQTMovieAtom_dref() {
	
	// TODO: free item->mData = (u8_t *)malloc(dataSize);
	free(mItems);
}



/* TODO:
void GrQTMovieAtom_dref::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "~GrQTMovieAtom_dref - Data Reference Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mItems && mNumberOfEntries > 0) {

		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {

			char typeString[GR_FOURCC_STRING_LENGTH];
			Gr::fourCCToStr(mItems[i].mType, typeString);
			
			char buffer[200];

			sprintf(buffer, "%d: size: %d, type: %s, version: %d, flags: %d, %d, %d\n",
					i, mItems[i].mSize, typeString,
 mItems[i].mVersion, mItems[i].mFlags[0], mItems[i].mFlags[1], mItems[i].mFlags[2]);
			
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_stsd
 *
 ********************************************************************************/


GrQTMovieAtom_stsd::GrQTMovieAtom_stsd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'stsd', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mDescriptionEntrySize = 0;		// Undefined
	mDescriptionData = nullptr;	// Not allocated
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
	
		
		// Go back to the 'hdlr' atom to get the componentSubType
		
		GrQTMovieAtom_hdlr *hdlrAtom = (GrQTMovieAtom_hdlr *)getChildOfAncestorAtomByType('hdlr', 'mdia');
		if (!hdlrAtom)
			GR_THROW(Gr::ERR_SPECIFIC);

		mComponentSubType = hdlrAtom->getComponentSubType();

		if (mNumberOfEntries > 0) {

			if (mComponentSubType == 'vide') {

				// Video Sample Description
				
				mDescriptionEntrySize = sizeof(GrQTMovieVideoSampleDescription);
			}
			else if (mComponentSubType == 'soun') {
				
				// Sound Sample Description
				
				// Important: Allocate memory for the largest possible description
				mDescriptionEntrySize = (u32_t)MAX(sizeof(GrQTMovieSoundSampleDescription),
													   sizeof(GrQTMovieSoundSampleDescription2));
			}
			else if (mComponentSubType == 'tmcd') {

				// Timecode Sample Description
				
				mDescriptionEntrySize = sizeof(GrQTMovieTimecodeSampleDescription);
			}
			else {
				mDecoder->addError(Gr::ERR_QUICKTIME_UNKNOWN_COMPONENT_SUBTYPE, "GrQTMovieAtom_stsd::GrQTMovieAtom_stsd()");
			}
			
			
			if (mDescriptionEntrySize == 0)
				GR_THROW(Gr::ERR_FATAL);

			mDescriptionData = malloc(mDescriptionEntrySize * mNumberOfEntries);
			if (!mDescriptionData)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);


			for (u32_t i = 0; i < mNumberOfEntries; i++) {

				GrQTMovieGeneralSampleDescription *description = getGeneralSampleDescriptionPtr(i);
				if (!description) {
					GR_THROW(Gr::ERR_FATAL);
				}


				description->mDescriptionSize = movieFile->readUInt32();
				description->mDataFormat = movieFile->readFourCC();
				movieFile->skip(6);
				description->mDataReferenceIndex = movieFile->readUInt16();
				
				if (mComponentSubType == 'vide') {

					GrQTMovieVideoSampleDescription *videoDescription = (GrQTMovieVideoSampleDescription *)description;
					
					videoDescription->mAtomFound_gama = false;
					videoDescription->mAtomFound_fiel = false;
					videoDescription->mAtomFound_mjqt = false;
					videoDescription->mAtomFound_mjht = false;
					videoDescription->mAtomFound_esds = false;
					videoDescription->mAtomFound_avcC = false;
					videoDescription->mAtomFound_pasp = false;
					videoDescription->mAtomFound_colr = false;
					videoDescription->mAtomFound_clap = false;
					
					videoDescription->mVersion = movieFile->readUInt16();
					videoDescription->mRevisionLevel = movieFile->readUInt16();
					videoDescription->mVendor = movieFile->readFourCC();
					videoDescription->mTemporalQuality = movieFile->readUInt32();
					videoDescription->mSpatialQuality = movieFile->readUInt32();
					videoDescription->mWidth = movieFile->readUInt16();
					videoDescription->mHeight = movieFile->readUInt16();
					videoDescription->mHorizontalResolution = movieFile->readFixPoint16_16();
					videoDescription->mVerticalResolution = movieFile->readFixPoint16_16();
					videoDescription->mDataSize = movieFile->readUInt32();
					videoDescription->mFrameCount = movieFile->readUInt16();

					movieFile->readStr(32, videoDescription->mCompressorName);
					videoDescription->mCompressorName[32] = 0;
					
					videoDescription->mDepth = movieFile->readUInt16();
					videoDescription->mColorTableID = movieFile->readInt16();
					
					if (videoDescription->mColorTableID == 0) {
						Gr::beep();	// TODO:!!!!
						GR_THROW(Gr::ERR_FATAL);
						// Color table is following
					}
					
					i64_t rest =  (i64_t)description->mDescriptionSize - 86;
					// 86 is the length of the description without a color table and without extensions
					
					
					// Video Sample Description Extensions
					
					while (rest > 8) {

						u32_t extAtomSize32;
						u64_t extAtomSize;
						u64_t extAtomDataSize;
						fourcc_t extAtomType;
						
						extAtomSize32 = movieFile->readUInt32();
						extAtomType = movieFile->readFourCC();
						rest -= 8;
						
						if (extAtomSize32 == 1) {
							extAtomSize = movieFile->readUInt64();
							rest -= 8;
							extAtomDataSize = extAtomSize - 16;
						}
						else if (extAtomSize32 < 8)
							GR_THROW(Gr::ERR_FATAL);	// TODO:!!!!!
						else {
							extAtomSize = extAtomSize32;
							extAtomDataSize = extAtomSize - 8;
						}
						
						switch (extAtomType) {
							case 'gama':
								videoDescription->mAtomFound_gama = true;
								videoDescription->mGamma = movieFile->readFixPoint16_16();
								rest -= 4;
								break;

							case 'colr':
								videoDescription->mAtomFound_colr = true;
								videoDescription->mColorParameterType = movieFile->readFourCC();
								videoDescription->mPrimariesIndex = movieFile->readUInt16();
								videoDescription->mTransferFunctionIndex = movieFile->readUInt16();
								videoDescription->mMatrixIndex = movieFile->readUInt16();
								rest -= (4 + 2 + 2 + 2);
								break;

							case 'fiel':
								videoDescription->mAtomFound_fiel = true;
								videoDescription->mFieldCount = movieFile->readUInt8();
								videoDescription->mFieldOrdering = movieFile->readUInt8();
								rest -= (1 + 1);
								break;
								
							case 'pasp':
								videoDescription->mAtomFound_pasp = true;
								videoDescription->mHSpacing = movieFile->readUInt32();
								videoDescription->mVSpacing = movieFile->readUInt32();
								rest -= (4 + 4);
								break;
								
							case 'clap':
								videoDescription->mAtomFound_clap = true;
								videoDescription->mApertureWidthN = movieFile->readInt32();
								videoDescription->mApertureWidthD = movieFile->readInt32();
								videoDescription->mApertureHeightN = movieFile->readInt32();
								videoDescription->mApertureHeightD = movieFile->readInt32();
								videoDescription->mHorizOffN = movieFile->readInt32();
								videoDescription->mHorizOffD = movieFile->readInt32();
								videoDescription->mVertOffN = movieFile->readInt32();
								videoDescription->mVertOffD = movieFile->readInt32();
								rest -= (8 * 4);
								break;
								
							case 'skip':
							case 'free':
							{
								movieFile->skip(extAtomSize - (4 + 4));
								rest -= extAtomSize - (4 + 4);
								break;
							}
								
							case 'mjqt':	// Used in Motion-JPEG
							case 'mjht':	// Used in Motion-JPEG
							case 'esds':	// Used in MPEG-4
							case 'avcC':	// Used in H.264
								mDecoder->addError(Gr::ERR_QUICKTIME_UNSUPPORTED_VIDEO_CONTENT, "GrQTMovieAtom_stsd::GrQTMovieAtom_stsd()");
								break;

							default:
								mDecoder->addError(Gr::ERR_QUICKTIME_UNKNOWN_ATOM, "GrQTMovieAtom_stsd::GrQTMovieAtom_stsd()");
								movieFile->skip(extAtomSize - (4 + 4));
								rest -= extAtomSize - (4 + 4);
								break;
						}
					}

					movieFile->skip(rest);
				}
				else if (mComponentSubType == 'soun') {
					
					GrQTMovieSoundSampleDescription *soundDescription = (GrQTMovieSoundSampleDescription *)description;
					
					soundDescription->mVersion = movieFile->readUInt16();
					soundDescription->mRevisionLevel = movieFile->readUInt16();
					soundDescription->mVendor = movieFile->readFourCC();
					
					if (soundDescription->mVersion < 2) {
						soundDescription->mNumberOfChannels = movieFile->readUInt16();
						soundDescription->mSampleSize = movieFile->readUInt16();
						soundDescription->mCompressionID = movieFile->readInt16();
						soundDescription->mPacketSize = movieFile->readUInt16();
						soundDescription->mSampleRate = movieFile->readFixPointU16_16();
						
						if (soundDescription->mVersion == 1) {
							soundDescription->mSamplesPerPacket = movieFile->readUInt32();
							soundDescription->mBytesPerPacket = movieFile->readUInt32();
							soundDescription->mBytesPerFrame = movieFile->readUInt32();
							soundDescription->mBytesPerSample = movieFile->readUInt32();
						}
					}
					else if (soundDescription->mVersion == 2) {
						GrQTMovieSoundSampleDescription2 *soundDescription = (GrQTMovieSoundSampleDescription2 *)description;
						
						soundDescription->mAlways3 = movieFile->readUInt16();
						soundDescription->mAlways16 = movieFile->readUInt16();
						soundDescription->mAlwaysMinus2 = movieFile->readInt16();
						soundDescription->mAlways0 = movieFile->readUInt16();
						soundDescription->mAlways65536 = movieFile->readUInt32();
						soundDescription->mSizeOfStructOnly = movieFile->readUInt32();
						soundDescription->mAudioSampleRate = movieFile->readReal64();		// TODO: Correct r64_t reading?
						soundDescription->mNumAudioChannels = movieFile->readUInt32();
						soundDescription->mAlways7F000000 = movieFile->readUInt32();
						soundDescription->mConstBitsPerChannel = movieFile->readUInt32();
						soundDescription->mFormatSpecificFlags = movieFile->readUInt32();
						soundDescription->mConstBytesPerAudioPacket = movieFile->readUInt32();
						soundDescription->mConstLPCMFramesPerAudioPacket = movieFile->readUInt32();
					}
					else {
						mDecoder->addError(Gr::ERR_QUICKTIME_UNSUPPORTED_AUDIO_CONTENT);
						GR_THROW(Gr::ERR_FILE_UNSUPPORTED_CONTENT);
					}
				}
				else if (mComponentSubType == 'tmcd') {
					GrQTMovieTimecodeSampleDescription *timecodeDescription = (GrQTMovieTimecodeSampleDescription *)description;
					
					movieFile->skip(4);	// Reserved
					timecodeDescription->mFlags = movieFile->readInt32();
					timecodeDescription->mTimeScale = movieFile->readUInt32();
					timecodeDescription->mFrameDuration = movieFile->readUInt32();
					timecodeDescription->mNumberOfFrames = movieFile->readUInt8();
					movieFile->skip(3);	// 24 bit Reserved
					
					// TODO: User data atom (often 'name') Source reference ... necessary?
				}
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_stsd::GrQTMovieAtom_stsd()");
}



GrQTMovieAtom_stsd::~GrQTMovieAtom_stsd() {
	
	free(mDescriptionData);
}



/* TODO:
void GrQTMovieAtom_stsd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_stsd - Sample Description Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);

	if (mNumberOfEntries > 0) {

		log.right();
		
		for (u32_t i = 0; i < mNumberOfEntries; i++) {

			log.uint32("entry", i);
			
			GrQTMovieGeneralSampleDescription *description = getGeneralSampleDescriptionPtr(i);
			if (!description) {
				log.fourCC("WARNING: description ignored for componentSubType", mComponentSubType);
			}
			else {
				log.uint32("mDescriptionSize", description->mDescriptionSize);
				log.fourCC("mDataFormat", description->mDataFormat);
				log.uint32("mDataReferenceIndex", description->mDataReferenceIndex);

				if (mComponentSubType == 'vide') {
					GrQTMovieVideoSampleDescription *videoDescription = (GrQTMovieVideoSampleDescription *)description;
					
					log.uint32("mVersion", videoDescription->mVersion);
					log.uint32("mRevisionLevel", videoDescription->mRevisionLevel);
					log.fourCC("mVendor", videoDescription->mVendor);
					log.uint32("mTemporalQuality", videoDescription->mTemporalQuality);
					log.uint32("mSpatialQuality", videoDescription->mSpatialQuality);
					log.uint32("mWidth", videoDescription->mWidth);
					log.uint32("mHeight", videoDescription->mHeight);
					log.real32("mVerticalResolution", videoDescription->mHorizontalResolution);
					log.real32("mHorizontalResolution", videoDescription->mVerticalResolution);
					log.uint32("mDataSize", videoDescription->mDataSize);
					log.uint32("mFrameCount", videoDescription->mFrameCount);
					log.uint32("mDepth", videoDescription->mDepth);
					log.uint32("mColorTableID", videoDescription->mColorTableID);
					
					if (videoDescription->mAtomFound_gama)
						log.real32("mGamma", videoDescription->mGamma);
					
					if (videoDescription->mAtomFound_colr) {
						log.fourCC("mColorParameterType", videoDescription->mColorParameterType);
						log.uint32("mPrimariesIndex", videoDescription->mPrimariesIndex);
						log.uint32("mTransferFunctionIndex", videoDescription->mTransferFunctionIndex);
						log.uint32("mMatrixIndex", videoDescription->mMatrixIndex);
					}
					
					if (videoDescription->mAtomFound_fiel) {
						log.uint32("mFieldCount", videoDescription->mFieldCount);
						log.uint32("mFieldOrdering", videoDescription->mFieldOrdering);
					}
					
					if (videoDescription->mAtomFound_pasp) {
						log.uint32("mHSpacing", videoDescription->mHSpacing);
						log.uint32("mVSpacing", videoDescription->mVSpacing);
					}
					
					if (videoDescription->mAtomFound_clap) {
						log.int32("mApertureWidthN", videoDescription->mApertureWidthN);
						log.int32("mApertureWidthD", videoDescription->mApertureWidthD);
						log.int32("mApertureHeightN", videoDescription->mApertureHeightN);
						log.int32("mApertureHeightD", videoDescription->mApertureHeightD);
						log.int32("mHorizOffN", videoDescription->mHorizOffN);
						log.int32("mHorizOffD", videoDescription->mHorizOffD);
						log.int32("mVertOffN", videoDescription->mVertOffN);
						log.int32("mVertOffD", videoDescription->mVertOffD);
					}
				}
				else if (mComponentSubType == 'soun') {

					GrQTMovieSoundSampleDescription *soundDescription = (GrQTMovieSoundSampleDescription *)description;
					
					log.uint32("mVersion", soundDescription->mVersion);
					log.uint32("mRevisionLevel", soundDescription->mRevisionLevel);
					log.fourCC("mVendor", soundDescription->mVendor);
					
					if (soundDescription->mVersion < 2) {
						log.uint32("mNumberOfChannels", soundDescription->mNumberOfChannels);
						log.uint32("mSampleSize", soundDescription->mSampleSize);
						log.int32("mCompressionID", soundDescription->mCompressionID);
						log.uint32("mPacketSize", soundDescription->mPacketSize);
						log.real64("mSampleRate", soundDescription->mSampleRate);
						
						if (soundDescription->mVersion == 1) {
							log.uint32("mSamplesPerPacket", soundDescription->mSamplesPerPacket);
							log.uint32("mBytesPerPacket", soundDescription->mBytesPerPacket);
							log.uint32("mBytesPerFrame", soundDescription->mBytesPerFrame);
							log.uint32("mBytesPerSample", soundDescription->mBytesPerSample);
						}
					}
					if (soundDescription->mVersion == 2) {
						GrQTMovieSoundSampleDescription2 *soundDescription = (GrQTMovieSoundSampleDescription2 *)description;
						
						log.uint32("mAlways3", soundDescription->mAlways3);
						log.uint32("mAlways16", soundDescription->mAlways16);
						log.int32("mAlwaysMinus2", soundDescription->mAlwaysMinus2);
						log.uint32("mAlways0", soundDescription->mAlways0);
						log.uint32("mAlways65536", soundDescription->mAlways65536);

						log.uint32("mSizeOfStructOnly", soundDescription->mSizeOfStructOnly);
						log.real64("mAudioSampleRate", soundDescription->mAudioSampleRate);
						log.uint32("mNumAudioChannels", soundDescription->mNumAudioChannels);
						log.uint32("mAlways7F000000", soundDescription->mAlways7F000000);

						log.uint32("mConstBitsPerChannel", soundDescription->mConstBitsPerChannel);
						log.uint32("mFormatSpecificFlags", soundDescription->mFormatSpecificFlags);
						log.uint32("mConstBytesPerAudioPacket", soundDescription->mConstBytesPerAudioPacket);
						log.uint32("mConstLPCMFramesPerAudioPacket", soundDescription->mConstLPCMFramesPerAudioPacket);
					}
					else if (soundDescription->mVersion > 2) {
						log.uint32("WANRING: Unsupported version", soundDescription->mVersion);
					}
				}
				else if (mComponentSubType == 'tmcd') {
					GrQTMovieTimecodeSampleDescription *timecodeDescription = (GrQTMovieTimecodeSampleDescription *)description;
					
					log.int32("mConstBytesPerAudioPacket", timecodeDescription->mFlags);
					log.uint32("mTimeScale", timecodeDescription->mTimeScale);
					log.uint32("mFrameDuration", timecodeDescription->mFrameDuration);
					log.uint32("mNumberOfFrames", timecodeDescription->mNumberOfFrames);
				}
			}
		}
	}
}
*/



GrQTMovieGeneralSampleDescription *GrQTMovieAtom_stsd::getGeneralSampleDescriptionPtr(u32_t index) const noexcept {

	switch (mComponentSubType) {
		case 'vide': return (GrQTMovieGeneralSampleDescription *)getVideoSampleDescriptionPtr(index);
		case 'soun': return (GrQTMovieGeneralSampleDescription *)getSoundSampleDescriptionPtr(index);
		case 'tmcd': return (GrQTMovieGeneralSampleDescription *)getTimecodeSampleDescriptionPtr(index);
	}
	
	return nullptr;
}



GrQTMovieVideoSampleDescription *GrQTMovieAtom_stsd::getVideoSampleDescriptionPtr(u32_t index) const noexcept {

	if (index >= mNumberOfEntries || !mDescriptionData)
		return nullptr;
	
	return (GrQTMovieVideoSampleDescription *)((size_t)mDescriptionData + (mDescriptionEntrySize * index));
}



GrQTMovieSoundSampleDescription *GrQTMovieAtom_stsd::getSoundSampleDescriptionPtr(u32_t index) const noexcept {

	if (index >= mNumberOfEntries || !mDescriptionData)
		return nullptr;
	
	return (GrQTMovieSoundSampleDescription *)((size_t)mDescriptionData + (mDescriptionEntrySize * index));
}



GrQTMovieTimecodeSampleDescription *GrQTMovieAtom_stsd::getTimecodeSampleDescriptionPtr(u32_t index) const noexcept {

	if (index >= mNumberOfEntries || !mDescriptionData)
		return nullptr;
	
	return (GrQTMovieTimecodeSampleDescription *)((size_t)mDescriptionData + (mDescriptionEntrySize * index));
}



/*
 *	GrQTMovieAtom_stts
 *
 ********************************************************************************/


GrQTMovieAtom_stts::GrQTMovieAtom_stts(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'stts', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mItems = nullptr;
	
	mTotalSampleCount = 0;
	mSampleDuration = 0;
	bool differentSampleDurations = false;
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mItems = (GrQTMovieTimeToSampleItem *)malloc(sizeof(GrQTMovieTimeToSampleItem) * mNumberOfEntries);
			if (!mItems)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				GrQTMovieTimeToSampleItem *item = &mItems[i];
				item->mSampleCount = movieFile->readUInt32();
				item->mSampleDuration = movieFile->readUInt32();

				// Detect different durations
				if (mSampleDuration == 0)
					mSampleDuration = item->mSampleDuration;
				else if (item->mSampleDuration != mSampleDuration) {
					differentSampleDurations = true;
				}
				
				mTotalSampleCount += item->mSampleCount;
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (differentSampleDurations)
		mSampleDuration = 0;

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_stts::GrQTMovieAtom_stts()");
}



GrQTMovieAtom_stts::~GrQTMovieAtom_stts() {
	free(mItems);
}



/* TODO:
void GrQTMovieAtom_stts::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_stts - Time-to-Sample Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mItems && mNumberOfEntries > 0) {

		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {
			
			char buffer[200];
			sprintf(buffer, "%d: sampleCount: %d, sampleDuration: %d", i, mItems[i].mSampleCount, mItems[i].mSampleDuration);
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_stsc
 *
 ********************************************************************************/


GrQTMovieAtom_stsc::GrQTMovieAtom_stsc(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'stsc', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mItems = nullptr;
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mItems = (GrQTMovieSamplesToChunkItem *)malloc(sizeof(GrQTMovieSamplesToChunkItem) * mNumberOfEntries);
			if (!mItems)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				GrQTMovieSamplesToChunkItem *item = &mItems[i];
				item->mFirstChunk = movieFile->readUInt32();
				item->mSamplesPerChunk = movieFile->readUInt32();
				item->mSampleDescriptionID = movieFile->readUInt32();
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_stsc::GrQTMovieAtom_stsc()");
}



GrQTMovieAtom_stsc::~GrQTMovieAtom_stsc() {
	free(mItems);
}



/* TODO:
void GrQTMovieAtom_stsc::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_stsc - Sample-to-Chunk Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mItems && mNumberOfEntries > 0) {

		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {
			
			char buffer[200];
			sprintf(buffer, "%d: firstChunk: %d, samplesPerChunk: %d, sampleDescriptionID: %d",
					i, mItems[i].mFirstChunk, mItems[i].mSamplesPerChunk, mItems[i].mSampleDescriptionID);
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_stsz
 *
 ********************************************************************************/


GrQTMovieAtom_stsz::GrQTMovieAtom_stsz(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'stsz', atomSize, atomFilePos) {
	
	mSampleSize = 0;
	mNumberOfEntries = 0;
	mSampleSizeTable = nullptr;
	
	mTotalSampleSize = 0;

	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mSampleSize = movieFile->readUInt32();
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mSampleSize == 0) {

			// Different sizes
			
			if (mNumberOfEntries > 0) {
				mSampleSizeTable = (u32_t *)malloc(sizeof(u32_t) * mNumberOfEntries);
				if (!mSampleSizeTable)
					GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
				
				for (u32_t i = 0; i < mNumberOfEntries; i++) {
					mSampleSizeTable[i] = movieFile->readUInt32();
					mTotalSampleSize += mSampleSizeTable[i];
				}
			}
		}
		else
			mTotalSampleSize = (u64_t)mNumberOfEntries * (u64_t)mSampleSize;
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_stsz::GrQTMovieAtom_stsz()");
}



GrQTMovieAtom_stsz::~GrQTMovieAtom_stsz() {
	free(mSampleSizeTable);
}



/* TODO:
void GrQTMovieAtom_stsz::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_stsz - Sample Size Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mSampleSize", mSampleSize);
	log.uint32("mNumberOfEntries", mNumberOfEntries);

	if (mSampleSizeTable && mNumberOfEntries > 0) {
	
		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {
			
			char buffer[200];
			sprintf(buffer, "%d: sampleSize: %d\n", i, mSampleSizeTable[i]);
			log.str(buffer);
		}
	}

	log.left();

	log.size("mTotalSampleSize", mTotalSampleSize);
}
*/



/*
 *	GrQTMovieAtom_stco
 *
 ********************************************************************************/


GrQTMovieAtom_stco::GrQTMovieAtom_stco(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'stco', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mChunkOffsetTable = nullptr;
	
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mChunkOffsetTable = (u64_t *)malloc(sizeof(u64_t) * mNumberOfEntries);
			if (!mChunkOffsetTable)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				u32_t chunkOffset = movieFile->readUInt32();
				mChunkOffsetTable[i] = chunkOffset;
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_stco::GrQTMovieAtom_stco()");
}



GrQTMovieAtom_stco::~GrQTMovieAtom_stco() {
	free(mChunkOffsetTable);
}



/* TODO:
void GrQTMovieAtom_stco::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_stco - Chunk Offset Atom - 32 bit", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mChunkOffsetTable && mNumberOfEntries > 0) {

		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {
			
			char buffer[200];
			sprintf(buffer, "%d: chunkOffset: %llu\n", i, mChunkOffsetTable[i]);
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_co64
 *
 ********************************************************************************/


GrQTMovieAtom_co64::GrQTMovieAtom_co64(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'co64', atomSize, atomFilePos) {
	
	mNumberOfEntries = 0;
	mChunkOffsetTable = nullptr;
	
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mNumberOfEntries = movieFile->readUInt32();
		
		if (mNumberOfEntries > 0) {
			mChunkOffsetTable = (u64_t *)malloc(sizeof(u64_t) * mNumberOfEntries);
			if (!mChunkOffsetTable)
				GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
			for (u32_t i = 0; i < mNumberOfEntries; i++) {
				mChunkOffsetTable[i] = movieFile->readUInt64();
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_co64::GrQTMovieAtom_co64()");
}



GrQTMovieAtom_co64::~GrQTMovieAtom_co64() {
	free(mChunkOffsetTable);
}



/* TODO:
void GrQTMovieAtom_co64::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_sco64 - Chunk Offset Atom - 64 bit", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.uint32("mNumberOfEntries", mNumberOfEntries);
	if (mChunkOffsetTable && mNumberOfEntries > 0) {

		log.right();
		for (u32_t i = 0; i < mNumberOfEntries; i++) {
			
			char buffer[200];
			sprintf(buffer, "%d: chunkOffset: %llu\n", i, mChunkOffsetTable[i]);
			log.str(buffer);
		}
	}
}
*/



/*
 *	GrQTMovieAtom_smhd
 *
 ********************************************************************************/


GrQTMovieAtom_smhd::GrQTMovieAtom_smhd(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'smhd', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mBalance = movieFile->readFixPoint8_8();
		mReserved = movieFile->readUInt16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_smhd::GrQTMovieAtom_smhd()");
}



GrQTMovieAtom_smhd::~GrQTMovieAtom_smhd() {}



/* TODO:
void GrQTMovieAtom_smhd::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_smhd - Sound Media Information Header Atom", indent, stream);
	
	GrLog log(stream, indent + 1);
	
	log.real32("mBalance", mBalance);
}
*/



/*
 *	GrQTMovieAtom_gmin
 *
 ********************************************************************************/


GrQTMovieAtom_gmin::GrQTMovieAtom_gmin(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieFullAtom(parentAtom, 'gmin', atomSize, atomFilePos) {

	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mGraphicsMode = movieFile->readUInt16();
		mOpColor[0] = movieFile->readUInt16();
		mOpColor[1] = movieFile->readUInt16();
		mOpColor[2] = movieFile->readUInt16();
		mBalance = movieFile->readFixPoint8_8();
		mReserved = movieFile->readUInt16();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_gmin::GrQTMovieAtom_gmin()");
}



GrQTMovieAtom_gmin::~GrQTMovieAtom_gmin() {}



/* TODO:
void GrQTMovieAtom_gmin::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieFullAtom::writeLog(name ? name : "GrQTMovieAtom_gmin - Base Media Info Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.uint32("mGraphicsMode", mGraphicsMode);
	log.uint32("mOpColor[0]", mOpColor[0]);
	log.uint32("mOpColor[1]", mOpColor[1]);
	log.uint32("mOpColor[2]", mOpColor[2]);
	log.real32("mBalance", mBalance);
}
*/



/*
 *	GrQTMovieAtom_udta
 *
 ********************************************************************************/


GrQTMovieAtom_udta::GrQTMovieAtom_udta(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieAtom(parentAtom, 'udta', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();

		u64_t rest = mSize - (4 + 4);
		
		while (rest > 8) {
			
			u32_t userAtomSizeUInt32;
			u64_t userAtomSize;
			u64_t userAtomDataSize;
			fourcc_t userAtomType;
			
			userAtomSizeUInt32 = movieFile->readUInt32();
			userAtomType = movieFile->readFourCC();
			rest -= 8;
			
			if (userAtomSizeUInt32 == 1) {
				userAtomSize = movieFile->readUInt64();
				rest -= 8;
				userAtomDataSize = userAtomSize - 16;
			}
			else if (userAtomSizeUInt32 < 8)
				GR_THROW(Gr::ERR_FATAL);	// TODO:!!!!!
			else {
				userAtomSize = userAtomSizeUInt32;
				userAtomDataSize = userAtomSize - 8;
			}

			char buffer[5];
			Gr::fourCCToStr(userAtomType, buffer);
			printf(".... udta: size: %llu, type: %s\n", userAtomSize, buffer);
			
			movieFile->skip(userAtomDataSize);
			rest -= userAtomDataSize;
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_udta::GrQTMovieAtom_udta()");
}



GrQTMovieAtom_udta::~GrQTMovieAtom_udta() {}



/* TODO:
void GrQTMovieAtom_udta::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieAtom::writeLog(name ? name : "GrQTMovieAtom_udta - User Data Atom", indent, stream);
	
	indent++;
	
}
*/



/*
 *	GrQTMovieAtom_load
 *
 ********************************************************************************/


GrQTMovieAtom_load::GrQTMovieAtom_load(GrQTMovieAtom *parentAtom, u64_t atomSize, u64_t atomFilePos) : GrQTMovieAtom(parentAtom, 'load', atomSize, atomFilePos) {
	
	gr_err_t errCode = Gr::ERR_NONE;

	try {
		GrMovieFile *movieFile = getMovieFile();
		
		mPreloadStartTime = movieFile->readUInt32();
		mPreloadDuration = movieFile->readUInt32();
		mPreloadFlags = movieFile->readUInt32();
		mDefaultHints = movieFile->readUInt32();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	if (errCode)
		mDecoder->addError(errCode, "GrQTMovieAtom_load::GrQTMovieAtom_load()");
}



GrQTMovieAtom_load::~GrQTMovieAtom_load() {}



/* TODO:
void GrQTMovieAtom_load::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrQTMovieAtom::writeLog(name ? name : "GrQTMovieAtom_load - Track Load Settings Atom", indent, stream);
	
	GrLog log(stream, indent + 1);

	log.uint32("mPreloadStartTime", mPreloadStartTime);
	log.uint32("mPreloadDuration", mPreloadDuration);
	log.uint32("mPreloadFlags", mPreloadFlags);
	log.uint32("mDefaultHints", mDefaultHints);
}
*/

