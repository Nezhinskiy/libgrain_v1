//
//  GrSHA256.cpp
//  GrLib
//
//  Created by Roald Christesen on 26.02.14.
//

#include "Gr.h"
#include "GrSHA256.h"
#include <CommonCrypto/CommonDigest.h>



GrSHA256::GrSHA256(void *data, i32_t size) noexcept {

	fromData(data, size);
}



GrSHA256::GrSHA256(const GrString &string) noexcept {

    fromData((void *)string.utf8(), string.length());
}



void GrSHA256::fromData(void *data, i32_t size) noexcept {
	
	if (!data) {
		mValid = false;
		return;
	}
    else {
        CC_SHA256((const void *)data, size, (unsigned char *)mDigest);
        mValid = true;
    }
}



void GrSHA256::fromHexStr(const char *str) noexcept {

	if (!str) {
		mValid = false;
		return;
	}
	
	if (strlen(str) != HEX_STRING_LENGTH) {
		mValid = false;
		return;
	}
	
	char digestStr[3];
	digestStr[2] = 0;
	for (i32_t i = 0; i < DIGEST_LENGTH; i++) {
		digestStr[0] = str[i * 2];
		digestStr[1] = str[i * 2 + 1];
		mDigest[i] = (u8_t)strtol(digestStr, nullptr, 16);
	}
	
	mValid = true;
}



const char *GrSHA256::hexStr() noexcept {

    GrString::strHexFromData(mDigest, DIGEST_LENGTH, mHexStr);
	return mHexStr;
}



void GrSHA256::hexString(GrString &outString) noexcept {
    
    hexStr();
    outString = mHexStr;
}



bool GrSHA256::same(const GrSHA256 &sha256) const noexcept {

	for (i32_t i = 0; i < DIGEST_LENGTH; i++) {
		if (mDigest[i] != sha256.mDigest[i])
			return false;
	}
	
	return true;
}

