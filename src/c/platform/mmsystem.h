#ifndef MUGEN_MMSYSTEM_H
#define MUGEN_MMSYSTEM_H

#include <stdint.h>

typedef uint32_t MMRESULT;
typedef uint32_t MMVERSION;
#define TIMERR_NOERROR 0
#define TIME_ONESHOT 0x0000
#define TIME_PERIODIC 0x0001

#ifdef __cplusplus
extern "C" {
#endif
MMRESULT timeBeginPeriod(unsigned int period);
MMRESULT timeEndPeriod(unsigned int period);
uint32_t timeGetTime(void);
#ifdef __cplusplus
}
#endif

#endif
