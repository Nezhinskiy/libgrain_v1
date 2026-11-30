//
//  GrHardware.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.08.12.
//

#include "GrHardware.h"

#import <Foundation/Foundation.h>
#import <OpenCL/OpenCL.h>
#import <SystemConfiguration/SCDynamicStore.h>

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/sysctl.h>
#include <net/if.h>
#include <net/if_dl.h>
#include <mach/mach.h>
#include <netdb.h>
#include <sys/ioctl.h>



bool Gr_GetInterfaceIPAddr(const char *interfaceName, u8_t *outIPAddr) noexcept {
	
	// 'outIPAddr' must be a buffer with space for 4 u8_t values

	if (!outIPAddr)
		return false;

	Gr::clear(outIPAddr, 4);

	if (!interfaceName)
		return false;

	if (strlen(interfaceName) > IFNAMSIZ)
		return false;
	

	int sock;
	u32_t ip;
	struct ifreq ifr;

	// Determine UDN according to MAC address
	
	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0)
		return false;
	
	strcpy(ifr.ifr_name, interfaceName);
	ifr.ifr_addr.sa_family = AF_INET;
	
	if (ioctl(sock, SIOCGIFADDR, &ifr) < 0) {
		close(sock);
		return false;
	}

	ip = ((struct sockaddr_in *) &ifr.ifr_addr)->sin_addr.s_addr;
	ip = ntohl(ip);

	outIPAddr [0] = (ip >> 24) & 0xFF;
	outIPAddr [1] = (ip >> 16) & 0xFF;
	outIPAddr [2] = (ip >> 8) & 0xFF;
	outIPAddr [3] = ip & 0xFF;

	close(sock);
	return true;
}



bool Gr_GetInterfaceMACAddr(const char *interfaceName, u8_t *outMACAddr) noexcept {
	
	// 'outMACAddr' must be a buffer with space for 6 u8_t values
	
	if (!outMACAddr)
		return false;
	
	Gr::clear(outMACAddr, 6);
	
	if (!interfaceName)
		return false;


	int mgmtInfoBase[6];
	char *msgBuffer = nullptr;
	size_t length;
	struct if_msghdr *interfaceMsgStruct;
	struct sockaddr_dl *socketStruct;
	int err = 0;
	
	
	// Setup the management Information Base (mib)
	
	mgmtInfoBase[0] = CTL_NET;        // Request network subsystem
	mgmtInfoBase[1] = AF_ROUTE;       // Routing table info
	mgmtInfoBase[2] = 0;
	mgmtInfoBase[3] = AF_LINK;        // Request link layer information
	mgmtInfoBase[4] = NET_RT_IFLIST;  // Request all configured interfaces
	
	// With all configured interfaces requested, get handle index
	if ((mgmtInfoBase[5] = (int)if_nametoindex(interfaceName)) == 0)
		err = 1;	// = @"if_nametoindex failure";
	else {
		// Get the size of the data available (store in len)
		if (sysctl(mgmtInfoBase, 6, nullptr, &length, nullptr, 0) < 0)
			err = 2;	// errorFlag = @"sysctl mgmtInfoBase failure";
		else {
			// Alloc memory based on above call
			if ((msgBuffer = (char *)malloc(length)) == nullptr)
				err = 3;	// errorFlag = @"buffer allocation failure";
			else {
				// Get system information, store in buffer
				if (sysctl(mgmtInfoBase, 6, msgBuffer, &length, nullptr, 0) < 0)
					err = 4;	// errorFlag = @"sysctl msgBuffer failure";
			}
		}
	}
	
	// Befor going any further...
	if (err != 0) {
		return false;
	}
	
	// Map msgbuffer to interface message structure
	interfaceMsgStruct = (struct if_msghdr *)msgBuffer;
	
	// Map to link-level socket structure
	socketStruct = (struct sockaddr_dl *)(interfaceMsgStruct + 1);
	
	// Copy link layer address data in socket structure to an array
	memcpy(outMACAddr, socketStruct->sdl_data + socketStruct->sdl_nlen, 6);

	
	// Release the buffer memory
	free(msgBuffer);
	
	return true;
}



i32_t Gr_GetKernelInt32(const char *name) noexcept {
	
	size_t len;
	i32_t n;
	len = sizeof(n);
	sysctlbyname(name, &n, &len, nullptr, 0);
	return n;
}



i64_t Gr_GetKernelInt64(const char *name) noexcept {
	
	size_t len;
	i64_t n;
	len = sizeof(n);
	sysctlbyname(name, &n, &len, nullptr, 0);
	return n;
}



i32_t Gr_GetKernelString(const char *name, char *outBuffer) noexcept {

	if (outBuffer) {
		char buffer[256];
		size_t size = sizeof(buffer);
		int ret = sysctlbyname("kern.ostype", buffer, &size, NULL, 0);
		strcpy(outBuffer, buffer);
		return (i32_t)ret;
	}

	return 0;
}



i32_t Gr_HardwarePhysicalCores() noexcept { return Gr_GetKernelInt32("hw.physicalcpu"); }
i32_t Gr_HardwareLogicalCores() noexcept { return Gr_GetKernelInt32("hw.logicalcpu"); }
i32_t Gr_HardwareMachine(char *outBuffer) noexcept { return Gr_GetKernelString("hw.machine", outBuffer); }
i32_t Gr_HardwareModel(char *outBuffer) noexcept { return Gr_GetKernelString("hw.model", outBuffer); }
i32_t Gr_HardwareByteOrder() noexcept { return Gr_GetKernelInt32("hw.byteorder"); }
i64_t Gr_HardwareMemSize() noexcept { return Gr_GetKernelInt64("hw.memsize"); }
i32_t Gr_OSType(char *outBuffer) noexcept { return Gr_GetKernelString("kern.ostype", outBuffer); }
i32_t Gr_OSRelease(char *outBuffer) noexcept { return Gr_GetKernelString("kern.osrelease", outBuffer); }
i32_t Gr_OSRevision() noexcept { return Gr_GetKernelInt32("kern.osrevision"); }
i32_t Gr_KernelVersion(char *outBuffer) noexcept { return Gr_GetKernelString("kern.version", outBuffer); }
i32_t Gr_KernelHostName(char *outBuffer) noexcept { return Gr_GetKernelString("kern.hostname", outBuffer); }
i32_t Gr_KernelHostID() noexcept { return Gr_GetKernelInt32("kern.hostid"); }



u64_t Gr_PhysicalMemory() noexcept { return [[NSProcessInfo processInfo] physicalMemory]; }



r64_t Gr_GetLoadAverage(i32_t index) noexcept {

	double load[3];
	index = index < 0 ? 0 : index > 2 ? 2 : index;
	if (getloadavg(load, 3) != -1)
		return load[index];

	return -1.0f;
}



r64_t Gr_GetCPUUsage() noexcept {

	kern_return_t kr;
	task_info_data_t tinfo;
	mach_msg_type_number_t task_info_count;
	
	task_info_count = TASK_INFO_MAX;
	kr = task_info(mach_task_self(), TASK_BASIC_INFO, (task_info_t)tinfo, &task_info_count);
	if (kr != KERN_SUCCESS) {
		return -1;
	}
	
	task_basic_info_t      basic_info;
	thread_array_t         thread_list;
	mach_msg_type_number_t thread_count;
	
	thread_info_data_t     thinfo;
	mach_msg_type_number_t thread_info_count;
	
	thread_basic_info_t basic_info_th;
	u32_t stat_thread = 0; // Mach threads
	
	basic_info = (task_basic_info_t)tinfo;
	
	// get threads in the task
	kr = task_threads(mach_task_self(), &thread_list, &thread_count);
	if (kr != KERN_SUCCESS) {
		return -1;
	}
	if (thread_count > 0)
		stat_thread += thread_count;
	
	long tot_sec = 0;
	long tot_usec = 0;
	float tot_cpu = 0;
	int j;
	
	for (j = 0; j < (int)thread_count; j++) {

		thread_info_count = THREAD_INFO_MAX;
		kr = thread_info(thread_list[j], THREAD_BASIC_INFO,
						 (thread_info_t)thinfo, &thread_info_count);
		if (kr != KERN_SUCCESS) {
			return -1;
		}
		
		basic_info_th = (thread_basic_info_t)thinfo;
		
		if (!(basic_info_th->flags & TH_FLAGS_IDLE)) {
			tot_sec = tot_sec + basic_info_th->user_time.seconds + basic_info_th->system_time.seconds;
			tot_usec = tot_usec + basic_info_th->system_time.microseconds + basic_info_th->system_time.microseconds;
			tot_cpu = tot_cpu + basic_info_th->cpu_usage / (float)TH_USAGE_SCALE;
		}
		
	} // for each thread
	
	kr = vm_deallocate(mach_task_self(), (vm_offset_t)thread_list, thread_count * sizeof(thread_t));
	assert(kr == KERN_SUCCESS);
	
	return tot_cpu;
}



bool Gr_ReportMemory(size_t *outSize, size_t *outMaxSize) noexcept {
	
	struct mach_task_basic_info info;
	mach_msg_type_number_t size = MACH_TASK_BASIC_INFO_COUNT;
	kern_return_t kerr = task_info(mach_task_self(), MACH_TASK_BASIC_INFO, (task_info_t)&info, &size);
	if (kerr == KERN_SUCCESS) {
		
		if (outSize)
			*outSize = info.resident_size;

		if (outMaxSize)
			*outMaxSize = info.resident_size_max;

		return true;
	}

	return false;
}



void Gr_CheckOpenCL() noexcept {

	cl_uint num_devices, i;
	clGetDeviceIDs(nullptr, CL_DEVICE_TYPE_ALL, 0, nullptr, &num_devices);
	
	cl_device_id *devices = (cl_device_id *)calloc(sizeof(cl_device_id), num_devices);
	clGetDeviceIDs(nullptr, CL_DEVICE_TYPE_ALL, num_devices, devices, nullptr);
	
	char buf[128];
	for (i = 0; i < num_devices; i++) {
		clGetDeviceInfo(devices[i], CL_DEVICE_NAME, 128, buf, nullptr);
		fprintf(stdout, "Device %s supports ", buf);
		
		clGetDeviceInfo(devices[i], CL_DEVICE_VERSION, 128, buf, nullptr);
		fprintf(stdout, "%s\n", buf);
	}
	
	free(devices);
}


