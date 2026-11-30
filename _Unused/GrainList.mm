//
//  GrainList.mm
//  
//
//  Created by Roald Christesen on 10.04.16.
//
//

#include "GrainList.h"
#include "GrainLog.h"



GrainList::GrainList() noexcept : GrainRefOb() {
	
	ivArray = new GrainRefArray(32);
}



GrainList::~GrainList() noexcept {

	delete ivArray;
}



void GrainList::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainRefOb::GrainObject::writeLog(name ? name : getClassName(), indent, stream);
}



void *GrainList::getItem(int32_t index) const noexcept {

	return ivArray ? ivArray->getRefAtIndex(index) : nullptr;
}



void GrainList::addItem(void *item) noexcept {
	
	ivArray->addRef(item);
	ivVersion++;
}



