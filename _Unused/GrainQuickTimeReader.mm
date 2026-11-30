//
//  GrainQuickTimeReader.mm
//  GrainLib
//
//  Created by Roald Christesen on 27.06.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

// TODO: ...
// 'meta'
// 'tref'

#include "GrainQuickTimeReader.h"

#include "GrainLog.h"
#include "GrainQuickTime.h"
#include "GrainPixelImage.h"



/*
 *	GrainQuickTimeAtom
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom


GrainQuickTimeAtom::GrainQuickTimeAtom(GrainQuickTimeReader *reader)
{
	this->reader = reader;
	file = reader != nullptr ? reader->getMovieFile() : nullptr;
	parentAtom = nullptr;
	
	depth = 0;
	full = false;
	container = false;
	
	filePos = 0;		// Unknown
	size = 0;		// Unknown
	type = 0;		// Unknown
	strcpy(typeStr, "");
}



GrainQuickTimeAtom::GrainQuickTimeAtom(GrainQuickTimeAtom *parentAtom)
{
	reader = parentAtom != nullptr ? parentAtom->reader : nullptr;
	file = reader != nullptr ? reader->getMovieFile() : nullptr;
	this->parentAtom = parentAtom;
	
	depth = parentAtom != nullptr ? parentAtom->depth + 1 : 0;
	full = false;
	container = false;
	
	filePos = 0;	// Unknown
	size = 0;		// Unknown
	type = 0;		// Unknown
	strcpy(typeStr, "");
}



GrainQuickTimeAtom::GrainQuickTimeAtom(GrainQuickTimeAtom *parentAtom, fourcc_t atomType, uint64_t atomFilePos, uint64_t atomSize)
{
	reader = parentAtom != nullptr ? parentAtom->reader : nullptr;
	file = reader != nullptr ? reader->getMovieFile() : nullptr;
	this->parentAtom = parentAtom;
	
	depth = parentAtom != nullptr ? parentAtom->depth + 1 : 0;
	full = false;
	container = false;
	
	filePos = atomFilePos;
	size = atomSize;
	type = atomType;
	Grain::getFourCCString(atomType, typeStr);
}



GrainQuickTimeAtom::~GrainQuickTimeAtom()
{
	// Delete all children

	GrainQuickTimeAtom *childAtom = (GrainQuickTimeAtom *)childAtomsChain.getFirstElement();
	while (childAtom)
	{
		GrainQuickTimeAtom *nextChildAtom = childAtom->getNext();
		childAtomsChain.removeElement(childAtom);
		delete childAtom;
		childAtom = nextChildAtom;
	}
}


GrainQuickTimeAtom *GrainQuickTimeAtom::addChildAtom(fourcc_t atomType, uint64_t atomFilePos, uint64_t atomSize)
{
	void *newChildAtom = nullptr;
	
	switch (atomType)
	{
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
			newChildAtom = new GrainQuickTimeAtom(this, atomType, atomFilePos, atomSize);
			break;

		case 'ftyp': newChildAtom = new GrainQuickTimeAtom_ftyp(this, atomFilePos, atomSize); break;
		case 'mvhd': newChildAtom = new GrainQuickTimeAtom_mvhd(this, atomFilePos, atomSize); break;
		case 'tkhd': newChildAtom = new GrainQuickTimeAtom_tkhd(this, atomFilePos, atomSize); break;
		case 'clef': newChildAtom = new GrainQuickTimeAtom_clef(this, atomFilePos, atomSize); break;
		case 'prof': newChildAtom = new GrainQuickTimeAtom_prof(this, atomFilePos, atomSize); break;
		case 'enof': newChildAtom = new GrainQuickTimeAtom_enof(this, atomFilePos, atomSize); break;
		case 'elst': newChildAtom = new GrainQuickTimeAtom_elst(this, atomFilePos, atomSize); break;
		case 'mdhd': newChildAtom = new GrainQuickTimeAtom_mdhd(this, atomFilePos, atomSize); break;
		case 'hdlr': newChildAtom = new GrainQuickTimeAtom_hdlr(this, atomFilePos, atomSize); break;
		case 'vmhd': newChildAtom = new GrainQuickTimeAtom_vmhd(this, atomFilePos, atomSize); break;
		case 'dref': newChildAtom = new GrainQuickTimeAtom_dref(this, atomFilePos, atomSize); break;
		case 'stsd': newChildAtom = new GrainQuickTimeAtom_stsd(this, atomFilePos, atomSize); break;
		case 'stts': newChildAtom = new GrainQuickTimeAtom_stts(this, atomFilePos, atomSize); break;
		case 'stsc': newChildAtom = new GrainQuickTimeAtom_stsc(this, atomFilePos, atomSize); break;
		case 'stsz': newChildAtom = new GrainQuickTimeAtom_stsz(this, atomFilePos, atomSize); break;
		case 'stco': newChildAtom = new GrainQuickTimeAtom_stco(this, atomFilePos, atomSize); break;
		case 'co64': newChildAtom = new GrainQuickTimeAtom_co64(this, atomFilePos, atomSize); break;
		case 'smhd': newChildAtom = new GrainQuickTimeAtom_smhd(this, atomFilePos, atomSize); break;
		case 'gmin': newChildAtom = new GrainQuickTimeAtom_gmin(this, atomFilePos, atomSize); break;
		case 'udta': newChildAtom = new GrainQuickTimeAtom_udta(this, atomFilePos, atomSize); break;
		case 'load': newChildAtom = new GrainQuickTimeAtom_load(this, atomFilePos, atomSize); break;

		default:
			break;
	}

	if (newChildAtom != nullptr)
		childAtomsChain.addElement((GrainQuickTimeAtom *)newChildAtom);
	
	return (GrainQuickTimeAtom *)newChildAtom;
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getFirstChildAtom()
{
	return (GrainQuickTimeAtom *)childAtomsChain.getFirstElement();
}



bool GrainQuickTimeAtom::isParentAtomOfType(fourcc_t atomType)
{
	return parentAtom->type == atomType;
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getParentAtom()
{
	return parentAtom;
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getAncestorAtomByType(fourcc_t atomType)
{
	GrainQuickTimeAtom *ancestorAtom = parentAtom;
	while (ancestorAtom != nullptr)
	{
		if (ancestorAtom->type == atomType)
			return ancestorAtom;
		
		ancestorAtom = ancestorAtom->parentAtom;
	}
	
	return nullptr;
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getChildAtomByType(fourcc_t atomType)
{
	GrainQuickTimeAtom *childAtom = (GrainQuickTimeAtom *)childAtomsChain.getFirstElement();
	while (childAtom != nullptr)
	{
		if (childAtom->type == atomType)
			return childAtom;
		
		childAtom = childAtom->getNext();
	}
	
	return nullptr;
}




GrainQuickTimeAtom *GrainQuickTimeAtom::getDescendantAtomByTypePath(const char *atomTypePath)
{
	if (atomTypePath == nullptr)
		return nullptr;
	
	size_t length = strlen(atomTypePath);
	if ((length + 1) % 5)		// Check valid atomTypeChain length, can be 4, 9, 14, 19, 24 ....
		return nullptr;
	if (length < 4)
		return nullptr;

	int32_t n = (int32_t)(length + 1) / 5;	// Number of atom types
	
	GrainQuickTimeAtom *currentAtom = this;

	char *s = (char *)atomTypePath;
	for (int32_t i = 0; i < n; i++)
	{
		fourcc_t atomType = Grain::strToFourCC(s);
		currentAtom = currentAtom->getChildAtomByType(atomType);
		if (currentAtom == nullptr)
			return nullptr;
		
//		printf("%s found\n", currentAtom->typeStr);
		
		s += 5;
	}
	
	return currentAtom;
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getChildOfAncestorAtomByType(fourcc_t childAtomType, fourcc_t ancestorAtomType)
{
	GrainQuickTimeAtom *ancestorAtom = getAncestorAtomByType(ancestorAtomType);
	if (ancestorAtom == nullptr)
		return nullptr;

	return ancestorAtom->getChildAtomByType(childAtomType);
}



GrainQuickTimeAtom *GrainQuickTimeAtom::getPrev() { return (GrainQuickTimeAtom *)GrainChainElement::getPrev(); }
GrainQuickTimeAtom *GrainQuickTimeAtom::getNext() { return (GrainQuickTimeAtom *)GrainChainElement::getNext(); }



void GrainQuickTimeAtom::deepPrint()	// TODO: ....
{
	for (int32_t i = 0; i < depth; i++)
		printf("  ");
	print();

	GrainQuickTimeAtom *atom = (GrainQuickTimeAtom *)childAtomsChain.getFirstElement();
	while (atom != nullptr)
	{
		atom->deepPrint();
		atom = atom->getNext();
	}
}



void GrainQuickTimeAtom::print()	// TODO: ....
{
	printf("%s (%llu bytes)", typeStr, size);
	if (childAtomsChain.getElementCount() > 1)
		printf("  - %d children", childAtomsChain.getElementCount());
	else if (childAtomsChain.getElementCount() == 1)
		printf("  - %d child", childAtomsChain.getElementCount());

	printSpecific();

	printf("\n");
}



void GrainQuickTimeAtom::printSpecific()
{
}




void GrainQuickTimeAtom::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom");
	indent++;
	
	writeLogSpec(indent, stream);
}



void GrainQuickTimeAtom::writeLogSpec(int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "type: %s, size: %llu, filePos: %llu\n", typeStr, size, filePos);
	GrainLog(stream, indent, "depth: %d, full: %d, container: %d\n", depth, full, container);
	
	if (parentAtom != nullptr)
	{
		if (parentAtom->type != 0)
		{
			GrainLog(stream, indent, "parentAtomType: %s\n", parentAtom->typeStr);
		}
	}

	GrainLog(stream, indent, "childAtomsCount: %d\n", childAtomsChain.getElementCount());
}



/*
 *	GrainQuickTimeFullAtom
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeFullAtom


GrainQuickTimeFullAtom::GrainQuickTimeFullAtom(GrainQuickTimeAtom *parentAtom)
	: GrainQuickTimeAtom(parentAtom)
{
	full = true;
	
	version = 0;

	flags[0] = 0;
	flags[1] = 0;
	flags[2] = 0;
}



GrainQuickTimeFullAtom::~GrainQuickTimeFullAtom() {}



void GrainQuickTimeFullAtom::readVersionAndFlags()
{
	uint8_t buffer[4];

	file->read(4, buffer);

	version = buffer[0];
	flags[0] = buffer[1];
	flags[1] = buffer[2];
	flags[2] = buffer[3];
}



void GrainQuickTimeFullAtom::writeLogSpec(int16_t indent, FILE *stream)
{
	GrainQuickTimeAtom::writeLogSpec(indent, stream);

	GrainLog(stream, indent, "version: %d\n", version);
	GrainLog(stream, indent, "flags: %d, %d, %d\n", flags[0], flags[1], flags[2]);
}




/*
 *	GrainQuickTimeAtom_ftyp
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_ftyp


GrainQuickTimeAtom_ftyp::GrainQuickTimeAtom_ftyp(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'ftyp';
	Grain::getFourCCString(type, typeStr);
	
	
	reader->clearErrCode();
	

	compatibleBrandsCount = 0;
	compatibleBrands = nullptr;

	try
	{
		file->readFourCC(&majorBrand);
		file->readUInt8Array(4, minorVersion);
	
		compatibleBrandsCount = (int32_t)(atomSize - 16) / (int32_t)sizeof(fourcc_t);
		if (compatibleBrandsCount > 1)
		{
			compatibleBrands = (fourcc_t *)malloc(sizeof(fourcc_t) * (size_t)compatibleBrandsCount);
			if (compatibleBrands == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;

			for (int32_t i = 0; i < compatibleBrandsCount; i++)
				file->readFourCC(&compatibleBrands[i]);
		}
	}
	catch (grain_err_t errCode) {
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_ftyp::~GrainQuickTimeAtom_ftyp()
{
	free(compatibleBrands);
}


void GrainQuickTimeAtom_ftyp::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_ftyp - File type compatibility");
	indent++;

	GrainQuickTimeAtom::writeLogSpec(indent, stream);
	
	GrainLogFourCC(stream, indent, "majorBrand", majorBrand);
	GrainLog(stream, indent, "minorVersion: %d %d %d %d\n", minorVersion[0], minorVersion[1], minorVersion[2], minorVersion[3]);
	GrainLog(stream, indent, "compatibleBrandsCount: %d\n", compatibleBrandsCount);
	if (compatibleBrandsCount > 0 && compatibleBrands != nullptr)
	{
		indent++;
		for (int32_t i = 0; i < compatibleBrandsCount; i++)
		{
			char fourccStr[GRAIN_FOURCC_STRING_LENGTH];
			Grain::getFourCCString(compatibleBrands[i], fourccStr);
			GrainLog(stream, indent, "%d: %s\n", i, fourccStr);
		}
	}
}



/*
 *	GrainQuickTimeAtom_mvhd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_mvhd


GrainQuickTimeAtom_mvhd::GrainQuickTimeAtom_mvhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'mvhd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();

	try
	{
		readVersionAndFlags();

		file->readUInt32(&creationTime);
		file->readUInt32(&modificationTime);
		file->readUInt32(&timeScale);
		file->readUInt32(&duration);
		file->readFixPoint16_16(&preferredRate);
		file->readFixPoint8_8(&preferredVolume);
		file->skip(10);	// Reserved
		file->skip(36);	// Matrix
		file->readUInt32(&previewTime);
		file->readUInt32(&previewDuration);
		file->readUInt32(&posterTime);
		file->readUInt32(&selectionTime);
		file->readUInt32(&selectionDuration);
		file->readUInt32(&currentTime);
		file->readUInt32(&nextTrackID);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_mvhd::~GrainQuickTimeAtom_mvhd() {}


void GrainQuickTimeAtom_mvhd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_mvhd - Movie Header");
	indent++;
	

	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);


	GrainLogQuickTimeTime(stream, indent, "creationTime", creationTime);
	GrainLogQuickTimeTime(stream, indent, "modificationTime", modificationTime);

	GrainLog(stream, indent, "timeScale: %d\n", timeScale);
	GrainLog(stream, indent, "duration: %d\n", duration);
	GrainLogFixPoint16_16(stream, indent, "preferredRate", preferredRate);
	GrainLogFixPoint8_8(stream, indent, "preferredVolume", preferredVolume);

	// TODO: Matrix
	
	GrainLog(stream, indent, "previewTime: %d\n", previewTime);
	GrainLog(stream, indent, "previewDuration: %d\n", previewDuration);
	GrainLog(stream, indent, "posterTime: %d\n", posterTime);
	GrainLog(stream, indent, "selectionTime: %d\n", selectionTime);
	GrainLog(stream, indent, "selectionDuration: %d\n", selectionDuration);
	GrainLog(stream, indent, "currentTime: %d\n", currentTime);
	GrainLog(stream, indent, "nextTrackID: %d\n", nextTrackID);
}



/*
 *	GrainQuickTimeAtom_tkhd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_tkhd


GrainQuickTimeAtom_tkhd::GrainQuickTimeAtom_tkhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'tkhd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	try
	{
		readVersionAndFlags();
		file->readUInt32(&creationTime);
		file->readUInt32(&modificationTime);
		file->readUInt32(&trackID);
		file->skip(4);	// Reserved
		file->readUInt32(&duration);
		file->skip(8);	// Reserved
		file->readUInt16(&layer);
		file->readUInt16(&alternateGroup);
		file->readFixPoint8_8(&volume);
		file->skip(2);	// Reserved
		file->skip(36);	// Matrix	// TODO: ....
		file->readFixPoint16_16(&trackWidth);
		file->readFixPoint16_16(&trackHeight);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_tkhd::~GrainQuickTimeAtom_tkhd() {}


void GrainQuickTimeAtom_tkhd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_tkhd - Track Header");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);

	GrainLogQuickTimeTime(stream, indent, "creationTime", creationTime);
	GrainLogQuickTimeTime(stream, indent, "modificationTime", modificationTime);

	GrainLog(stream, indent, "trackID: %d\n", trackID);
	GrainLog(stream, indent, "duration: %d\n", duration);
	GrainLog(stream, indent, "layer: %d\n", layer);
	GrainLog(stream, indent, "alternateGroup: %d\n", alternateGroup);
	GrainLogFixPoint8_8(stream, indent, "volume", volume);
	GrainLogFixPoint16_16(stream, indent, "trackWidth", trackWidth);
	GrainLogFixPoint16_16(stream, indent, "trackHeight", trackHeight);
}



/*
 *	GrainQuickTimeAtom_clef
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_clef


GrainQuickTimeAtom_clef::GrainQuickTimeAtom_clef(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'clef';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	try
	{
		readVersionAndFlags();
		file->readFixPoint16_16(&width);
		file->readFixPoint16_16(&height);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_clef::~GrainQuickTimeAtom_clef() {}


void GrainQuickTimeAtom_clef::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_clef");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLogFixPoint16_16(stream, indent, "width", width);
	GrainLogFixPoint16_16(stream, indent, "height", height);
}



/*
 *	GrainQuickTimeAtom_prof
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_prof


GrainQuickTimeAtom_prof::GrainQuickTimeAtom_prof(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'prof';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	try
	{
		readVersionAndFlags();
		file->readFixPoint16_16(&width);
		file->readFixPoint16_16(&height);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_prof::~GrainQuickTimeAtom_prof() {}


void GrainQuickTimeAtom_prof::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_prof - Track Production Aperture Dimensions");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLogFixPoint16_16(stream, indent, "width", width);
	GrainLogFixPoint16_16(stream, indent, "height", height);
}



/*
 *	GrainQuickTimeAtom_enof
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_enof


GrainQuickTimeAtom_enof::GrainQuickTimeAtom_enof(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'enof';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	try
	{
		readVersionAndFlags();
		file->readFixPoint16_16(&width);
		file->readFixPoint16_16(&height);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_enof::~GrainQuickTimeAtom_enof() {}


void GrainQuickTimeAtom_enof::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_enof - Track Encoded Pixels Dimensions");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLogFixPoint16_16(stream, indent, "width", width);
	GrainLogFixPoint16_16(stream, indent, "height", height);
}



/*
 *	GrainQuickTimeAtom_elst
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_elst


GrainQuickTimeAtom_elst::GrainQuickTimeAtom_elst(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'elst';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	items = nullptr;
	
	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);

		if (numberOfEntries > 0)
		{
			items = (GrainQuickTimeEditListItem *)malloc(sizeof(GrainQuickTimeEditListItem) * numberOfEntries);
			if (items == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_elst::~GrainQuickTimeAtom_elst()
{
	free(items);
}



void GrainQuickTimeAtom_elst::printSpecific()
{
	printf("  %d %s", numberOfEntries, numberOfEntries == 1 ? "edit" : "edits");
}


void GrainQuickTimeAtom_elst::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_elst - Edit List");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	if (items != nullptr && numberOfEntries > 0)
	{
		indent++;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
//			GrainLog(stream, indent, "%d: trackDuration: %d, mediaTime: %d, mediaRate: %d.%d\n", i, items[i].trackDuration, items[i].mediaTime, items[i].mediaRate.integer, items[i].mediaRate.fraction);
		}
	}
}



/*
 *	GrainQuickTimeAtom_mdhd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_mdhd


GrainQuickTimeAtom_mdhd::GrainQuickTimeAtom_mdhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'mdhd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	try
	{
		readVersionAndFlags();
		file->readUInt32(&creationTime);
		file->readUInt32(&modificationTime);
		file->readUInt32(&timeScale);
		file->readUInt32(&duration);
		file->readUInt16(&language);
		file->readUInt16(&quality);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_mdhd::~GrainQuickTimeAtom_mdhd() {}


void GrainQuickTimeAtom_mdhd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_mdhd - Media Header");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLogQuickTimeTime(stream, indent, "creationTime", creationTime);
	GrainLogQuickTimeTime(stream, indent, "modificationTime", modificationTime);

	GrainLog(stream, indent, "timeScale: %d\n", timeScale);
	GrainLog(stream, indent, "duration: %d\n", duration);
	GrainLog(stream, indent, "language: %d\n", language);
	GrainLog(stream, indent, "quality: %d\n", quality);
}



/*
 *	GrainQuickTimeAtom_hdlr
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_hdlr


GrainQuickTimeAtom_hdlr::GrainQuickTimeAtom_hdlr(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'hdlr';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	componentName = nullptr;

	try
	{
		readVersionAndFlags();
		file->readFourCC(&componentType);
		file->readFourCC(&componentSubType);
		file->readFourCC(&componentManufacturer);
		file->readUInt32(&componentFlags);
		file->readUInt32(&componentFlagsMask);

		uint8_t componentNameLength;
		file->readUInt8(&componentNameLength);

		if (componentNameLength > 0)
		{
			componentName = (char *)malloc(componentNameLength + 1);
			if (componentName == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
	
			file->readStr(componentNameLength, componentName);
			componentName[componentNameLength] = 0;	// EOS
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_hdlr::~GrainQuickTimeAtom_hdlr()
{
	free(componentName);
}



void GrainQuickTimeAtom_hdlr::printSpecific()
{
	char fourccStr[GRAIN_FOURCC_STRING_LENGTH];

	Grain::getFourCCString(componentType, fourccStr);
	printf("  [%s", fourccStr);
	Grain::getFourCCString(componentSubType, fourccStr);
	printf("/%s", fourccStr);
	printf(" - %s]", componentName);
}



void GrainQuickTimeAtom_hdlr::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_hdlr - Handler Reference");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);

	GrainLogFourCC(stream, indent, "componentType", componentType);
	GrainLogFourCC(stream, indent, "componentSubType", componentSubType);
	GrainLogFourCC(stream, indent, "componentManufacturer", componentManufacturer);
	GrainLog(stream, indent, "componentFlags: %d\n", componentFlags);
	GrainLog(stream, indent, "componentFlagsMask: %d\n", componentFlagsMask);
	GrainLog(stream, indent, "componentName: %s\n", componentName);
}



/*
 *	GrainQuickTimeAtom_vmhd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_vmhd


GrainQuickTimeAtom_vmhd::GrainQuickTimeAtom_vmhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'vmhd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	try
	{
		readVersionAndFlags();
		file->readUInt16(&graphicsMode);
		file->readUInt16(&opColor[0]);
		file->readUInt16(&opColor[1]);
		file->readUInt16(&opColor[2]);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_vmhd::~GrainQuickTimeAtom_vmhd() {}



void GrainQuickTimeAtom_vmhd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_vmhd - Video Media Information");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);

	GrainLog(stream, indent, "graphicsMode: %d\n", graphicsMode);
	GrainLog(stream, indent, "opColor: %d, %d, %d\n", opColor[0], opColor[1], opColor[2]);
}



/*
 *	GrainQuickTimeAtom_dref
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_dref


GrainQuickTimeAtom_dref::GrainQuickTimeAtom_dref(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'dref';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	items = nullptr;

	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);
		
		if (numberOfEntries > 0)
		{
			items = (GrainQuickTimeDataReferenceItem *)malloc(sizeof(GrainQuickTimeDataReferenceItem) * numberOfEntries);
			if (items == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;

			for (uint32_t i = 0; i < numberOfEntries; i++)
				items[i].data = nullptr;

			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				file->readUInt32(&items[i].size);
				file->readFourCC(&items[i].type);
				reader->readVersionAndFlags(&version, flags);
			
				if (items[i].size > 12)
				{
					uint32_t dataSize = items[i].size - 12;
					items[i].data = (uint8_t *)malloc(dataSize);
					if (items[i].data == nullptr)
						throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
				}
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_dref::~GrainQuickTimeAtom_dref()
{
	if (items != nullptr)
	{
		for (uint32_t i = 0; i < numberOfEntries; i++)
			free(items[i].data);
	}
	
	free(items);
}



void GrainQuickTimeAtom_dref::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_dref - Data Reference");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (numberOfEntries > 0 && items != nullptr)
	{
		indent++;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			char fourccStr[GRAIN_FOURCC_STRING_LENGTH];
			Grain::getFourCCString(items[i].type, fourccStr);
			GrainLog(stream, indent, "type: %s, size: %d, version: %d, flags: %d, %d, %d\n", fourccStr, items[i].size, items[i].version, items[i].flags[0], items[i].flags[1], items[i].flags[2]);
		}
	}
}



/*
 *	GrainQuickTimeAtom_stsd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_stsd


GrainQuickTimeAtom_stsd::GrainQuickTimeAtom_stsd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'stsd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	descriptionEntrySize = 0;	// Undefined
	descriptionData = nullptr;		// Not allocated

	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);
		
		
		// Go back to the 'hdlr' atom to get the componentSubType

		GrainQuickTimeAtom_hdlr *hdlrAtom = (GrainQuickTimeAtom_hdlr *)getChildOfAncestorAtomByType('hdlr', 'mdia');
		if (hdlrAtom == nullptr)
			throw (grain_err_t)Grain::ERR_SPECIFIC;

		
		componentSubType = hdlrAtom->componentSubType;

		if (numberOfEntries > 0)
		{
			if (componentSubType == 'vide')
			{
				// Video Sample Description
			
				descriptionEntrySize = sizeof(GrainQuickTimeVideoSampleDescription);
				descriptionData = malloc(descriptionEntrySize * numberOfEntries);
				if (descriptionData == nullptr)
					throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			}
			else if (componentSubType == 'soun')
			{
				// Sound Sample Description

				// Important: Allocate memory for the largest possible description
				descriptionEntrySize = (uint32_t)MAX(sizeof(GrainQuickTimeSoundSampleDescription),
													 sizeof(GrainQuickTimeSoundSampleDescription2));
				descriptionData = malloc(descriptionEntrySize * numberOfEntries);
				if (descriptionData == nullptr)
					throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			}
			else if (componentSubType == 'tmcd')
			{
				// Timecode Sample Description
				
				descriptionEntrySize = sizeof(GrainQuickTimeTimecodeSampleDescription);
				descriptionData = malloc(descriptionEntrySize * numberOfEntries);
				if (descriptionData == nullptr)
					throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			}
			else
			{
				// TODO: ....
				GrainLogFourCC(stdout, 0, "Exit - Error componentSubType", componentSubType);
				exit(-1);
				// TODO: warning

				descriptionEntrySize = sizeof(GrainQuickTimeGeneralSampleDescription);
				descriptionData = malloc(descriptionEntrySize * numberOfEntries);
				if (descriptionData == nullptr)
					throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			}
		
			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				GrainQuickTimeGeneralSampleDescription *description = getGeneralSampleDescriptionPtr(i);

				file->readUInt32(&description->descriptionSize);
				file->readFourCC(&description->dataFormat);
				file->skip(6);
				file->readUInt16(&description->dataReferenceIndex);

				if (componentSubType == 'vide')
				{
					GrainQuickTimeVideoSampleDescription *videoDescription = (GrainQuickTimeVideoSampleDescription *)description;

					videoDescription->gamaAtomFound = false;
					videoDescription->fielAtomFound = false;
					videoDescription->mjqtAtomFound = false;
					videoDescription->mjhtAtomFound = false;
					videoDescription->esdsAtomFound = false;
					videoDescription->avcCAtomFound = false;
					videoDescription->paspAtomFound = false;
					videoDescription->colrAtomFound = false;
					videoDescription->clapAtomFound = false;

					file->readUInt16(&videoDescription->version);
					file->readUInt16(&videoDescription->revisionLevel);
					file->readFourCC(&videoDescription->vendor);
					file->readUInt32(&videoDescription->temporalQuality);
					file->readUInt32(&videoDescription->spatialQuality);
					file->readUInt16(&videoDescription->width);
					file->readUInt16(&videoDescription->height);
					file->readFixPoint16_16(&videoDescription->horizontalResolution);
					file->readFixPoint16_16(&videoDescription->verticalResolution);
					file->readUInt32(&videoDescription->dataSize);
					file->readUInt16(&videoDescription->frameCount);
					
					file->skip(32);	// Compressor name // TODO: ...
					
					file->readUInt16(&videoDescription->depth);
					file->readInt16(&videoDescription->colorTableID);
					
					if (videoDescription->colorTableID == 0)		// Color table is following
					{
						NSBeep();	// TODO: ...
					}
					
	//				uint64_t currentFilePos = reader->getFilePos();
					uint64_t rest =  description->descriptionSize - 86;
					// 86 is the length of the description without a color table and without extensions
					
					// Video Sample Description Extensions

					while (rest > 8)
					{
						uint32_t extAtomSize;
						fourcc_t extAtomType;

						file->readUInt32(&extAtomSize);
						rest -= 4;
						file->readFourCC(&extAtomType);
						rest -= 4;

						
						// TODO: if (extAtomSize == 0 || extAtomSize == 1)
						
						GrainLogInt32(stderr, 0, "atomSize", extAtomSize);
						GrainLogInt32(stderr, 0, "atomType", extAtomType);
						GrainLogFourCC(stderr, 0, "atomType", extAtomType);

						switch (extAtomType)
						{
							case 'gama':
								videoDescription->gamaAtomFound = true;
								file->readFixPoint16_16(&videoDescription->gamma);
								rest -= 4;
								break;

							case 'colr':
								videoDescription->colrAtomFound = true;
								file->readFourCC(&videoDescription->colorParameterType);
								file->readUInt16(&videoDescription->primariesIndex);
								file->readUInt16(&videoDescription->transferFunctionIndex);
								file->readUInt16(&videoDescription->matrixIndex);
								rest -= (4 + 2 + 2 + 2);
								break;
								
							case 'fiel':
								videoDescription->fielAtomFound = true;
								file->readUInt8(&videoDescription->fieldCount);
								file->readUInt8(&videoDescription->fieldOrdering);
								rest -= (1 + 1);
								break;
								
							case 'pasp':
								videoDescription->paspAtomFound = true;
								file->readUInt32(&videoDescription->hSpacing);
								file->readUInt32(&videoDescription->vSpacing);
								rest -= (4 + 4);
								break;
								
							case 'clap':
								videoDescription->clapAtomFound = true;
								file->readInt32(&videoDescription->apertureWidthN);
								file->readInt32(&videoDescription->apertureWidthD);
								file->readInt32(&videoDescription->apertureHeightN);
								file->readInt32(&videoDescription->apertureHeightD);
								file->readInt32(&videoDescription->horizOffN);
								file->readInt32(&videoDescription->horizOffD);
								file->readInt32(&videoDescription->vertOffN);
								file->readInt32(&videoDescription->vertOffD);
								rest -= (8 * 4);
								break;

							case 'skip':
							case 'free':
							{
								printf("skip: size = %d\n", extAtomSize);
								file->skip(extAtomSize - (4 + 4));
								rest -= (4 + 4);
								break;
							}

							case 'mjqt':	// Used in Motion-JPEG
							case 'mjht':	// Used in Motion-JPEG
							case 'esds':	// Used in MPEG-4
							case 'avcC':	// Used in H.264
							default:
								GrainLogFourCC(stderr, 0, "ERR_FILE_UNSUPPORTED_CONTENT", extAtomType);
								throw (grain_err_t)Grain::ERR_FILE_UNSUPPORTED_CONTENT;
								break;
						}
					}

					file->skip(rest);
				}
				else if (componentSubType == 'soun')
				{
					GrainQuickTimeSoundSampleDescription *soundDescription = (GrainQuickTimeSoundSampleDescription *)description;
					
					file->readUInt16(&soundDescription->version);
					file->readUInt16(&soundDescription->revisionLevel);
					file->readFourCC(&soundDescription->vendor);
					
					if (soundDescription->version < 2)
					{
						file->readUInt16(&soundDescription->numberOfChannels);
						file->readUInt16(&soundDescription->sampleSize);
						file->readInt16(&soundDescription->compressionID);
						file->readUInt16(&soundDescription->packetSize);
						file->readInt32(&soundDescription->sampleRate);
						
						if (soundDescription->version == 1)
						{
							file->readUInt32(&soundDescription->samplesPerPacket);
							file->readUInt32(&soundDescription->bytesPerPacket);
							file->readUInt32(&soundDescription->bytesPerFrame);
							file->readUInt32(&soundDescription->bytesPerSample);
						}
					}
					else if (soundDescription->version == 2)
					{
						GrainQuickTimeSoundSampleDescription2 *soundDescription = (GrainQuickTimeSoundSampleDescription2 *)description;

						file->readUInt16(&soundDescription->always3);
						file->readUInt16(&soundDescription->always16);
						file->readInt16(&soundDescription->alwaysMinus2);
						file->readUInt16(&soundDescription->always0);
						file->readUInt32(&soundDescription->always65536);
						file->readUInt32(&soundDescription->sizeOfStructOnly);
						file->readReal64(&soundDescription->audioSampleRate);		// TODO: Correct real64_t reading
						file->readUInt32(&soundDescription->numAudioChannels);
						file->readUInt32(&soundDescription->always7F000000);
						file->readUInt32(&soundDescription->constBitsPerChannel);
						file->readUInt32(&soundDescription->formatSpecificFlags);
						file->readUInt32(&soundDescription->constBytesPerAudioPacket);
						file->readUInt32(&soundDescription->constLPCMFramesPerAudioPacket);
					}
					else
						throw (grain_err_t)Grain::ERR_FILE_UNSUPPORTED_CONTENT;
				}
				else if (componentSubType == 'tmcd')
				{
					GrainQuickTimeTimecodeSampleDescription *timecodeDescription = (GrainQuickTimeTimecodeSampleDescription *)description;

					file->skip(4);	// Reserved
					file->readInt32(&timecodeDescription->flags);
					file->readUInt32(&timecodeDescription->timeScale);
					file->readUInt32(&timecodeDescription->frameDuration);
					file->readUInt8(&timecodeDescription->numberOfFrames);
					file->skip(1);	// Reserved
					
					// TODO: Source reference ... not necessary?
				}
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_stsd::~GrainQuickTimeAtom_stsd()
{
	free(descriptionData);
}



GrainQuickTimeGeneralSampleDescription *GrainQuickTimeAtom_stsd::getGeneralSampleDescriptionPtr(uint32_t index)
{
	if (index >= numberOfEntries || descriptionData == nullptr)
		return nullptr;
	
	switch (componentSubType)
	{
		case 'vide': return (GrainQuickTimeGeneralSampleDescription *)getVideoSampleDescriptionPtr(index);
		case 'soun': return (GrainQuickTimeGeneralSampleDescription *)getSoundSampleDescriptionPtr(index);
		case 'tmcd': return (GrainQuickTimeGeneralSampleDescription *)getTimecodeSampleDescriptionPtr(index);
	}

	return nullptr;
}



GrainQuickTimeVideoSampleDescription *GrainQuickTimeAtom_stsd::getVideoSampleDescriptionPtr(uint32_t index)
{
	if (index >= numberOfEntries || descriptionData == nullptr)
		return nullptr;
	
	return &((GrainQuickTimeVideoSampleDescription *)descriptionData)[index];
}



GrainQuickTimeSoundSampleDescription *GrainQuickTimeAtom_stsd::getSoundSampleDescriptionPtr(uint32_t index)
{
	if (index >= numberOfEntries || descriptionData == nullptr)
		return nullptr;
	
	return &((GrainQuickTimeSoundSampleDescription *)descriptionData)[index];
}



GrainQuickTimeTimecodeSampleDescription *GrainQuickTimeAtom_stsd::getTimecodeSampleDescriptionPtr(uint32_t index)
{
	if (index >= numberOfEntries || descriptionData == nullptr)
		return nullptr;
	
	return &((GrainQuickTimeTimecodeSampleDescription *)descriptionData)[index];
}



void GrainQuickTimeAtom_stsd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_stsd - Sample Description");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (numberOfEntries > 0)
	{
		indent++;

		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d\n", i);
			
			GrainQuickTimeGeneralSampleDescription *description = getGeneralSampleDescriptionPtr(i);
			if (description == nullptr)
			{
				char fourccStr[GRAIN_FOURCC_STRING_LENGTH];
				Grain::getFourCCString(componentSubType, fourccStr);
				GrainLog(stream, indent, "WARNING: description ignored for componentSubType: %s\n", fourccStr);
			}
			else
			{
				GrainLog(stream, indent, "descriptionSize: %d\n", description->descriptionSize);
				GrainLogFourCC(stream, indent, "dataFormat", description->dataFormat);
				GrainLog(stream, indent, "dataReferenceIndex: %d\n", description->dataReferenceIndex);
				
				if (componentSubType == 'vide')
				{
					GrainQuickTimeVideoSampleDescription *videoDescription = (GrainQuickTimeVideoSampleDescription *)description;

					GrainLog(stream, indent, "version: %d\n", videoDescription->version);
					GrainLog(stream, indent, "revisionLevel: %d\n", videoDescription->revisionLevel);
					GrainLogFourCC(stream, indent, "vendor", videoDescription->vendor);
					GrainLog(stream, indent, "temporalQuality: %d\n", videoDescription->temporalQuality);
					GrainLog(stream, indent, "spatialQuality: %d\n", videoDescription->spatialQuality);
					GrainLog(stream, indent, "width: %d\n", videoDescription->width);
					GrainLog(stream, indent, "height: %d\n", videoDescription->height);
					GrainLogFixPoint16_16(stream, indent, "horizontalResolution", videoDescription->horizontalResolution);
					GrainLogFixPoint16_16(stream, indent, "verticalResolution", videoDescription->verticalResolution);
					GrainLog(stream, indent, "dataSize: %d\n", videoDescription->dataSize);
					GrainLog(stream, indent, "frameCount: %d\n", videoDescription->frameCount);
					GrainLog(stream, indent, "depth: %d\n", videoDescription->depth);
					GrainLog(stream, indent, "colorTableID: %d\n", videoDescription->colorTableID);

					if (videoDescription->gamaAtomFound)
						GrainLogFixPoint16_16(stream, indent, "gamma", videoDescription->gamma);

					if (videoDescription->colrAtomFound)
					{
						GrainLogFourCC(stream, indent, "colorParameterType", videoDescription->colorParameterType);
						GrainLog(stream, indent, "primariesIndex: %d\n", videoDescription->primariesIndex);
						GrainLog(stream, indent, "transferFunctionIndex: %d\n", videoDescription->transferFunctionIndex);
						GrainLog(stream, indent, "matrixIndex: %d\n", videoDescription->matrixIndex);
					}
					
					if (videoDescription->fielAtomFound)
					{
						GrainLog(stream, indent, "fieldCount: %d\n", videoDescription->fieldCount);
						GrainLog(stream, indent, "fieldOrdering: %d\n", videoDescription->fieldOrdering);
					}
					
					if (videoDescription->paspAtomFound)
					{
						GrainLog(stream, indent, "hSpacing: %d\n", videoDescription->hSpacing);
						GrainLog(stream, indent, "vSpacing: %d\n", videoDescription->vSpacing);
					}
					
					if (videoDescription->clapAtomFound)
					{
						GrainLog(stream, indent, "apertureWidthN: %d\n", videoDescription->apertureWidthN);
						GrainLog(stream, indent, "apertureWidthD: %d\n", videoDescription->apertureWidthD);
						GrainLog(stream, indent, "apertureHeightN: %d\n", videoDescription->apertureHeightN);
						GrainLog(stream, indent, "apertureHeightD: %d\n", videoDescription->apertureHeightD);
						GrainLog(stream, indent, "horizOffN: %d\n", videoDescription->horizOffN);
						GrainLog(stream, indent, "horizOffD: %d\n", videoDescription->horizOffD);
						GrainLog(stream, indent, "vertOffN: %d\n", videoDescription->vertOffN);
						GrainLog(stream, indent, "vertOffD: %d\n", videoDescription->vertOffD);
					}
				}
				else if (componentSubType == 'soun')
				{
					GrainQuickTimeSoundSampleDescription *soundDescription = (GrainQuickTimeSoundSampleDescription *)description;

					GrainLog(stream, indent, "version: %d\n", soundDescription->version);
					GrainLog(stream, indent, "revisionLevel: %d\n", soundDescription->revisionLevel);
					GrainLogFourCC(stream, indent, "vendor", soundDescription->vendor);
					
					if (soundDescription->version < 2)
					{
						GrainLog(stream, indent, "numberOfChannels: %d\n", soundDescription->numberOfChannels);
						GrainLog(stream, indent, "sampleSize: %d\n", soundDescription->sampleSize);
						GrainLog(stream, indent, "compressionID: %d\n", soundDescription->compressionID);
						GrainLog(stream, indent, "packetSize: %d\n", soundDescription->packetSize);
						GrainLogFixPoint16_16(stream, indent, "sampleRate", soundDescription->sampleRate);
						
						if (soundDescription->version == 1)
						{
							GrainLog(stream, indent, "samplesPerPacket: %d\n", soundDescription->samplesPerPacket);
							GrainLog(stream, indent, "bytesPerPacket: %d\n", soundDescription->bytesPerPacket);
							GrainLog(stream, indent, "bytesPerFrame: %d\n", soundDescription->bytesPerFrame);
							GrainLog(stream, indent, "bytesPerSample: %d\n", soundDescription->bytesPerSample);
						}
					}
					if (soundDescription->version == 2)
					{
						GrainQuickTimeSoundSampleDescription2 *soundDescription = (GrainQuickTimeSoundSampleDescription2 *)description;

						GrainLog(stream, indent, "always3: %d\n", soundDescription->always3);
						GrainLog(stream, indent, "always16: %d\n", soundDescription->always16);
						GrainLog(stream, indent, "alwaysMinus2: %d\n", soundDescription->alwaysMinus2);
						GrainLog(stream, indent, "always0: %d\n", soundDescription->always0);
						GrainLog(stream, indent, "always65536: %d\n", soundDescription->always65536);

						GrainLog(stream, indent, "sizeOfStructOnly: %d\n", soundDescription->sizeOfStructOnly);
						GrainLog(stream, indent, "audioSampleRate: %f\n", soundDescription->audioSampleRate);
						GrainLog(stream, indent, "numAudioChannels: %d\n", soundDescription->numAudioChannels);
						GrainLog(stream, indent, "always7F000000: 0x%x\n", soundDescription->always7F000000);
						
						GrainLog(stream, indent, "constBitsPerChannel: %f\n", soundDescription->constBitsPerChannel);
						GrainLog(stream, indent, "formatSpecificFlags: %f\n", soundDescription->formatSpecificFlags);
						GrainLog(stream, indent, "constBytesPerAudioPacket: %f\n", soundDescription->constBytesPerAudioPacket);
						GrainLog(stream, indent, "constLPCMFramesPerAudioPacket: %f\n", soundDescription->constLPCMFramesPerAudioPacket);
					}
					else if (version > 2)
					{
						GrainLog(stream, indent, "WANRING: Unsupported version: %d\n", soundDescription->version);
					}
				}
				else if (componentSubType == 'tmcd')
				{
					GrainQuickTimeTimecodeSampleDescription *timecodeDescription = (GrainQuickTimeTimecodeSampleDescription *)description;
					
					GrainLog(stream, indent, "flags: 0x%X\n", timecodeDescription->flags);
					GrainLog(stream, indent, "timeScale: %d\n", timecodeDescription->timeScale);
					GrainLog(stream, indent, "frameDuration: %d\n", timecodeDescription->frameDuration);
					GrainLog(stream, indent, "numberOfFrames: %d\n", timecodeDescription->numberOfFrames);
				}
			}
		}
	}
}



/*
 *	GrainQuickTimeAtom_stts
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_stts


GrainQuickTimeAtom_stts::GrainQuickTimeAtom_stts(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'stts';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	items = nullptr;

	totalSampleCount = 0;
	sampleDuration = 0;

	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);

		if (numberOfEntries > 0)
		{
			items = (GrainQuickTimeTimeToSampleItem *)malloc(sizeof(GrainQuickTimeTimeToSampleItem) * numberOfEntries);
			
			GrainQuickTimeTimeToSampleItem *timeToSampleItem = items;

			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				file->readUInt32(&timeToSampleItem->sampleCount);
				file->readUInt32(&timeToSampleItem->sampleDuration);
				
				// Detect different durations
				if (sampleDuration == 0)
					sampleDuration = timeToSampleItem->sampleDuration;
				else if (timeToSampleItem->sampleDuration != sampleDuration)
					sampleDuration = 0;

				totalSampleCount += timeToSampleItem->sampleCount;
				timeToSampleItem++;
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_stts::~GrainQuickTimeAtom_stts()
{
	free(items);
}



void GrainQuickTimeAtom_stts::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_stts - Time-to-Sample");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);

	GrainLog(stream, indent, "totalSampleCount: %d\n", totalSampleCount);
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);

	if (numberOfEntries > 0 && items != nullptr)
	{
		indent++;
		GrainQuickTimeTimeToSampleItem *timeToSampleItem = items;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d, sampleCount: %d, sampleDuration: %d\n", i, timeToSampleItem->sampleCount, timeToSampleItem->sampleDuration);
			
			timeToSampleItem++;
		}
	}
}



/*
 *	GrainQuickTimeAtom_stsc
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_stsc


GrainQuickTimeAtom_stsc::GrainQuickTimeAtom_stsc(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'stsc';
	Grain::getFourCCString(type, typeStr);

	reader->clearErrCode();


	numberOfEntries = 0;
	items = nullptr;

	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);

		if (numberOfEntries > 0)
		{
			items = (GrainQuickTimeSamplesToChunkItem *)malloc(sizeof(GrainQuickTimeSamplesToChunkItem) * numberOfEntries);
			
			GrainQuickTimeSamplesToChunkItem *sampleToChunkItem = items;
			
			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				file->readUInt32(&sampleToChunkItem->firstChunk);
				file->readUInt32(&sampleToChunkItem->samplesPerChunk);
				file->readUInt32(&sampleToChunkItem->sampleDescriptionID);
				
				sampleToChunkItem++;
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_stsc::~GrainQuickTimeAtom_stsc()
{
	free(items);
}



void GrainQuickTimeAtom_stsc::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_stsc - Sample-to-Chunk");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (numberOfEntries > 0 && items != nullptr)
	{
		indent++;
		GrainQuickTimeSamplesToChunkItem *sampleToChunkItem = items;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d, firstChunk: %d, samplesPerChunk: %d, sampleDescriptionIndex: %d\n", i, sampleToChunkItem->firstChunk, sampleToChunkItem->samplesPerChunk, sampleToChunkItem->sampleDescriptionID);
			
			sampleToChunkItem++;
		}
	}
}



/*
 *	GrainQuickTimeAtom_stsz
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_stsz


GrainQuickTimeAtom_stsz::GrainQuickTimeAtom_stsz(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'stsz';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	sampleSize = 0;
	numberOfEntries = 0;
	sampleSizeTable = nullptr;
	
	totalSampleSize = 0;

	try
	{
		readVersionAndFlags();
		file->readUInt32(&sampleSize);
		file->readUInt32(&numberOfEntries);

		sampleSizeTable = nullptr;
		
		if (sampleSize == 0)	// Different sizes
		{
			if (numberOfEntries > 0)
			{
				sampleSizeTable = (uint32_t *)malloc(sizeof(uint32_t) * numberOfEntries);
				if (sampleSizeTable == nullptr)
					throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;

				for (uint32_t i = 0; i < numberOfEntries; i++)
				{
					file->readUInt32(&sampleSizeTable[i]);
					totalSampleSize += sampleSizeTable[i];
				}
			}
		}
		else
			totalSampleSize = numberOfEntries * sampleSize;
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_stsz::~GrainQuickTimeAtom_stsz()
{
	free(sampleSizeTable);
}



void GrainQuickTimeAtom_stsz::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_stsz - Sample Size");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "sampleSize: %d\n", sampleSize);
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (sampleSize == 0 && numberOfEntries > 0 && sampleSizeTable != nullptr)
	{
		indent++;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d, %d\n", i, sampleSizeTable[i]);
		}
	}
}



/*
 *	GrainQuickTimeAtom_stco
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_stco


GrainQuickTimeAtom_stco::GrainQuickTimeAtom_stco(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'stco';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	chunkOffsetTable = nullptr;
	
	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);
		
		if (numberOfEntries > 0)
		{
			chunkOffsetTable = (uint64_t *)malloc(sizeof(uint64_t) * numberOfEntries);
			if (chunkOffsetTable == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			
			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				uint32_t chunkOffset;
				file->readUInt32(&chunkOffset);
				chunkOffsetTable[i] = chunkOffset;
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_stco::~GrainQuickTimeAtom_stco()
{
	free(chunkOffsetTable);
}



void GrainQuickTimeAtom_stco::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_stco - Chunk Offset");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (numberOfEntries > 0 && chunkOffsetTable != nullptr)
	{
		indent++;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d, %llu\n", i, chunkOffsetTable[i]);
		}
	}
}



/*
 *	GrainQuickTimeAtom_co64
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_co64


GrainQuickTimeAtom_co64::GrainQuickTimeAtom_co64(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'co64';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	numberOfEntries = 0;
	chunkOffsetTable = nullptr;
	
	try
	{
		readVersionAndFlags();
		file->readUInt32(&numberOfEntries);

		if (numberOfEntries > 0)
		{
			chunkOffsetTable = (uint64_t *)malloc(sizeof(uint64_t) * numberOfEntries);
			if (chunkOffsetTable == nullptr)
				throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
			
			for (uint32_t i = 0; i < numberOfEntries; i++)
			{
				file->readUInt64(&chunkOffsetTable[i]);
			}
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_co64::~GrainQuickTimeAtom_co64()
{
	free(chunkOffsetTable);
}



void GrainQuickTimeAtom_co64::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_co64 -  - Chunk Offset 64 bit");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);

	GrainLog(stream, indent, "numberOfEntries: %d\n", numberOfEntries);
	
	if (numberOfEntries > 0 && chunkOffsetTable != nullptr)
	{
		indent++;
		for (uint32_t i = 0; i < numberOfEntries; i++)
		{
			GrainLog(stream, indent, "entry: %d, %llu\n", i, chunkOffsetTable[i]);
		}
	}
}



/*
 *	GrainQuickTimeAtom_smhd
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_smhd


GrainQuickTimeAtom_smhd::GrainQuickTimeAtom_smhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'smhd';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
		
	try
	{
		readVersionAndFlags();
		file->readFixPoint8_8(&balance);
		file->skip(2);	// Reserved
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_smhd::~GrainQuickTimeAtom_smhd()
{
}



void GrainQuickTimeAtom_smhd::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_smhd - Sound Media Information Header");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLogFixPoint8_8(stream, indent, "balance", balance);
}



/*
 *	GrainQuickTimeAtom_gmin
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_gmin


GrainQuickTimeAtom_gmin::GrainQuickTimeAtom_gmin(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeFullAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'gmin';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();
	
	
	try
	{
		readVersionAndFlags();
		file->readUInt16(&graphicsMode);
		file->readUInt16(&opColor[0]);
		file->readUInt16(&opColor[1]);
		file->readUInt16(&opColor[2]);
		file->readFixPoint8_8(&balance);
		file->readUInt16(&reserved);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_gmin::~GrainQuickTimeAtom_gmin()
{
}



void GrainQuickTimeAtom_gmin::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_gmin - Base Media Info");
	indent++;
	
	
	GrainQuickTimeFullAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "graphicsMode: %d\n", graphicsMode);
	GrainLog(stream, indent, "opColor: %d, %d, %d\n", opColor[0], opColor[1], opColor[2]);
	GrainLogFixPoint8_8(stream, indent, "balance", balance);
}



/*
 *	GrainQuickTimeAtom_udta
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_udta



GrainQuickTimeUserDataItem::GrainQuickTimeUserDataItem()
{
	
}


GrainQuickTimeAtom_udta::GrainQuickTimeAtom_udta(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'udta';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();

	uint64_t lastFilePos = atomFilePos + atomSize - 1;
	
//	printf("atomFilePos: %llu\n", atomFilePos);	// TODO: ...
//	printf("lastFilePos: %llu\n", lastFilePos);
	
	try
	{
		uint64_t listEntryFilePos = file->getPos();
//		printf("listEntryFilePos: %llu\n", listEntryFilePos);	// TODO: ...

		while (listEntryFilePos < lastFilePos - 8)
		{
			uint32_t listEntrySize;
			fourcc_t listEntryType;
			
			file->readUInt32(&listEntrySize);
			
			if (listEntrySize == 0)
				break;
			
			file->readFourCC(&listEntryType);

			char fourccStr[GRAIN_FOURCC_STRING_LENGTH];
			Grain::getFourCCString(listEntryType, fourccStr);
//			printf("udta %s - size: %d\n", fourccStr, listEntrySize);	// TODO: ...
			
/*
			// TODO: This is an example ...
			if (listEntryType == 'WLOC' && listEntrySize == 12)
			{
				uint16_t x, y;
				reader->readUInt16(&x);
				reader->readUInt16(&y);
				
				printf("   WLOC: x, y: %d, %d\n", x, y);
			}
*/
			uint64_t newFilePos = listEntryFilePos + listEntrySize;
			if (newFilePos >= file->getSize())
			{
				// Stop at end of file
//				reader->stopScanning();
				break;	// TODO: This is an error
			}
			
			file->setPos(listEntryFilePos + listEntrySize);
			listEntryFilePos = file->getPos();
//			printf("listEntryFilePos: %llu\n", listEntryFilePos);	// TODO: ...
		}
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_udta::~GrainQuickTimeAtom_udta()
{
}



void GrainQuickTimeAtom_udta::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_udta - User Data");
	indent++;
	
	
	GrainQuickTimeAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "userDataList elements count: %d\n", userDataList.getElementCount());
}



/*
 *	GrainQuickTimeAtom_load
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeAtom_load


GrainQuickTimeAtom_load::GrainQuickTimeAtom_load(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize)
	: GrainQuickTimeAtom(parentAtom)
{
	filePos = atomFilePos;
	size = atomSize;
	type = 'load';
	Grain::getFourCCString(type, typeStr);
	
	reader->clearErrCode();

	try
	{
		file->readUInt32(&preloadStartTime);
		file->readUInt32(&preloadDuration);
		file->readUInt32(&preloadFlags);
		file->readUInt32(&defaultHints);
	}
	catch (grain_err_t errCode)
	{
		reader->setErrCode(errCode);
	}
}



GrainQuickTimeAtom_load::~GrainQuickTimeAtom_load()
{
}



void GrainQuickTimeAtom_load::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeAtom_load - Track Load Settings");
	indent++;
	
	
	GrainQuickTimeAtom::writeLogSpec(indent, stream);
	
	GrainLog(stream, indent, "preloadStartTime: %d\n", preloadStartTime);
	GrainLog(stream, indent, "preloadDuration: %d\n", preloadDuration);
	GrainLog(stream, indent, "preloadFlags: 0x%08x\n", preloadFlags);
	GrainLog(stream, indent, "defaultHints: 0x%08x\n", defaultHints);
}




/*
 *	GrainQuickTimeTrack
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeTrack

GrainQuickTimeTrack::GrainQuickTimeTrack(GrainQuickTimeReader *reader)
{
	this->reader = reader;

	trackType = TrackType::Undefined;
 
	creationTime = 0;
	modificationTime = 0;
	trackID = 0;
	duration = 0;
	layer = 0;
	alternateGroup = 0;
	volume = 0;
	trackWidth = 0;
	trackHeight = 0;
	
	mediaVersion = 0;
	mediaFlags[0] = 0;
	mediaFlags[1] = 0;
	mediaFlags[2] = 0;
	mediaCreationTime = 0;
	mediaModificationTime = 0;
	mediaTimeScale = 0;
	mediaDuration = 0;
	mediaLanguage = 0;
	mediaQuality = 0;
	mediaFrameRate = 0;
	mediaCodec = GrainQuickTime::MEDIA_CODEC_UNDEFINED;
	mediaCodecFourcc = GRAIN_FOURCC_UNDEFINED;
	
	componentType = GRAIN_FOURCC_UNDEFINED;
	componentSubType = GRAIN_FOURCC_UNDEFINED;
	componentName = nullptr;

	totalSampleCount = 0;
	sampleSize = 0;
	sampleDuration = 0;

	chunkCount = 0;
	chunkInfoTable = nullptr;
	sampleInfoTable = nullptr;
	maxSampleSize = 0;
	chunksAreContiguous = false;
	
	sampleDescriptionAtom = nullptr;
	sampleToChunkAtom = nullptr;
	timeToSampleAtom = nullptr;
	sampleSizeAtom = nullptr;
	chunkOffsetAtom = nullptr;
	chunkOffset64Atom = nullptr;
	

	videoDecompressionSession = nil;
	videoFormatDescription = nil;
}



GrainQuickTimeTrack::~GrainQuickTimeTrack()
{
	// TODO: Free all data

	if (videoFormatDescription)
		CFRelease(videoFormatDescription);

	if (videoDecompressionSession)
	{
		VTDecompressionSessionInvalidate(videoDecompressionSession);
		if (videoDecompressionSession)
			CFRelease(videoDecompressionSession);
	}
	
	free(componentName);

	free(chunkInfoTable);
	free(sampleInfoTable);
}



const char *GrainQuickTimeTrack::getTrackTypeStr() {
	switch (trackType) {
		case TrackType::Video: return "Video";
		case TrackType::Audio: return "Audio";
		case TrackType::Timecode: return "Timecode";
		default: return "Undefined";
	}
}


bool GrainQuickTimeTrack::isVideoTrack() { return trackType == TrackType::Video; }
bool GrainQuickTimeTrack::isAudioTrack() { return trackType == TrackType::Audio; }
bool GrainQuickTimeTrack::isTimecodeTrack() { return trackType == TrackType::Timecode; }


bool GrainQuickTimeTrack::isTimecodeDropFrame() { return timecodeDropFrame; }
bool GrainQuickTimeTrack::isTimecode24HourMax()  { return timecode24HourMax; }
bool GrainQuickTimeTrack::isTimecodeNegaticeTimesOK()  { return timecodeNegaticeTimesOK; }
bool GrainQuickTimeTrack::isTimecodeCounter()  { return timecodeCounter; }
uint32_t GrainQuickTimeTrack::getTimecodeNumberOfFrames()  { return timecodeNumberOfFrames; };


uint32_t GrainQuickTimeTrack::getMediaTimeScale() { return mediaTimeScale; }
uint32_t GrainQuickTimeTrack::getMediaDuration() { return mediaDuration; }

int32_t GrainQuickTimeTrack::getVideoFrameWidth() { return trackWidth; }
int32_t GrainQuickTimeTrack::getVideoFrameHeight() { return trackHeight; }


void GrainQuickTimeTrack::getVideoFrameDimension(int32_t *width, int32_t *height)
{
	*width = trackWidth;
	*height = trackHeight;
}



uint32_t GrainQuickTimeTrack::getTotalSampleCount() { return totalSampleCount; }
uint32_t GrainQuickTimeTrack::getSampleDuration() { return sampleDuration; }

uint32_t GrainQuickTimeTrack::getMaxSampleSize() { return maxSampleSize; }
uint8_t *GrainQuickTimeTrack::allocSampleBuffer() { return (uint8_t *)malloc(getMaxSampleSize()); }


void GrainQuickTimeTrack::setComponentName(const char *name)
{
	free(componentName);
	componentName = nullptr;
	if (name != nullptr)
		componentName = strdup(name);
}



void _videoDecompressionOutputCallback(void *decompressionOutputRefCon, void *sourceFrameRefCon, OSStatus status, VTDecodeInfoFlags infoFlags, CVImageBufferRef imageBuffer, CMTime presentationTimeStamp, CMTime presentationDuration)
{
	if (status == noErr)
	{
		// Lock the image buffer
		CVPixelBufferLockBaseAddress(imageBuffer, 0);

		// Get information about the image
		uint16_t *baseAddress = (uint16_t *)CVPixelBufferGetBaseAddress(imageBuffer);
		size_t bytesPerRow = CVPixelBufferGetBytesPerRow(imageBuffer);
		size_t width = CVPixelBufferGetWidth(imageBuffer);
		size_t height = CVPixelBufferGetHeight(imageBuffer);
		
		//
		
		if (sourceFrameRefCon != NULL)
		{
			GrainQuickTimeTrack *track = (GrainQuickTimeTrack *)decompressionOutputRefCon;		// Read only!
			GrainFlexMem *frameMem = (GrainFlexMem *)sourceFrameRefCon;
			
			size_t frameMemSize = bytesPerRow * height;
			frameMem->useMemory(frameMemSize);
			memcpy(frameMem->ivMemData, baseAddress, frameMemSize);
		}

		//
		
		CVPixelBufferUnlockBaseAddress(imageBuffer, 0);
	}
	else
	{
		// TODO: ...
		NSLog(@"Error decompresssing frame at time: %.3f error: %d infoFlags: %u", (float)presentationTimeStamp.value/presentationTimeStamp.timescale, (int)status, (unsigned int)infoFlags);
	}
}



/*
void gst_vtutil_dict_set_i32(CFMutableDictionaryRef dict, CFStringRef key, int32_t value)
{
	CFNumberRef number;
	
	number = CFNumberCreate (NULL, kCFNumberSInt32Type, &value);
	CFDictionarySetValue(dict, key, number);
	CFRelease(number);
}
*/


grain_err_t GrainQuickTimeTrack::setUpVideoDecompressionSession()
{
	// TODO: Error handling!

	AVURLAsset *asset = nullptr;
	NSArray *videoTracks;
	AVAssetTrack *videoTrack0;


	//	NSError *error = [[NSError alloc] init];
	
	GrainMovieFile *movieFile = reader->getMovieFile();

	NSString *filePathString = [[NSString alloc] initWithUTF8String:movieFile->getPath()];

	NSURL *url = [[NSURL alloc] initFileURLWithPath:filePathString];
	asset = [[AVURLAsset alloc] initWithURL:url options:nil];
	[filePathString release];
	[url release];

	// Get video track(s) from movie asset

	videoTracks = [asset tracksWithMediaType:AVMediaTypeVideo];
	[asset release];

	// Get first video track, if there is any

	videoTrack0 = [videoTracks objectAtIndex:0];


	// Create decompression session

	NSArray *formatDescriptions = [videoTrack0 formatDescriptions];
    videoFormatDescription = (__bridge CMVideoFormatDescriptionRef)[[formatDescriptions firstObject] retain];

	// TODO: !!!!
	NSMutableDictionary *reducedResolutionDict =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
		 [NSNumber numberWithInt:1920 / 2], (NSString*)kVTDecompressionResolutionKey_Width,
		 [NSNumber numberWithInt:1080 / 2], (NSString*)kVTDecompressionResolutionKey_Height,
		 nil];

	NSMutableDictionary *videoDecoderSpecification =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
//		 reducedResolutionDict, (NSString*)kVTDecompressionPropertyKey_ReducedResolutionDecode,	// TODO: !!!!
		 @YES, (NSString*)kVTVideoDecoderSpecification_EnableHardwareAcceleratedVideoDecoder,
		 nil];


	// Possible pixel format types:
	// kCVPixelFormatType_32ARGB
	// kCVPixelFormatType_32BGRA
	// kCVPixelFormatType_64ARGB
	// kCVPixelFormatType_422YpCbCr10
	// kCVPixelFormatType_4444AYpCbCr16

	NSMutableDictionary *destinationPixelBufferAttributes =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
		 [NSNumber numberWithInt:kCVPixelFormatType_64ARGB], kCVPixelBufferPixelFormatTypeKey,
//	 	 [NSNumber numberWithBool:YES], (NSString*)kCVPixelBufferOpenGLCompatibilityKey,
		 nil];

	
//	CGAffineTransform videoPreferredTransform = videoTrack0.preferredTransform;
    videoDecompressionSession = nullptr;


	VTDecompressionOutputCallbackRecord callBackRecord;
    callBackRecord.decompressionOutputCallback = _videoDecompressionOutputCallback;
    callBackRecord.decompressionOutputRefCon = (__bridge void *)this;

	VTDecompressionSessionCreate(kCFAllocatorDefault,
								 videoFormatDescription,
								 (CFDictionaryRef)videoDecoderSpecification,
								 (CFDictionaryRef)destinationPixelBufferAttributes,
								 &callBackRecord,
								 &videoDecompressionSession);


	VTSessionSetProperty(videoDecompressionSession, kVTDecompressionPropertyKey_ReducedResolutionDecode, reducedResolutionDict);
	NSLog(@"%@", reducedResolutionDict);

	
	return Grain::ERR_NONE;
}



uint64_t GrainQuickTimeTrack::getSampleOffset(uint32_t sampleIndex)
{
	if (sampleIndex >= totalSampleCount)
		return 0;


	if (sampleSize == 0)
	{
		return sampleInfoTable[sampleIndex].offset;
	}
	else
	{
		uint32_t firstSampleIndex = chunkInfoTable[0].firstSampleIndex;

		for (uint32_t i = 0; i < chunkCount; i++)
		{
			uint32_t stopSampleIndex = i < (chunkCount - 1) ? chunkInfoTable[i + 1].firstSampleIndex : UINT32_MAX;
//			printf("sampleIndex: %u, firstSampleIndex: %u, stopSampleIndex: %u\n", sampleIndex, firstSampleIndex, stopSampleIndex);

			if (sampleIndex >= firstSampleIndex && sampleIndex < stopSampleIndex)
			{
//				printf("i: %d, offset: %llu, sampleSize: %d, sampleIndex: %d, firstSampleIndex: %d\n", i, chunkInfoTable[i].offset, sampleSize, sampleIndex, firstSampleIndex);
				return chunkInfoTable[i].offset + sampleSize * (sampleIndex - firstSampleIndex);
			}
			
			firstSampleIndex = stopSampleIndex;
		}
	}
	
	return 0;	// Return with error
}



grain_err_t GrainQuickTimeTrack::readTimecodeForEdit(uint32_t editIndex, int32_t *timecode)
{
	if (editIndex >= totalSampleCount || timecode == nullptr)
		return Grain::ERR_BAD_ARGS;

	
	grain_err_t errCode = Grain::ERR_NONE;
	
	try
	{
		GrainMovieFile *file = reader->getMovieFile();

		uint64_t sampleOffset = getSampleOffset(editIndex);
	
		file->setPos(sampleOffset);
		file->readInt32(timecode);

//		GrainMovieTimeCode code;
//		Grain::frameToMovieTimeCode(*timecode, (int16_t)timecodeNumberOfFrames, false, &code);	// TODO: Drop frames?
	}
	catch (grain_err_t excErrCode)
	{
		errCode = excErrCode;
	}
	
	return errCode;
}



grain_err_t GrainQuickTimeTrack::readVideoSampleAtFrameIndex(uint32_t frameIndex, uint8_t *data, uint32_t *size)
{
	if (frameIndex >= totalSampleCount || data == nullptr)
		return Grain::ERR_BAD_ARGS;


	GrainMovieFile *file = reader->getMovieFile();
	if (!file)
		return Grain::ERR_SPECIFIC;


	grain_err_t errCode = Grain::ERR_NONE;

	try
	{
		uint64_t sampleOffset = 0;	// TODO: !!!!
		uint32_t sampleSize = this->sampleSize;

		if (sampleSize == 0)
		{
			// Get size anf offset from sampleInfoTable

			sampleOffset = sampleInfoTable[frameIndex].offset;
			sampleSize = sampleInfoTable[frameIndex].size;
		}
		else
		{
			sampleOffset = getSampleOffset(frameIndex);
		}

		if (size != nullptr)
			*size = sampleSize;		// Return value to the caller
		
		file->setPos(sampleOffset);
		file->read(sampleSize, (uint8_t *)data);
	}
	catch (grain_err_t excErrCode)
	{
		errCode = excErrCode;
	}
	
	return errCode;
}



grain_err_t GrainQuickTimeTrack::decodeVideoFrame(CFAllocatorRef allocator, uint32_t frameIndex, uint8_t *data, uint32_t size, GrainFlexMem *frameMem)
{
	if (videoDecompressionSession == nil)
		setUpVideoDecompressionSession();	// TODO: Error handling!

	
	CMBlockBufferRef blockBufferRef;
	
	OSStatus status;
	status = CMBlockBufferCreateWithMemoryBlock(allocator,	// kCFAllocatorDefault
												data,
												(size_t)size,
												kCFAllocatorNull,
												NULL,
												0,
												(size_t)size,
												false,
												&blockBufferRef);
	if (status != 0)
		return Grain::ERR_SPECIFIC;

	CMSampleBufferRef sampleBufferRef;
	status = CMSampleBufferCreate(allocator,
								  blockBufferRef,
								  true,
								  NULL,
								  NULL,
								  videoFormatDescription,
								  1,
								  0,
								  NULL,
								  0,
								  NULL,
								  &sampleBufferRef);
	if (status != 0)
		return Grain::ERR_SPECIFIC;

	CFRelease(blockBufferRef);


	// kkVTDecodeFrame_1xRealTimePlayback
	// kVTDecodeFrame_EnableAsynchronousDecompression
	// kVTDecodeFrame_EnableTemporalProcessing

	
	VTDecodeInfoFlags flagOut;
	status = VTDecompressionSessionDecodeFrame(videoDecompressionSession,
											   sampleBufferRef,
											   kVTDecodeFrame_EnableTemporalProcessing, // | kVTDecodeFrame_EnableAsynchronousDecompression,
											   frameMem,	// void *sourceFrameRefCon
											   &flagOut);
	if (status != 0)
		return Grain::ERR_SPECIFIC;


	//	status = VTDecompressionSessionWaitForAsynchronousFrames(videoDecompressionSession);

	CFRelease(sampleBufferRef);


	return Grain::ERR_NONE;
}





GrainQuickTimeTrack *GrainQuickTimeTrack::getPrev() { return (GrainQuickTimeTrack *)GrainChainElement::getPrev(); }
GrainQuickTimeTrack *GrainQuickTimeTrack::getNext() { return (GrainQuickTimeTrack *)GrainChainElement::getNext(); }



grain_err_t GrainQuickTimeTrack::_buildTables() {

	chunkCount = chunkOffsetAtom ? chunkOffsetAtom->numberOfEntries : chunkOffset64Atom->numberOfEntries;
	uint64_t *chunkOffsetTable = chunkOffsetAtom ? chunkOffsetAtom->chunkOffsetTable : chunkOffset64Atom->chunkOffsetTable;


	printf("chunkCount: %d\n", chunkCount);
	
	// Build chunkInfoTable

	chunkInfoTable = nullptr;
	if (chunkCount > 0) {

		chunkInfoTable = (GrainQuickTimeChunkInfo *)malloc(sizeof(GrainQuickTimeChunkInfo) * chunkCount);
		if (!chunkInfoTable)
			throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;

		GrainQuickTimeSamplesToChunkItem *sampleToChunkItems = sampleToChunkAtom->items;	// Shortcut
		uint32_t sampleToChunkLength = sampleToChunkAtom->numberOfEntries;
		uint32_t sampleToChunkIndex = 0;
		uint32_t sampleToChunkCountDown = sampleToChunkLength > 1 ? sampleToChunkItems[1].firstChunk - sampleToChunkItems[0].firstChunk : UINT32_MAX;
		uint32_t sampleIndex = 0;
		uint32_t sampleIndex2 = 0;

		chunksAreContiguous = true;
		uint64_t nextContiguousOffset = 0;
		for (uint32_t i = 0; i < chunkCount; i++)
		{
			chunkInfoTable[i].firstSampleIndex = sampleIndex;
			sampleIndex += sampleToChunkItems[sampleToChunkIndex].samplesPerChunk;

			if (i > 0 && chunkOffsetTable[i] != nextContiguousOffset)
				chunksAreContiguous = false;
			
			chunkInfoTable[i].offset = chunkOffsetTable[i];
			if (sampleSize > 0)
				chunkInfoTable[i].size = sampleToChunkItems[sampleToChunkIndex].samplesPerChunk * sampleSize;
			else
			{
				chunkInfoTable[i].size = 0;
				for (uint32_t j = 0; j < sampleToChunkItems[sampleToChunkIndex].samplesPerChunk; j++)
				{
					chunkInfoTable[i].size += sampleSizeAtom->sampleSizeTable[sampleIndex2];
					sampleIndex2++;
					if (sampleIndex2 > totalSampleCount)
						break;
				}
			}

			sampleToChunkCountDown--;
			if (sampleToChunkCountDown == 0)
			{
				sampleToChunkIndex++;
				if (sampleToChunkIndex >= sampleToChunkLength - 1)
					sampleToChunkCountDown = UINT32_MAX;
				else
					sampleToChunkCountDown = sampleToChunkItems[sampleToChunkIndex + 1].firstChunk - sampleToChunkItems[sampleToChunkIndex].firstChunk;
			}
			
			nextContiguousOffset = chunkInfoTable[i].offset + chunkInfoTable[i].size;
		}
	}

	
	
	// Build sampleInfoTable
	
	if (sampleSize > 0)
	{
		maxSampleSize = sampleSize;
	}
	else
	{
		if (timeToSampleAtom == nullptr)
			return Grain::ERR_SPECIFIC + 1;

		if (sampleToChunkAtom == nullptr)
			return Grain::ERR_SPECIFIC + 3;

		if (chunkOffsetAtom == nullptr && chunkOffset64Atom == nullptr)
			return Grain::ERR_SPECIFIC + 4;


		sampleInfoTable = nullptr;
		sampleInfoTable = (GrainQuickTimeSampleInfo *)malloc(sizeof(GrainQuickTimeSampleInfo) * totalSampleCount);
		if (sampleInfoTable == nullptr)
			return Grain::ERR_SPECIFIC + 5;

		
		// Set sizes sampleInfoTable in from sampleSizeAtom

		if (sampleSizeAtom == nullptr)
			return Grain::ERR_SPECIFIC + 6;

		if (totalSampleCount > sampleSizeAtom->numberOfEntries)
			return Grain::ERR_SPECIFIC + 7;

		uint32_t *sampleSizePtr = sampleSizeAtom->sampleSizeTable;
		for (uint32_t i = 0; i < totalSampleCount; i++)
			sampleInfoTable[i].size = *sampleSizePtr++;

		
		// Build chunkStepTable

		int32_t chunkStepTable[sampleToChunkAtom->numberOfEntries];
		for (uint32_t i = 1; i < sampleToChunkAtom->numberOfEntries; i++)
			chunkStepTable[i - 1] = (int32_t)((sampleToChunkAtom->items[i].firstChunk - sampleToChunkAtom->items[i - 1].firstChunk) * sampleToChunkAtom->items[i - 1].samplesPerChunk);
		chunkStepTable[sampleToChunkAtom->numberOfEntries - 1] = INT32_MAX;


		
		int32_t chunkStepIndex = 0;
		int32_t samplesToChunkIndex = 0;
		int32_t n = chunkStepTable[chunkStepIndex];
		uint32_t chunkIndex = 0;
		uint64_t offset = chunkOffsetTable[0];
		uint32_t m = sampleToChunkAtom->items[samplesToChunkIndex].samplesPerChunk;

		maxSampleSize = 0;
		for (uint32_t i = 0; i < totalSampleCount; i++)
		{
			uint32_t sampleSize = this->sampleSize == 0 ? sampleInfoTable[i].size : this->sampleSize;
			if (sampleSize > maxSampleSize)
				maxSampleSize = sampleSize;
			
			sampleInfoTable[i].offset = offset;
			offset += sampleSize;
			
			if (i == totalSampleCount - 1)
				break;
			m--;
			if (m == 0)
			{
				chunkIndex++;

				if (chunkIndex >= chunkCount)
				{
					return Grain::ERR_SPECIFIC + 8;
				}
				offset = chunkOffsetTable[chunkIndex];
				m = sampleToChunkAtom->items[samplesToChunkIndex].samplesPerChunk;
			}
			
			n--;
			if (n == 0)
			{
				chunkStepIndex++;
				samplesToChunkIndex++;
				
				if (chunkStepIndex >= (int32_t)sampleToChunkAtom->numberOfEntries)
				{
					return Grain::ERR_SPECIFIC + 9;
				}

				m = sampleToChunkAtom->items[samplesToChunkIndex].samplesPerChunk;
				n = chunkStepTable[chunkStepIndex];
			}
		}
	}
	
	
	return Grain::ERR_NONE;
}



void GrainQuickTimeTrack::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainQuickTimeTrack");
	indent++;

	GrainLog(stream, indent, "trackType: %s\n", getTrackTypeStr());
	
	GrainLogQuickTimeTime(stream, indent, "creationTime", creationTime);
	GrainLogQuickTimeTime(stream, indent, "modificationTime", modificationTime);
	GrainLog(stream, indent, "trackID: %d\n", trackID);
	GrainLog(stream, indent, "duration: %d\n", duration);
	GrainLog(stream, indent, "layer: %d\n", layer);
	GrainLog(stream, indent, "alternateGroup: %d\n", alternateGroup);
	GrainLogFixPoint8_8(stream, indent, "volume", volume);
	GrainLogFixPoint16_16(stream, indent, "trackWidth", trackWidth);
	GrainLogFixPoint16_16(stream, indent, "trackHeight", trackHeight);

	GrainLog(stream, indent, "mediaVersion: %d\n", mediaVersion);
	GrainLog(stream, indent, "mediaFlags: %d, %d, %d\n", mediaFlags[0], mediaFlags[1], mediaFlags[2]);
	GrainLogQuickTimeTime(stream, indent, "creationTime", mediaCreationTime);
	GrainLogQuickTimeTime(stream, indent, "modificationTime", mediaModificationTime);
	GrainLog(stream, indent, "mediaTimeScale: %d\n", mediaTimeScale);
	GrainLog(stream, indent, "mediaDuration: %d\n", mediaDuration);
	GrainLog(stream, indent, "mediaLanguage: %d\n", mediaLanguage);
	GrainLog(stream, indent, "mediaQuality: %d\n", mediaQuality);
	GrainLog(stream, indent, "mediaFrameRate: %.3f\n", (real64_t)mediaFrameRate / 1000);
	GrainLog(stream, indent, "mediaCodec: %d\n", mediaCodec);
	GrainLogFourCC(stream, indent, "mediaCodecFourcc", mediaCodecFourcc);
	
	GrainLogFourCC(stream, indent, "componentType", componentType);
	GrainLogFourCC(stream, indent, "componentSubType", componentSubType);
	GrainLog(stream, indent, "componentName: %s\n", componentName);

	
	GrainLog(stream, indent, "sampleDuration: %d\n", sampleDuration);
	GrainLog(stream, indent, "totalSampleCount: %d\n", totalSampleCount);
	GrainLog(stream, indent, "totalSampleSize: %d, %.2f Mbyte\n", totalSampleSize, (real64_t)totalSampleSize / 1024 / 1024);

	// TODO: ....
/*	if (trackType == Grain::QUICKTIME_TRACK_TYPE_VIDEO && sampleInfoTable != nullptr && sampleSize == 0)
	{
		indent++;
		for (uint32_t i = 0; i < totalSampleCount; i++)
		{
			GrainLog(stream, indent, "%5d: %9llu, %9d\n", i, sampleInfoTable[i].offset, sampleInfoTable[i].size);
		}
		indent--;
	}
*/

	GrainLog(stream, indent, "chunkCount: %d\n", chunkCount);

	// TODO: ....
/*	if (chunkInfoTable != nullptr && chunkCount > 0)
	{
		indent++;
		for (uint32_t i = 0; i < chunkCount; i++)
		{
			GrainLog(stream, indent, "%5d: %5d, %9llu, %9d\n", i, chunkInfoTable[i].firstSampleIndex, chunkInfoTable[i].offset, chunkInfoTable[i].size);
		}
		indent--;
	}
*/
	GrainLog(stream, indent, "chunksAreContiguous: %d\n", chunksAreContiguous);
	
	if (isTimecodeTrack()) {
		// TODO: ...
	}
}




/*
 *	GrainQuickTimeReader
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeReader


GrainQuickTimeReader::GrainQuickTimeReader(GrainMovieFile *movieFile) : GrainMovieDecoder(movieFile) {

	moovAtomEndPos = 0;
	
	rootAtom = new GrainQuickTimeAtom(this);
	atomCount = 0;
	
	scanDone = false;
	tracksBuildDone = false;
	regularMoovEndFound = false;
	
	mdatTotalSize = 0;

	videoTrackCount = 0;
	audioTrackCount = 0;
	audioChannelCount = 0;
	timecodeTrackCount = 0;
	
	videoTrack = nullptr;
	audioTrack1 = nullptr;
	audioTrack2 = nullptr;
}



GrainQuickTimeReader::~GrainQuickTimeReader()
{
	freeAtomData();

	GrainQuickTimeTrack *track = getFirstTrack();
	while (track != nullptr)
	{
		GrainQuickTimeTrack *nextTrack = track->getNext();
		trackChain.removeElement(track);
		delete track;
		track = nextTrack;
	}
}



void GrainQuickTimeReader::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainMovieDecoder::writeLog(name != nullptr ? name : "GrainQuickTimeReader", indent, stream);
	indent++;
	
	GrainLog(stream, indent, "fileSize: %ld\n", ivMovieFile ? ivMovieFile->getSize() : 0);
	
	GrainLog(stream, indent, "moovAtomEndPos: %ld\n", moovAtomEndPos);
	GrainLog(stream, indent, "scanDone: %d\n", scanDone);
	GrainLog(stream, indent, "tracksBuildDone: %d\n", tracksBuildDone);
	GrainLog(stream, indent, "regularMoovEndFound: %d\n", regularMoovEndFound);
	
	GrainLog(stream, indent, "atomCount: %d\n", atomCount);
	
	GrainLog(stream, indent, "mdatTotalSize: %ld\n", mdatTotalSize);
	
	GrainLog(stream, indent, "videoTrackCount: %d\n", videoTrackCount);
	GrainLog(stream, indent, "audioTrackCount: %d\n", audioTrackCount);
	GrainLog(stream, indent, "audioChannelCount: %d\n", audioChannelCount);
	GrainLog(stream, indent, "timecodeTrackCount: %d\n", timecodeTrackCount);
	
	GrainLog(stream, indent, "errCode: %d\n", errCode);
	
	GrainQuickTimeTrack *track = getFirstTrack();
	while (track != nullptr)
	{
		track->writeLog();
		track = track->getNext();
	}
}



void GrainQuickTimeReader::freeAtomData()
{
	delete rootAtom;
	rootAtom = nullptr;
	

	// Delete all references to atoms in tracks

	GrainQuickTimeTrack *track = getFirstTrack();
	while (track != nullptr)
	{
		track->sampleDescriptionAtom = nullptr;
		track->sampleToChunkAtom = nullptr;
		track->timeToSampleAtom = nullptr;
		track->sampleSizeAtom = nullptr;
		track->chunkOffsetAtom = nullptr;
		track->chunkOffset64Atom = nullptr;
		
		track = track->getNext();
	}
}



grain_err_t GrainQuickTimeReader::scan() {
	if (scanDone)	// Prevent multiple scannings
		return Grain::ERR_NONE;

	continueScanning = true;
	regularMoovEndFound = false;
	atomCount = 0;
	mdatTotalSize = 0;

	grain_err_t errCode = GrainQuickTimeReader::scanRange(this, rootAtom, 0, ivMovieFile->getSize() - 1);
	
	scanDone = true;

	return errCode;
}
									   


grain_err_t GrainQuickTimeReader::scanRange(GrainQuickTimeReader *reader, GrainQuickTimeAtom *rootAtom, uint64_t fileStartPos, uint64_t fileEndPos)
{
	if (!reader->isScanning())
		return Grain::ERR_NONE;

	
	GrainMovieFile *file = reader->getMovieFile();
	
	if (file == nullptr)
		return Grain::ERR_SPECIFIC;
		
	
	try
	{
		file->setPos(fileStartPos);
	}
	catch (grain_err_t errCode)
	{
		return Grain::ERR_FILE_NO_MORE_DATA_TO_READ;
	}
	

	grain_err_t errCode = Grain::ERR_NONE;

	do
	{
		if (file->getPos() > fileEndPos)
			return errCode;

		errCode = reader->readAtom(reader, rootAtom, fileStartPos, fileEndPos);

		if (!reader->isScanning())
			return errCode;
		
	} while (errCode == Grain::ERR_NONE);

	
	return errCode;
}



bool GrainQuickTimeReader::isScanning()
{
	return continueScanning;
}



void GrainQuickTimeReader::stopScanning()
{
	continueScanning = false;
}



void GrainQuickTimeReader::deepPrint()
{
	rootAtom->deepPrint();
}



grain_err_t GrainQuickTimeReader::buildTracks()
{
	if (!scanDone || tracksBuildDone)
		return Grain::ERR_SPECIFIC;	// TODO: ...


	videoTrackCount = 0;
	audioTrackCount = 0;
	audioChannelCount = 0;
	timecodeTrackCount = 0;
	
	videoTrack = nullptr;
	audioTrack1 = nullptr;
	audioTrack2 = nullptr;

	try {

		GrainQuickTimeAtom *moovAtom = rootAtom->getChildAtomByType('moov');
		
		if (moovAtom) {

			// Only when 'moov' exists
			// For each 'trak'
			
			GrainQuickTimeAtom *atom = moovAtom->getFirstChildAtom();
			while (atom) {
				
				GrainLogFourCC(stderr, 0, "moovAtom", atom->type);
				
				if (atom->type == 'trak')
				{
					GrainQuickTimeAtom *trakAtom = atom;
					GrainQuickTimeAtom_tkhd *tkhdAtom = nullptr;
					GrainQuickTimeAtom *mdiaAtom = nullptr;
					GrainQuickTimeAtom_mdhd *mdia_mdhdAtom = nullptr;
					GrainQuickTimeAtom_hdlr *mdia_hdlrAtom = nullptr;
					GrainQuickTimeAtom *mdia_minfAtom = nullptr;
					GrainQuickTimeAtom *mdia_minf_stblAtom = nullptr;

					GrainQuickTimeAtom_stsd *stsdAtom = nullptr;
					GrainQuickTimeAtom_stsc *stscAtom = nullptr;
					GrainQuickTimeAtom_stts *sttsAtom = nullptr;
					GrainQuickTimeAtom_stsz *stszAtom = nullptr;
					GrainQuickTimeAtom_stco *stcoAtom = nullptr;
					GrainQuickTimeAtom_co64 *co64Atom = nullptr;

					
					try
					{
						// Find all atoms necessary to build track information

						tkhdAtom = (GrainQuickTimeAtom_tkhd *)trakAtom->getChildAtomByType('tkhd');
						if (tkhdAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 1);

						mdiaAtom = trakAtom->getChildAtomByType('mdia');
						if (mdiaAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 2);

						mdia_mdhdAtom = (GrainQuickTimeAtom_mdhd *)mdiaAtom->getChildAtomByType('mdhd');
						if (mdia_mdhdAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 3);

						mdia_hdlrAtom = (GrainQuickTimeAtom_hdlr *)mdiaAtom->getChildAtomByType('hdlr');
						if (mdia_hdlrAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 4);
						
						mdia_minfAtom = (GrainQuickTimeAtom_hdlr *)mdiaAtom->getChildAtomByType('minf');
						if (mdia_minfAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 5);

						mdia_minf_stblAtom = mdia_minfAtom->getChildAtomByType('stbl');
						if (mdia_minf_stblAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 6);

						stsdAtom = (GrainQuickTimeAtom_stsd *)mdia_minf_stblAtom->getChildAtomByType('stsd');
						if (stsdAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 7);
						
						stscAtom = (GrainQuickTimeAtom_stsc *)mdia_minf_stblAtom->getChildAtomByType('stsc');
						if (stscAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 8);
						
						sttsAtom = (GrainQuickTimeAtom_stts *)mdia_minf_stblAtom->getChildAtomByType('stts');
						if (sttsAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 9);
						
						stszAtom = (GrainQuickTimeAtom_stsz *)mdia_minf_stblAtom->getChildAtomByType('stsz');
						if (sttsAtom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 10);

						stcoAtom = (GrainQuickTimeAtom_stco *)mdia_minf_stblAtom->getChildAtomByType('stco');
						co64Atom = (GrainQuickTimeAtom_co64 *)mdia_minf_stblAtom->getChildAtomByType('co64');

						if (stcoAtom == nullptr && co64Atom == nullptr)
							throw (grain_err_t)(Grain::ERR_SPECIFIC + 11);

						
						GrainQuickTimeTrack *track = new GrainQuickTimeTrack(this);
						trackChain.addElement(track);

						track->sampleDescriptionAtom = stsdAtom;
						track->sampleToChunkAtom = stscAtom;
						track->timeToSampleAtom = sttsAtom;
						track->sampleSizeAtom = stszAtom;
						track->chunkOffsetAtom = stcoAtom;
						track->chunkOffset64Atom = co64Atom;

						
						// Get values from the descendant atoms
						
						// From 'tkhd'
						
						track->creationTime = tkhdAtom->creationTime;
						track->modificationTime = tkhdAtom->modificationTime;
						track->trackID = tkhdAtom->trackID;
						track->duration = tkhdAtom->duration;
						track->layer = tkhdAtom->layer;
						track->alternateGroup = tkhdAtom->alternateGroup;
						track->volume = tkhdAtom->volume;
						// TODO: Matrix
						track->trackWidth = tkhdAtom->trackWidth;
						track->trackHeight = tkhdAtom->trackHeight;
						

						// From 'mdia'/'mdhd'
						
						track->mediaCreationTime = mdia_mdhdAtom->creationTime;
						track->mediaModificationTime = mdia_mdhdAtom->modificationTime;
						track->mediaTimeScale = mdia_mdhdAtom->timeScale;
						track->mediaDuration = mdia_mdhdAtom->duration;
						track->mediaLanguage = mdia_mdhdAtom->language;
						track->mediaQuality = mdia_mdhdAtom->quality;
						
						track->mediaFrameRate = 0;
						if (sttsAtom->sampleDuration != 0)
						{
							track->mediaFrameRate = (uint32_t)((real64_t)track->mediaTimeScale / sttsAtom->sampleDuration * 1000);
						}
						
						// From 'mdia'/'hdlr'
						switch (mdia_hdlrAtom->componentSubType)
						{
							case 'vide':
								{
									if (videoTrackCount == 0)
										videoTrack = track;

									videoTrackCount++;
									track->trackType = GrainQuickTimeTrack::TrackType::Video;

									GrainQuickTimeVideoSampleDescription *videoSampleDescription = stsdAtom->getVideoSampleDescriptionPtr(0);
									track->mediaCodecFourcc = videoSampleDescription->generalDescription.dataFormat;
									const GrainQuickTimeCodecInfo *codecInfo = GrainQuickTime::mediaCodecInfo(track->mediaCodecFourcc);
									track->mediaCodec = codecInfo->ivCodecType;
								}
								break;

							case 'soun':
								{
									if (audioTrackCount == 0)
										audioTrack1 = track;
									else if (audioTrackCount == 1)
										audioTrack2 = track;

									// TODO: !!!!!
									
									audioTrackCount++;
									track->trackType = GrainQuickTimeTrack::TrackType::Audio;
								
									GrainQuickTimeSoundSampleDescription *soundSampleDescription = stsdAtom->getSoundSampleDescriptionPtr(0);
									
									track->mediaCodecFourcc = soundSampleDescription->generalDescription.dataFormat;
									const GrainQuickTimeCodecInfo *codecInfo = GrainQuickTime::mediaCodecInfo(track->mediaCodecFourcc);
									track->mediaCodec = codecInfo->ivCodecType;
									
									if (soundSampleDescription->version < 2)
									{
										track->audioChannelCount = (int16_t)soundSampleDescription->numberOfChannels;
										track->audioSampleBitDepth = (int16_t)soundSampleDescription->sampleSize;
										track->mediaFrameRate = (uint32_t)soundSampleDescription->sampleRate * 1000;
										
										if (soundSampleDescription->compressionID == -2)
											throw (grain_err_t)(Grain::ERR_SPECIFIC + 20);
										
										if (soundSampleDescription->version == 1)
										{
											track->audioSampleBitDepth = (int16_t)soundSampleDescription->bytesPerPacket * 8;
										}
									}
									else
									{
										GrainQuickTimeSoundSampleDescription2 *soundSampleDescription2 = (GrainQuickTimeSoundSampleDescription2 *)soundSampleDescription;
										
										track->mediaFrameRate = (uint32_t)soundSampleDescription2->audioSampleRate;
										track->audioChannelCount = (int16_t)soundSampleDescription2->numAudioChannels;
										track->audioSampleBitDepth = (int16_t)soundSampleDescription2->constBitsPerChannel;

										// TODO: ....
										// soundSampleDescription2->constBytesPerAudioPacket;
										// soundSampleDescription2->constLPCMFramesPerAudioPacket;
									}

									audioChannelCount += track->audioChannelCount;
								}
								break;
							
							case 'tmcd':
								timecodeTrackCount++;
								track->trackType = GrainQuickTimeTrack::TrackType::Timecode;
								if (stsdAtom->numberOfEntries > 0)
								{
									GrainQuickTimeTimecodeSampleDescription *sampleDescription = (GrainQuickTimeTimecodeSampleDescription *)stsdAtom->descriptionData;

									track->timecodeDropFrame = sampleDescription->flags & 0x0001;
									track->timecode24HourMax = sampleDescription->flags & 0x0002;
									track->timecodeNegaticeTimesOK = sampleDescription->flags & 0x0004;
									track->timecodeCounter = sampleDescription->flags & 0x0008;
									track->timecodeNumberOfFrames = sampleDescription->numberOfFrames;
								}
						}
						
						track->componentType = mdia_hdlrAtom->componentType;
						track->componentSubType = mdia_hdlrAtom->componentSubType;
						track->setComponentName(mdia_hdlrAtom->componentName);


						// From 'stts'
						
						track->totalSampleCount = sttsAtom->totalSampleCount;
						track->sampleDuration = sttsAtom->sampleDuration;
						
						
						// From 'stsz'

						track->sampleSize = stszAtom->sampleSize;
						track->totalSampleSize = stszAtom->totalSampleSize;
						

						grain_err_t errCode = track->_buildTables();
					}
					catch (grain_err_t errCode)
					{
						printf("ERROR: %d\n", errCode);
					}
					
// TODO: ...
//					GrainQuickTimeAtom_hdlr *hdlrAtom = (GrainQuickTimeAtom_hdlr *)trakAtom->getDescendantAtomByTypePath("mdia,hdlr");
				}
				
				atom = atom->getNext();
			}
		}
	}
	catch (grain_err_t errCode)
	{
		printf("ERROR: %d\n", errCode);
	}


	tracksBuildDone = true;
	
	return Grain::ERR_NONE;
}



int32_t GrainQuickTimeReader::getTrackCount()
{
	return trackChain.getElementCount();
}



GrainQuickTimeTrack *GrainQuickTimeReader::getFirstTrack()
{
	return (GrainQuickTimeTrack *)trackChain.getFirstElement();
}



GrainQuickTimeTrack *GrainQuickTimeReader::getTrack(int32_t trackIndex)
{
	if (trackIndex < 0 || trackIndex >= getTrackCount())
		return nullptr;
	
	return (GrainQuickTimeTrack *)trackChain.getElementAtIndex(trackIndex);
}



GrainQuickTimeTrack *GrainQuickTimeReader::getFirstVideoTrack()
{
	GrainQuickTimeTrack *track = getFirstTrack();
	while (track != nullptr)
	{
		if (track->isVideoTrack())
			return track;
		track = track->getNext();
	}

	return nullptr;
}



GrainQuickTimeTrack *GrainQuickTimeReader::getTimecodeTrack()
{
	GrainQuickTimeTrack *track = getFirstTrack();
	while (track != nullptr)
	{
		if (track->isTimecodeTrack())
			return track;
		track = track->getNext();
	}
	
	return nullptr;
}



int32_t GrainQuickTimeReader::getVideoTrackCount() { return videoTrackCount; }
int32_t GrainQuickTimeReader::getAudioTrackCount() { return audioTrackCount; }
int32_t GrainQuickTimeReader::getTimecodeTrackCount() { return timecodeTrackCount; }

uint32_t GrainQuickTimeReader::getVideoTimeScale()
{
	return videoTrack == nullptr ? 0 : videoTrack->getMediaTimeScale();
}


uint32_t GrainQuickTimeReader::getVideoFrameDuration()
{
	return videoTrack == nullptr ? 0 : videoTrack->getSampleDuration();
}


int32_t GrainQuickTimeReader::getVideoFrameCount()
{
	return videoTrack == nullptr ? 0 : (int32_t)videoTrack->getTotalSampleCount();
}


int32_t GrainQuickTimeReader::getVideoFrameWidth()
{
	return videoTrack == nullptr ? 0 : videoTrack->getVideoFrameWidth();
}



int32_t GrainQuickTimeReader::getVideoFrameHeight()
{
	return videoTrack == nullptr ? 0 : videoTrack->getVideoFrameHeight();
}



int16_t GrainQuickTimeReader::getAudioChannelCount()
{
	return audioChannelCount;
}



int16_t GrainQuickTimeReader::getAudioBitDepth()
{
	return 0;
}



int32_t GrainQuickTimeReader::getAudioSampleRate()
{
	return 0;
}





void GrainQuickTimeReader::setErrCode(grain_err_t errCode)
{
	this->errCode = errCode;
}



void GrainQuickTimeReader::clearErrCode()
{
	this->errCode = Grain::ERR_NONE;
}



void GrainQuickTimeReader::readVersionAndFlags(uint8_t *version, uint8_t *flags)
{
	uint8_t buffer[4];
	
	ivMovieFile->readUInt8Array(4, buffer);
	
	*version = buffer[0];
	flags[0] = buffer[1];
	flags[1] = buffer[2];
	flags[2] = buffer[3];
}



grain_err_t GrainQuickTimeReader::readAtom(GrainQuickTimeReader *reader, GrainQuickTimeAtom *rootAtom, uint64_t fileStartPos, uint64_t fileEndPos) {
	

	uint64_t atomFilePos = ivMovieFile->getPos();
	uint64_t atomDataFileStart = atomFilePos + 8;

	GrainLogFourCC(stderr, 0, "********* readAtom", rootAtom->type);
	GrainLogInt64(stderr, 3, "atomFilePos", atomFilePos);
	GrainLogInt64(stderr, 3, "moovAtomEndPos", reader->moovAtomEndPos);


	if (reader->moovAtomEndPos > 0) {
		if (atomFilePos >= reader->moovAtomEndPos) {
			reader->stopScanning();
			regularMoovEndFound = true;
			return Grain::ERR_NONE;
		}
	}
	
	uint64_t atomSize;
	fourcc_t atomType;

	try
	{
		uint32_t atomSizeUint32;
		ivMovieFile->readUInt32(&atomSizeUint32);
		atomSize = atomSizeUint32;

		ivMovieFile->readFourCC(&atomType);

		char fourccStr[GRAIN_FOURCC_STRING_LENGTH];
		Grain::getFourCCString(atomType, fourccStr);
		printf("........ next atom: %s, %d, atomFilePos: %llu, size: %llu\n", fourccStr, atomType, atomFilePos, atomSize);
	
		if (atomSizeUint32 == 1)
		{
			ivMovieFile->readUInt64(&atomSize);
			atomDataFileStart = atomFilePos + 16;
		}

		if (atomSize == 0)	// Last atom, rest of file
			atomSize = ivMovieFile->getSize() - atomFilePos;

		if (atomFilePos + atomSize > ivMovieFile->getSize())
		{
			// TODO: ...
//			printf(".......................\n");
//			printf("atomFilePos: %llu, atomSize: %llu, fileSize: %ld\n", atomFilePos, atomSize, fileSize);
//			printf("atomFilePos + atomSize: %llu\n", atomFilePos + atomSize);
//			printf("diff: %lld\n", (int64_t)fileSize - (int64_t)(atomFilePos + atomSize));
			
//			reader->deepPrint();
			throw (grain_err_t)Grain::ERR_FILE_BAD_CONTENT;
		}
	}
	catch (grain_err_t errCode)
	{
		return errCode;
	}

	atomCount++;

	
	if (atomType == 'moov')
	{
		reader->moovAtomEndPos = atomFilePos + atomSize - 1;
	}

	if (atomType == 'mdat')
	{
		mdatTotalSize += atomSize;
	}
	
	clearErrCode();
	GrainQuickTimeAtom *newChildAtom = nullptr;
	
	switch (atomType)
	{
		case 'ftyp':
		case 'wide':
		case 'mvhd':
		case 'trak':
		case 'meta':
		case 'mdat':
		case 'moov':
		case 'tkhd':
		case 'tapt':
		case 'clef':
		case 'prof':
		case 'enof':
		case 'edts':
		case 'elst':
		case 'mdia':
		case 'mdhd':
		case 'hdlr':
		case 'minf':
		case 'vmhd':
		case 'dinf':
		case 'dref':
		case 'stbl':
		case 'stsd':
		case 'stts':
		case 'stsc':
		case 'stsz':
		case 'stco':
		case 'co64':
		case 'smhd':
		case 'gmhd':
		case 'gmin':
		case 'tmcd':	// TODO: Is there an atom named 'tmcd'?
		case 'udta':
		case 'stss':	// Dummy, handles compressed samples only
		case 'free':
		case 'skip':
		case 'load':
		case 'tref':
			newChildAtom = rootAtom->addChildAtom(atomType, atomFilePos, atomSize);
			if (errCode)
				return errCode;
			ivMovieFile->setPos(atomFilePos + atomSize);
			break;

		default:
			GrainLogFourCC(stdout, 1, "unknown atom", atomType);	// TODO: add to readers list with unknown atoms
			ivMovieFile->setPos(atomFilePos + atomSize);
	}
	
	
	// Container Atoms, recursive scan ...
	
	switch (atomType)
	{
		case 'trak':
		case 'moov':
		case 'tapt':
		case 'edts':
		case 'mdia':
		case 'minf':
		case 'dinf':
		case 'stbl':
		case 'gmhd':
			newChildAtom->container = true;
			GrainQuickTimeReader::scanRange(reader, newChildAtom, atomDataFileStart, atomFilePos + atomSize - 1);
			break;
	}
	
	return errCode;
}



grain_err_t GrainQuickTimeReader::readVideoFrame(uint32_t frameIndex, GrainFlexMem *frameMem, GrainFlexMem *bufferMem)
{
	if (videoTrack == nullptr)
		return Grain::ERR_SPECIFIC;
	

	bufferMem->useMemory(videoTrack->getMaxSampleSize());

	uint8_t *sampleBuffer = (uint8_t *)bufferMem->ivMemData;
	uint32_t sampleSize;
	grain_err_t errCode = videoTrack->readVideoSampleAtFrameIndex(frameIndex, sampleBuffer, &sampleSize);
	if (errCode)
		return errCode;

	videoTrack->decodeVideoFrame(kCFAllocatorDefault, frameIndex, sampleBuffer, sampleSize, frameMem);

	return Grain::ERR_NONE;
}




