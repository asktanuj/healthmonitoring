/**********************************************************************************************
 * File name:   debug.c
 * Description:
 *
 * Created on:  04-Feb-2019
 * Author:      Tanuj Sharma
 * Group:       Pune Achievers Group-1
 *
 * Copyright@   2019
 *              BITS IOT Program
 *********************************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "debug.h"

UINT8 DebugLevel = 3;

void DebugLog(
    ERR_SEVERITY_ENUM severity,
    ERR_NUM_ENUM errNum,
    const CHAR *fileName,
    UINT32 lineNum,
    const CHAR *format,
    ...)
{
    CHAR buf[512];
    /* printf() and friends don't include the \0 in their return, so -1 */
    size_t bufRemaining = sizeof(buf) - 1;
    va_list list;

    bufRemaining -= snprintf(buf, bufRemaining, "%i  %i  %s@%d: ",
                             severity, errNum, fileName, lineNum);
    /* Now process and print the variable arguments */
    va_start(list, format);
    bufRemaining -= vsnprintf(&buf[strlen(buf)], bufRemaining, format, list);
    va_end(list);
    puts(buf);
    fflush(stdout); /* flush it out! */
}


void PrintToHtml(
    FILE *pFptr,
    const CHAR *format,
    ...)
{
    CHAR buf[512];
    /* printf() and friends don't include the \0 in their return, so -1 */
    size_t bufRemaining = sizeof(buf) - 1;
    va_list list;

    /* Now process and print the variable arguments */
    va_start(list, format);
    bufRemaining = vsnprintf(&buf[0], bufRemaining, format, list);
    va_end(list);
    buf[bufRemaining] = '\0';
    fprintf(pFptr, "%s\n", buf);
}

