/**********************************************************************************************
 * File name:   global.h
 * Description:
 *
 * Created on:  04-Feb-2019
 * Author:      Tanuj Sharma
 * Group:       Pune Achievers Group-1
 *
 * Copyright@   2019
 *              BITS IOT Program
 *********************************************************************************************/

#ifndef GLOBAL_H_
#define GLOBAL_H_

#include <stdlib.h>
#include <time.h>

typedef unsigned char  UINT8;
typedef signed char    INT8;
typedef unsigned char  UCHAR;
typedef char           CHAR;
typedef int            INT;
typedef int            INT32;
typedef unsigned int   UINT32;
typedef unsigned int   UINT;
typedef unsigned short UINT16;
typedef short          INT16;
typedef unsigned long  UINT64;
typedef long           INT64;
typedef long           LONG;
typedef float          FLOAT32;
typedef double         FLOAT64;
typedef unsigned char  BOOLEAN;
typedef int            SIG_NUM;

#define TRUE          (1)
#define FALSE         (0)

#define READ_TIME_OUT_IN_SECS          (30)

#define UID_BYTES   (4)

typedef struct {
    union {
        UCHAR   rfid_tag[UID_BYTES];
        UINT32  ui_rfid_tag;
    };
    UINT32  detectionTime;
} __attribute__ ((__packed__)) SENSOR_DATA;


#define DUMPCORE() (abort())
#define exit(x)                            \
do {                                       \
    if ((x) == EXIT_FAILURE) {             \
        DUMPCORE();                        \
    }                                      \
    else {                                 \
        exit(x);                           \
    }                                      \
} while(0)

#endif /* GLOBAL_H_ */
