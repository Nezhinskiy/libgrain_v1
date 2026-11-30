//
//  GrainFileInfo.h
//  GrainLib
//
//  Created by Roald Christesen on 05.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

#ifndef GrainFileInfo_h
#define GrainFileInfo_h



#include "GrainTypes.h"
#include "GrainPolyString.h"



class GrainFileInfo : public GrainPolyString {

public:
	enum {
		FILE_TYPE_UNKNOWN = 0,
		FILE_TYPE_FIFO = 1,			// Named pipe, or FIFO
		FILE_TYPE_CHR = 2,			// Character device
		FILE_TYPE_DIR = 4,			// Directory
		FILE_TYPE_BLK = 6,			// Block device
		FILE_TYPE_REG = 8,			// Regular file
		FILE_TYPE_LNK = 10,			// Symbolic link
		FILE_TYPE_SOCK = 12			// Local-domain socket
	};
	
private:
	uint16_t type;
	uint64_t size;
	uint16_t mode;
	bool selected;
	
public:
	GrainFileInfo();
	~GrainFileInfo();


	bool setName(const char *name) { return setString(0, name); }
	bool setOwner(const char *owner) { return setString(1, owner); }
	bool setGroup(const char *group) { return setString(2, group); }
	bool setLink(const char *link) { return setString(3, link); }
	
	void setType(uint16_t type) { this->type = type; }
	void setSize(uint64_t size) { this->size = size; }
	void setMode(uint16_t mode) { this->mode = mode; }

	bool select() { if (!selected) { selected = true; return true; } return false; }
	bool deselect() { if (selected) { selected = false; return true; } return false; }
	void toggleSelection() { selected = !selected; }
	bool isSelected() { return selected; }

	char *getName() const noexcept { return getStringPtr(0); }
	char *getOwner() const noexcept { return getStringPtr(1); }
	char *getGroup() const noexcept { return getStringPtr(2); }
	char *getLink() const noexcept { return getStringPtr(3); }

	uint16_t getType() const noexcept { return type; }
	uint64_t getSize() const noexcept { return size; }
	uint16_t getMode() const noexcept { return mode; }
	
	bool getSizeString(int32_t bufferSize, char *outBuffer);
	
	int32_t getNameLength() { char *s = getStringPtr(0); return s ? (int32_t)strlen(s) : 0; }
	bool hasName() { return getNameLength() > 0; }

	bool isRegularFile() { return type == FILE_TYPE_REG && hasName();  }
	bool isDirectory() { return type == FILE_TYPE_DIR && hasName(); }

	
	void clear();
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
};



#endif
