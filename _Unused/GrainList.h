//
//  GrainList.h
//  
//
//  Created by Roald Christesen on 10.04.16.
//
//

#ifndef __GrainList_h__
#define __GrainList_h__



#include "GrainTypes.h"
#include "GrainRect.h"
#include "GrainRefOb.h"
#include "GrainRefArray.h"



class GrainListItem {

public:
	enum {
		FLAG_SELECTED = 0x1 << 0,
	};

private:
	
public:
	GrainListItem() noexcept {}
	~GrainListItem() noexcept {}
};



class GrainList : public GrainRefOb {
	
private:
	GrainRefArray *ivArray = nullptr;
	uint64_t ivVersion = 0;
	
public:
	GrainList() noexcept;
	~GrainList() noexcept;

	virtual const char *getClassName() const noexcept { return "GrainList"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainList; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	uint64_t getVersion() const noexcept{ return ivVersion; }
	int32_t getItemCount() const noexcept { return ivArray ? ivArray->getLength() : 0; }
	void *getItem(int32_t index) const noexcept;

	void addItem(void *item) noexcept;
};



#endif


