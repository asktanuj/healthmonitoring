/**********************************************************************************************
 * File name:   debug.h
 * Description:
 *
 * Created on:  04-Feb-2019
 * Author:      Tanuj Sharma
 * Group:       Pune Achievers Group-1
 *
 * Copyright@   2019
 *              BITS IOT Program
 *********************************************************************************************/

#ifndef DEBUG_H_
#define DEBUG_H_

#include "global.h"

typedef enum {  /* Enumeration for Error Severity */
    ERR_FATAL,     /* Fatal error  */
    ERR_WARNING,   /* Warning */
    ERR_INFO,      /* Information */
    ERR_DEBUG      /* Debug */
} ERR_SEVERITY_ENUM;

typedef enum {
    ERR_OK = 0,
    ERR    = -1
} ERR_NUM_ENUM;

extern UINT8 DebugLevel;

void DebugLog(
    ERR_SEVERITY_ENUM severity, ERR_NUM_ENUM errNum,
    const CHAR *fileName, UINT32 lineNum,
    const CHAR *format, ...);

void PrintToHtml(
    FILE *pFptr,
    const CHAR *format,
    ...);

#define DEBUG1(A...) do {                                      \
    if (DebugLevel >= (UINT8) 1) {                             \
        DebugLog(ERR_DEBUG, ERR_OK, __FILE__, __LINE__, A);    \
    }                                                          \
} while(0)

#define DEBUG2(A...) do {                                      \
    if (DebugLevel >= (UINT8) 2) {                             \
        DebugLog(ERR_DEBUG, ERR_OK, __FILE__, __LINE__, A);    \
    }                                                          \
} while(0)

#define ERR_WARNING_DEBUG(A...) do {                          \
    DebugLog(ERR_WARNING, ERR_OK, __FILE__, __LINE__, A);     \
} while(0)

#define ERR_FATAL_DEBUG(A...) do {                            \
    DebugLog(ERR_FATAL, ERR_OK, __FILE__, __LINE__, A);       \
} while(0)

#endif /* DEBUG_H_ */
