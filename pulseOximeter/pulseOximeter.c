/*
 ============================================================================
 Name        : pulseOximeter.c
 Author      : kthaore
 Version     : v0.1
 Copyright   : 2019
 Description : pulse oximeter application based on raspberry pi
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>
#include <linux/i2c-dev.h>
#include "debug.h"
#include "MAX30105.h"
#include "wiringPi.h"
#include "wiringPiI2C.h"
#include "spo2_algorithm.h"
#include "htmlgen.h"

#define SENSOR_DEVICE_I2C_ADDRESS (0x57) // MAX30102 I2C device address

UINT32 irBuffer[100];   //infrared LED sensor data
UINT32 redBuffer[100];  //red LED sensor data

INT32 bufferLength;     //data length
INT32 spo2;             //SPO2 value
INT32 heartRate;        //heart rate value
BOOLEAN validSPO2;      //indicator to show if the SPO2 calculation is valid
BOOLEAN validHeartRate; //indicator to show if the heart rate calculation is valid

/***********************************************************************
 * main function.
 ***********************************************************************/
int main(int argc, char *argv[]) {
    UINT8 loopIndex;
    /* Initialize rpi GPIO pins and I2C engine */
    INT32 sensorFD;
    INT32 ret;
    time_t currentTime;
    CHAR *currentTimeStr;

    /* Initialize the raspberry Pi for I2C operation */
    sensorFD = open("/dev/i2c-1", O_RDWR);
    if (sensorFD < 0) {
        printf("Failed to open i2c bus /dev/i2c-1\n");
        printf("max30102 sensorFD: %d", sensorFD);
        exit(1);
    }

    if (ioctl(sensorFD, I2C_SLAVE, SENSOR_DEVICE_I2C_ADDRESS) < 0) {
        printf("ioctl for I2c slave device failed");
    }

    UINT8 ledBrightness = 99; //Options: 0=Off to 255=50mA
    /* Configure the MAX30102 sensor for desired functionality */
    sensorSetup(sensorFD, ledBrightness);

    /* Open connection to mysql database on the cloud */
    sqlDbOpen();
    ret = readClientDetails();

    while (1) {
        printf("Calculating vital signs ...\n");

        bufferLength = 100; //buffer length of 100 stores 4 seconds of samples running at 25sps
        for (loopIndex = 0; loopIndex < bufferLength; loopIndex++) {
            redBuffer[loopIndex] = 0;
            irBuffer[loopIndex] = 0;
        }

        /* read the first 100 samples, and determine the signal range */
        for (loopIndex = 0; loopIndex < bufferLength; loopIndex++) {
            while (available() == FALSE) {
                //do we have new data?
                check(sensorFD); //Check the sensor for new data
            }

            redBuffer[loopIndex] = getRed(sensorFD);
            irBuffer[loopIndex] = getIR(sensorFD);
            nextSample(); //We're finished with this sample so move to next sample
        }

        //calculate heart rate and SpO2 after first 100 samples (first 4 seconds of samples)
//        maxim_heart_rate_and_oxygen_saturation(irBuffer, bufferLength,
//                redBuffer, &spo2, &validSPO2, &heartRate, &validHeartRate);
//        printf("Calculated SpO2: %d - Calculated HeartRate: %d\n",
//                spo2, heartRate);

        /*read the sensor data on I2C interface */
        //dumping the first 25 sets of samples in the memory and shift the last 75 sets of samples to the top
        for (loopIndex = 25; loopIndex < 100; loopIndex++) {
            redBuffer[loopIndex - 25] = redBuffer[loopIndex];
            irBuffer[loopIndex - 25] = irBuffer[loopIndex];
        }

        //take 25 sets of samples before calculating the heart rate.
        for (loopIndex = 75; loopIndex < 100; loopIndex++) {
            while (available() == FALSE) {
                //do we have new data?
                check(sensorFD); //Check the sensor for new data
            }

            redBuffer[loopIndex] = getRed(sensorFD);
            irBuffer[loopIndex] = getIR(sensorFD);
            nextSample(); // move to next sample
        }

        //After gathering 25 new samples recalculate HR and SP02
        maxim_heart_rate_and_oxygen_saturation(irBuffer, bufferLength,
                redBuffer, &spo2, &validSPO2, &heartRate, &validHeartRate);
        /* get current time from system clock */
        currentTime = time(NULL);

        /* Update vitalSigns dashboard on the device's hosted web page */
        HtmlGen(spo2, heartRate, ctime(&currentTime));
        /* Update vital signs record to SQL database on the cloud */
        writeVitalSignsRecord(heartRate, spo2);

        printf("Calculated SpO2: %d percent - Calculated HeartRate: %d bpm\n",
                spo2, heartRate);
    }

    /* Close connection to mysql database on the cloud */
    CloseMySql();

    return EXIT_SUCCESS;
}

