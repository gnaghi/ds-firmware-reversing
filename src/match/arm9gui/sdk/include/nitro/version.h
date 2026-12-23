/* nioufw: private SDK version header. The firmware OS is pre-3.0: SDK_VERSION_MAJOR 2 disables
   SDK_THREAD_INFINITY in nitro/os/common/thread.h (16-bit OSThreadQueue, OSThreadInfo.entry[]) and the
   related branches (spi_sp.h, mutex.h...). Shadows <nitro/version.h> of the SDK for this part. */
#ifndef NITROSDK_VERSION_H_
#define NITROSDK_VERSION_H_
#define SDK_VERSION_DATE 20050101
#define SDK_VERSION_TIME 0
#define SDK_VERSION_MAJOR 2
#define SDK_VERSION_MINOR 0
#define SDK_VERSION_RELSTEP 20200   /* NitroSDK 2.0 RC2: RC3 (20301) features are newer than the firmware */
#ifndef SDK_VERSION_NUMBER
#define SDK_VERSION_NUMBER(major, minor, relstep) (((major) << 24) | ((minor) << 16) | ((relstep) << 0))
#define SDK_CURRENT_VERSION_NUMBER SDK_VERSION_NUMBER(SDK_VERSION_MAJOR, SDK_VERSION_MINOR, SDK_VERSION_RELSTEP)
#endif
#endif
