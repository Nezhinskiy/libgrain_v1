//
//  GrHardware.h
//  GrLib
//
//  Created by Roald Christesen on 25.08.12.
//

#ifndef __GrHardware_h__
#define __GrHardware_h__

#include "Gr.h"



class GrNetworkInterfaceInfo {

private:
	char *mName = nullptr;
	u8_t mIPAddr[4] = { 0, 0, 0, 0 };
	u8_t mMACAddr[6] = { 0, 0, 0, 0, 0, 0 };
	

public:
	GrNetworkInterfaceInfo(const char *name) noexcept {
		mName = name ? strdup(name) : nullptr;
		clearIPAddr();
		clearMACAddr();
	}

	~GrNetworkInterfaceInfo() {
		free(mName);
	}

		
	const u8_t *getIPAddrPtr() const noexcept { return mIPAddr; }
	const u8_t *getMACAddrPtr() const noexcept { return mMACAddr; }

	void clearIPAddr()noexcept { for (i32_t i = 0; i < 4; i++) mIPAddr[i] = 0; }
	void clearMACAddr() noexcept { for (i32_t i = 0; i < 6; i++) mIPAddr[i] = 0; }
};



bool Gr_GetInterfaceIPAddr(const char *interfaceName, u8_t *outIPAddr) noexcept;
bool Gr_GetInterfaceMACAddr(const char *interfaceName, u8_t *outMACAddr) noexcept;

i32_t Gr_GetKernelInt32(const char *name) noexcept;
i64_t Gr_GetKernelInt64(const char *name) noexcept;
i32_t Gr_GetKernelString(const char *name, char *outBuffer) noexcept;

i32_t Gr_HardwarePhysicalCores() noexcept;
i32_t Gr_HardwareLogicalCores() noexcept;
i32_t Gr_HardwareMachine(char *outBuffer) noexcept;
i32_t Gr_HardwareModel(char *outBuffer) noexcept;
i32_t Gr_HardwareByteOrder() noexcept;
i64_t Gr_HardwareMemSize() noexcept;
i32_t Gr_OSType(char *outBuffer) noexcept;
i32_t Gr_OSRelease(char *outBuffer) noexcept;
i32_t Gr_OSRevision() noexcept;
i32_t Gr_KernelVersion(char *outBuffer) noexcept;
i32_t Gr_KernelHostName(char *outBuffer) noexcept;
i32_t Gr_KernelHostID() noexcept;


u64_t Gr_PhysicalMemory() noexcept;
r64_t Gr_GetLoadAverage(i32_t index) noexcept;
r64_t Gr_GetCPUUsage() noexcept;
bool Gr_ReportMemory(size_t *outSize, size_t *outMaxSize = nullptr) noexcept;
void Gr_CheckOpenCL() noexcept;



#endif
