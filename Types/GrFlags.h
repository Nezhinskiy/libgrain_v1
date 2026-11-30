//
//  GrFlags.h
//  GrLib
//
//  Created by Roald Christesen on 11.10.19.
//

/**
 *  @brief Flag Class.
 *
 *  GrFlags facilitates the management of 32 individual boolean flags. These flags can be toggled on or off,
 *  modified, compared, and otherwise manipulated. This class is particularly useful for scenarios where discrete settings or
 *  options need to be tracked and controlled in an organized manner.
 */

#ifndef __GrFlags_h__
#define __GrFlags_h__

#include "Gr.h"
#include "GrString.h"



class GrFlags {

public:
	enum {
		STR_LEN = 32 + 3 + 1    // 32 bits, 3 spaces, 1 EOL
	};
	
private:
	u32_t mValue = 0x0;

public:
	GrFlags() noexcept { mValue = 0x0; }
	GrFlags(u32_t value) noexcept { mValue = value; }
	
	
	bool operator == (const GrFlags &v) const { return mValue == v.mValue; }
	bool operator != (const GrFlags &v) const { return mValue != v.mValue; }

	
	bool set(const GrFlags &flags) noexcept {
		bool result = flags.mValue != mValue;
		mValue = flags.mValue;
		return result;
	}

	bool set(const char *str) noexcept {
		u32_t value = str ? (u32_t)strtoul(str, NULL, 16) : 0x0;
		bool result = value != mValue;
		mValue = value;
		return result;
	}

	bool setFlags(u32_t flags) noexcept {
		u32_t value = mValue | flags;
		bool result = value != mValue;
		mValue = value;
		return result;
	}

	bool removeFlags(u32_t flags) noexcept {
		u32_t value = mValue & (~flags);
		bool result = value != mValue;
		mValue = value;
		return result;
	}

	bool toggleFlags(u32_t flags) noexcept {
		u32_t value = mValue ^= flags;
		bool result = value != mValue;
		mValue = value;
		return result;
	}
	
	bool changeFlags(u32_t flags, bool state) noexcept { return state ? setFlags(flags) : removeFlags(flags); }
	bool hasAllFlags(u32_t flags) const noexcept { return (mValue & flags) == flags; }
	bool hasFlag(u32_t flags) const noexcept { return mValue & flags; }


	u32_t value() const noexcept { return mValue; }

    void getString(GrString &outString) const noexcept;
};


#endif  /* __GrFlags_h__ */
