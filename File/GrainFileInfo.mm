//
//  GrainFileInfo.mm
//  GrainLib
//
//  Created by Roald Christesen on 05.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

#include "GrainFileInfo.h"
#include "GrainLog.h"



GrainFileInfo::GrainFileInfo() : GrainPolyString(4) {

	type = FILE_TYPE_UNKNOWN;
	size = 0;
	mode = 0;
	selected = 0x0;
}



GrainFileInfo::~GrainFileInfo() {
}



bool GrainFileInfo::getSizeString(int32_t bufferSize, char *outBuffer) {

	if (!outBuffer || bufferSize < 64)
		return false;

	if (size > 1000000)
		sprintf(outBuffer, "%.1f M", (real64_t)size / 1000000);
	else if (size > 1000)
		sprintf(outBuffer, "%.1f k", (real64_t)size / 1000);
	else
		sprintf(outBuffer, "%llu", size);

	return true;
}



void GrainFileInfo::clear() {

	setName("");
	setOwner("");
	setGroup("");
	setLink("");

	type = FILE_TYPE_UNKNOWN;
	mode = 0;
	size = 0;
	
	selected = false;
}



void GrainFileInfo::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainPolyString::writeLog(name ? name : "GrainFileInfo", indent, stream);

	GrainLog log(stream, indent);
	
	log.str("name", getName());
	log.str("owner", getOwner());
	log.str("group", getGroup());
	log.str("link", getLink());

	log.uint32("type", this->type);
	log.uint32("type", this->mode);
	log.size("size (bytes)", this->size);
}
