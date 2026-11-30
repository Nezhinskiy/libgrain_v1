//
//  GrSHA256.h
//  GrLib
//
//  Created by Roald Christesen on 26.02.14.
//

#ifndef __GrSHA256_h__
#define __GrSHA256_h__

#include "Gr.h"
#include "GrString.h"

#import <CommonCrypto/CommonDigest.h>



class GrSHA256 {

public:
	enum {
		DIGEST_LENGTH = CC_SHA256_DIGEST_LENGTH,
		HEX_STRING_LENGTH = DIGEST_LENGTH * 2
	};
	
	
protected:
	bool mValid = false;
	u8_t mDigest[DIGEST_LENGTH];
	char mHexStr[HEX_STRING_LENGTH + 1];
    CC_SHA256_CTX mContext;

public:
    GrSHA256() noexcept { memset(mDigest, 0, DIGEST_LENGTH); }
    GrSHA256(void *data, i32_t size) noexcept;
    GrSHA256(const GrString &string) noexcept;

	void fromData(void *data, i32_t size) noexcept;
	void fromHexStr(const char *str) noexcept;
	const char *hexStr() noexcept;
    void hexString(GrString &outString) noexcept;

    void init() noexcept {
        CC_SHA256_Init(&mContext);
    }

    void update(const void *data, u32_t length) noexcept {
        CC_SHA256_Update(&mContext, data, length);
    }
    
    void finalize() noexcept {
        CC_SHA256_Final(mDigest, &mContext);
    }
    
	bool same(const GrSHA256 &sha256) const noexcept;
};



#endif  /* __GrSHA256_h__ */
