//
//  GrKeyData.h
//  GrLib
//
//  Created by Roald Christesen on 06.07.17.
//

#ifndef __GrKeyData_h__
#define __GrKeyData_h__

#include "Gr.h"
#include "GrArray.h"



class GrKeyData {
	
	friend class GrKeyDataList;

protected:
	char *mKey = nullptr;
	GrDataType mDataType = GrDataType::Undefined;
	u64_t mData[2] = { 0 };

public:
	GrKeyData() noexcept {}
	~GrKeyData() noexcept;

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrKeyData();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
	void init() noexcept;

	void setKey(const char *key) noexcept;
	void setPtr(void *ptr) noexcept;
	void setPtr(const char *key, void *ptr) noexcept;
	void setInt32(const char *key, i32_t value) noexcept;

	void *getPtr() const noexcept;
	i32_t getInt32() const noexcept;
};



class GrKeyDataList : public GrArray<GrKeyData> {

public:
	GrKeyDataList() noexcept;
	~GrKeyDataList() noexcept;
	
	GrKeyData *add() noexcept;
	bool addPtr(const char *key, void *ptr) noexcept;
	bool addInt32(const char *key, i32_t value) noexcept;

	bool setPtr(const char *key, void *ptr) noexcept;

	i32_t indexByKey(const char *key) const noexcept;
	GrKeyData *elementByKey(const char *key) const noexcept;
	void removeByKey(const char *key) noexcept;
	
	void *getPtr(const char *key) const noexcept;
	i32_t getInt32(const char *key) const noexcept;
};



#endif  /* __GrKeyData_h__ */
