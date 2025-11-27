/**********************************************************************************************
 * File name:   htmlgen.c
 * Description:
 *
 * Created on:  04-March-2019
 * Author:      Kartik Thaore
 * Group:       Pune Achievers Group-1
 *
 * Copyright@   2019
 *              BITS IOT Program
 *********************************************************************************************/
#include <my_global.h>
#include <mysql.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "debug.h"
#include "global.h"

#define HTML_TITLE          "BITS IOT 2019 - BillBoard"
#define HTML_FILE_NAME      "/var/www/html/index.html"

MYSQL *pMysql = NULL;
#define MYSQL_HOST     "rds-mysql-puneachiever1.chykqdvd8ieu.ap-south-1.rds.amazonaws.com"

#define BUFFER_SIZE               (1024)

/***********************************************************
 * readClientDetails
 **********************************************************/
void sqlDbOpen(void)
{

    if (pMysql == NULL) {
        if ((pMysql = mysql_init(NULL)) == NULL) {
            ERR_FATAL_DEBUG("mysql_init() failed (%s)", mysql_error(pMysql));
            exit(EXIT_FAILURE);
        }

        if (mysql_real_connect(pMysql,
                               MYSQL_HOST,
                               "kthaore",
                               "abcd1234",
                               "bitsiot",
                               3306,
                               NULL,
                               0) ==  NULL) {
            ERR_FATAL_DEBUG("mysql_real_connect() failed (%s)", mysql_error(pMysql));
            mysql_close(pMysql);
            exit(EXIT_FAILURE);
        }
    }
}


/***********************************************************
 * readClientDetails
 **********************************************************/
INT32 readClientDetails()
{
    INT32 retVal = 0;

    CHAR *pMySqlStmnt;
    INT num_fields;
    MYSQL_ROW row;

    if (asprintf(&pMySqlStmnt, "SELECT * FROM vitalSigns") < 0) {
        ERR_FATAL_DEBUG("asprintf() failed (%s)", strerror(errno));
        mysql_close(pMysql);
        exit(EXIT_FAILURE);
    }

    if (mysql_query(pMysql, pMySqlStmnt)) {
        ERR_FATAL_DEBUG("mysql_query() failed (%s)", mysql_error(pMysql));
        mysql_close(pMysql);
        free(pMySqlStmnt);
        exit(EXIT_FAILURE);
    }
    free(pMySqlStmnt);

    MYSQL_RES *pResult = mysql_store_result(pMysql);
    if (pResult == NULL) {
        ERR_FATAL_DEBUG("mysql_store_result() failed (%s)", mysql_error(pMysql));
        mysql_close(pMysql);
        exit(EXIT_FAILURE);
    }

    num_fields = mysql_num_fields(pResult);

    while ((row = mysql_fetch_row(pResult))) {
        for (int i = 0; i < num_fields; i++) {
            DEBUG1("%s", row[i]);            
            retVal = 1;
        }
    }

    mysql_free_result(pResult);

    return retVal;
}

/***********************************************************
 * readClientDetails
 **********************************************************/
void writeVitalSignsRecord(UINT32 heartRate, UINT32 SpO2)
{
    CHAR *pMySqlStmnt;

    if (asprintf(&pMySqlStmnt, "INSERT INTO vitalSigns VALUES (%d, %d, Now())",
            heartRate, SpO2) < 0) {
        ERR_FATAL_DEBUG("asprintf() failed (%s)", strerror(errno));
        mysql_close(pMysql);
        exit(EXIT_FAILURE);
    }

    if (mysql_query(pMysql, pMySqlStmnt)) {
        ERR_FATAL_DEBUG("mysql_query() failed (%s)", mysql_error(pMysql));
        mysql_close(pMysql);
        free(pMySqlStmnt);
        exit(EXIT_FAILURE);
    }
    free(pMySqlStmnt);
}

/***********************************************************
 * HtmlGen
 **********************************************************/
void HtmlGen(UINT32 SpO2, UINT32 HeartRate, CHAR *timeStampStr)
{
#define MAX_DISPLAY_MSG_LEN      (BUFFER_SIZE)
    FILE *fptr = NULL;
    CHAR displayMsg[MAX_DISPLAY_MSG_LEN];
    INT32 ret;

    snprintf(&displayMsg[0], MAX_DISPLAY_MSG_LEN - 1, " --- VitalSigns DashBoard --- ");

    fptr = fopen(HTML_FILE_NAME, "w");
    if (fptr == NULL) {
        ERR_FATAL_DEBUG("Failed to open HTML page (%s)", strerror(errno));
        exit(EXIT_FAILURE);
    }

    PrintToHtml(fptr, "<!DOCTYPE html");
    PrintToHtml(fptr, "<html>");
    PrintToHtml(fptr, "  <head>");
    PrintToHtml(fptr, "    <title>BITS IOT 2019 - PulseOximeter</title>");
    PrintToHtml(fptr, "    <meta http-equiv=\"refresh\" content=\"10\">");
    PrintToHtml(fptr, "  </head>");
    PrintToHtml(fptr, "  <body>");
    PrintToHtml(fptr, "    <h1>%s</h1>", displayMsg);
  
    PrintToHtml(fptr, "    <h2>SpO2 - %d</h2>", SpO2);
    PrintToHtml(fptr, "    <h2>HeartRate - %d</h2>", HeartRate);
    PrintToHtml(fptr, "    <h2>TimeStamp - %s</h2>", timeStampStr);

    PrintToHtml(fptr, "  </body>");
    PrintToHtml(fptr, "</html>");

    fclose(fptr);
}

/***********************************************************
 * CloseMySql
 **********************************************************/
void CloseMySql(void)
{
    mysql_close(pMysql);
}
