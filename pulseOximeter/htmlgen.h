/*
 * htmlgen.h
 *
 *  Created on: Mar 5, 2019
 *      Author: kthaore
 */

#ifndef SRC_HTMLGEN_H_
#define SRC_HTMLGEN_H_

extern void sqlDbOpen(void);
extern INT32 readClientDetails();
extern void writeVitalSignsRecord(UINT32 heartRate, UINT32 SpO2);
extern void HtmlGen(UINT32 SpO2, UINT32 HeartRate, CHAR *timeStampStr);
void CloseMySql(void);

#endif /* SRC_HTMLGEN_H_ */
