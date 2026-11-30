//
//  GrKeyData.cpp
//  GrLib
//
//  Created by Roald Christesen on 06.07.17.
//

#include "GrKeyData.h"
#include "Gr.h"



/*
 *	GrKeyData
 *
 ********************************************************************************/


GrKeyData::~GrKeyData() noexcept {
	
	free(mKey);
}



void GrKeyData::init() noexcept {

	mKey = nullptr;
	mDataType = GrDataType::Undefined;
	mData[0] = 0;
	mData[1] = 0;
}



void GrKeyData::setKey(const char *key) noexcept {

	free(mKey);
	mKey = key ? strdup(key) : nullptr;
}



void GrKeyData::setPtr(void *ptr) noexcept {
	
	*((void **)&mData) = ptr;
}



void GrKeyData::setPtr(const char *key, void *ptr) noexcept {

	setKey(key);
	setPtr(ptr);
}



void GrKeyData::setInt32(const char *key, i32_t value) noexcept {
	
	setKey(key);
	i32_t *p = (i32_t *)&mData;
	*p = value;
}



void *GrKeyData::getPtr() const noexcept {

	void **p = (void **)&mData;
	return *p;
}



i32_t GrKeyData::getInt32() const noexcept {
	
	i32_t *p = (i32_t *)&mData;
	return *p;
}



/*
 *	GrKeyDataList
 *
 ********************************************************************************/


GrKeyDataList::GrKeyDataList() noexcept : GrArray<GrKeyData>(16, GrKeyData::_memFunc) {
	
}



GrKeyDataList::~GrKeyDataList() noexcept {
	
}



GrKeyData *GrKeyDataList::add() noexcept {

	auto element = addElement();
	if (element) {
        new (element)GrKeyData();
		element->init();
	}

	return element;
}



bool GrKeyDataList::addPtr(const char *key, void *ptr) noexcept {
	
	if (GrKeyData *element = add()) {
		element->setPtr(key, ptr);
		return true;
	}

	return false;
}



bool GrKeyDataList::addInt32(const char *key, i32_t value) noexcept {
	
	if (GrKeyData *element = add()) {
		element->setInt32(key, value);
		return true;
	}

	return false;
}



bool GrKeyDataList::setPtr(const char *key, void *ptr) noexcept {
	
	bool result = false;
	
	GrKeyData *element = elementByKey(key);
	if (element) {
		element->setPtr(key, ptr);
		result = true;
	}
	else {
		result = addPtr(key, ptr);
	}

	return result;
}



i32_t GrKeyDataList::indexByKey(const char *key) const noexcept {
	
	if (key) {
/* Todo:!
		GrArrayIterator iterator(this);

		i32_t index = 0;
		while (GrKeyData *element = (GrKeyData *)iterator.next()) {
			if (strcmp(element->mKey, key) == 0)
				return index;
			index++;
		}
*/
    }
	
	return -1;
}


GrKeyData *GrKeyDataList::elementByKey(const char *key) const noexcept {
    /* Todo:!

	GrArrayIterator iterator(this);
	
	while (GrKeyData *element = (GrKeyData *)iterator.next()) {
		if (strcmp(element->mKey, key) == 0)
			return element;
	}
*/
	return nullptr;
}



void GrKeyDataList::removeByKey(const char *key) noexcept {
	
	if (key) {
        /* Todo:!

		GrArrayIterator iterator(this, true);
		i32_t index = length();
		
		while (GrKeyData *element = (GrKeyData *)iterator.next()) {
			index--;
			if (strcmp(element->mKey, key) == 0) {
				this->removeElementAtIndex(index);
			}
		}
         */
	}
}



void *GrKeyDataList::getPtr(const char *key) const noexcept {
	
	i32_t index = indexByKey(key);
	if (index >= 0) {
		GrKeyData *element = (GrKeyData *)elementPtrAtIndex(index);
		return element->getPtr();
	}
	
	return nullptr;
}



i32_t GrKeyDataList::getInt32(const char *key) const noexcept {
	
	i32_t index = indexByKey(key);
	if (index >= 0) {
		GrKeyData *element = (GrKeyData *)elementPtrAtIndex(index);
		return element->getInt32();
	}
	
	return 0;
}
