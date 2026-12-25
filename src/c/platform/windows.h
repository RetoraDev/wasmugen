#ifndef MUGEN_WINDOWS_H
#define MUGEN_WINDOWS_H

#include "win32_compat.h"

#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((void *)(long)-1)
#endif

#ifndef S_OK
#define S_OK ((long)0)
#define E_FAIL ((long)0x80004005)
#endif

#endif