/***************************************************
  This is a library written for the Maxim MAX30105 Optical Smoke Detector
  It should also work with the MAX30102. However, the MAX30102 does not have a Green LED.

  These sensors use I2C to communicate, as well as a single (optional)
  interrupt line that is not currently supported in this driver.

  Written by Peter Jansen and Nathan Seidle (SparkFun)
  BSD license, all text above must be included in any redistribution.
 *****************************************************/

#include "MAX30105.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "wiringPi.h"
#include "wiringPiI2C.h"

// FIFO Registers
static const UINT8 MAX30105_FIFOWRITEPTR  =  0x04;
static const UINT8 MAX30105_FIFOOVERFLOW  =  0x05;
static const UINT8 MAX30105_FIFOREADPTR   =  0x06;
static const UINT8 MAX30105_FIFODATA      =	 0x07;

// Configuration Registers
static const UINT8 MAX30105_FIFOCONFIG      = 	0x08;
static const UINT8 MAX30105_MODECONFIG      = 	0x09;
static const UINT8 MAX30105_PARTICLECONFIG  = 	0x0A;
static const UINT8 MAX30105_LED1_PULSEAMP   = 	0x0C;
static const UINT8 MAX30105_LED2_PULSEAMP   = 	0x0D;
//static const UINT8 MAX30105_LED_PROX_AMP    = 	0x10;
static const UINT8 MAX30105_MULTILEDCONFIG1 =   0x11;
static const UINT8 MAX30105_MULTILEDCONFIG2 =   0x12;

// Part ID Registers
//static const UINT8 MAX30105_REVISIONID      =   0xFE;
//static const UINT8 MAX30105_PARTID          =   0xFF;  // Should always be 0x15. Identical to MAX30102.

static const UINT8 MAX30105_SAMPLEAVG_MASK  =	(UINT8)~0b11100000;
static const UINT8 MAX30105_SAMPLEAVG_1     = 	0x00;
static const UINT8 MAX30105_SAMPLEAVG_2     = 	0x20;
static const UINT8 MAX30105_SAMPLEAVG_4     = 	0x40;
static const UINT8 MAX30105_SAMPLEAVG_8     = 	0x60;
static const UINT8 MAX30105_SAMPLEAVG_16    = 	0x80;
static const UINT8 MAX30105_SAMPLEAVG_32    = 	0xA0;

static const UINT8 MAX30105_ROLLOVER_MASK    = 	0xEF;
static const UINT8 MAX30105_ROLLOVER_ENABLE  = 0x10;
static const UINT8 MAX30105_ROLLOVER_DISABLE = 0x00;

static const UINT8 MAX30105_A_FULL_MASK      = 	0xF0;

// Mode configuration commands (page 19)
static const UINT8 MAX30105_SHUTDOWN_MASK    = 	0x7F;
static const UINT8 MAX30105_SHUTDOWN         = 	0x80;
static const UINT8 MAX30105_WAKEUP           =  0x00;
static const UINT8 MAX30105_RESET_MASK       = 	0xBF;
static const UINT8 MAX30105_RESET            =	0x40;

static const UINT8 MAX30105_MODE_MASK        =   0xF8;
static const UINT8 MAX30105_MODE_REDONLY     = 	0x02;
static const UINT8 MAX30105_MODE_REDIRONLY   = 	0x03;
static const UINT8 MAX30105_MODE_MULTILED    = 	0x07;

// Particle sensing configuration commands (pgs 19-20)
static const UINT8 MAX30105_ADCRANGE_MASK    = 	0x9F;
static const UINT8 MAX30105_ADCRANGE_2048    = 	0x00;
static const UINT8 MAX30105_ADCRANGE_4096    = 	0x20;
static const UINT8 MAX30105_ADCRANGE_8192    = 	0x40;
static const UINT8 MAX30105_ADCRANGE_16384   =   0x60;

static const UINT8 MAX30105_SAMPLERATE_MASK  =    0xE3;
static const UINT8 MAX30105_SAMPLERATE_50    =    0x00;
static const UINT8 MAX30105_SAMPLERATE_100   =    0x04;
static const UINT8 MAX30105_SAMPLERATE_200   =    0x08;
static const UINT8 MAX30105_SAMPLERATE_400   =    0x0C;
static const UINT8 MAX30105_SAMPLERATE_800   =    0x10;
static const UINT8 MAX30105_SAMPLERATE_1000  =    0x14;
static const UINT8 MAX30105_SAMPLERATE_1600  =    0x18;
static const UINT8 MAX30105_SAMPLERATE_3200  =    0x1C;

static const UINT8 MAX30105_PULSEWIDTH_MASK  =    0xFC;
static const UINT8 MAX30105_PULSEWIDTH_69    = 	  0x00;
static const UINT8 MAX30105_PULSEWIDTH_118   = 	  0x01;
static const UINT8 MAX30105_PULSEWIDTH_215   = 	  0x02;
static const UINT8 MAX30105_PULSEWIDTH_411   = 	  0x03;

//Multi-LED Mode configuration (pg 22)
static const UINT8 MAX30105_SLOT1_MASK       =    0xF8;
static const UINT8 MAX30105_SLOT2_MASK       =    0x8F;
static const UINT8 MAX30105_SLOT3_MASK       =    0xF8;
static const UINT8 MAX30105_SLOT4_MASK       =    0x8F;

static const UINT8 SLOT_NONE                 =    0x00;
static const UINT8 SLOT_RED_LED              =    0x01;
static const UINT8 SLOT_IR_LED               =    0x02;

/*Sensor data circular buffer in MAX30102 */
sense_struct sense;

//Given a register, read it, mask it, and then set the thing
void bitMask(INT32 sensorFD, UINT8 reg, UINT8 mask, UINT8 thing)
{
  // Grab current register context
  UINT8 originalContents = wiringPiI2CReadReg8(sensorFD, reg);

  // Zero-out the portions of the register we're interested in
  originalContents = originalContents & mask;

  // Change contents
  wiringPiI2CWriteReg8(sensorFD, reg, originalContents | thing);
}

//Clears all slot assignments
void disableSlots(INT32 sensorFD) {
    wiringPiI2CWriteReg8(sensorFD, MAX30105_MULTILEDCONFIG1, 0);
    wiringPiI2CWriteReg8(sensorFD, MAX30105_MULTILEDCONFIG2, 0);
}

//Resets all points to start in a known state
void clearFIFO(INT32 sensorFD) {
    wiringPiI2CWriteReg8(sensorFD, MAX30105_FIFOWRITEPTR, 0);
    wiringPiI2CWriteReg8(sensorFD, MAX30105_FIFOOVERFLOW, 0);
    wiringPiI2CWriteReg8(sensorFD, MAX30105_FIFOREADPTR, 0);

    printf("wrPtr(%d) - ovrFlow(%d) - rdPtr(%d)\n",
            wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOWRITEPTR),
            wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOOVERFLOW),
            wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOREADPTR));
}

void softReset(INT32 sensorFD) {
    bitMask(sensorFD, MAX30105_MODECONFIG, MAX30105_RESET_MASK, MAX30105_RESET);

    // Poll for bit to clear, reset is then complete
    // Timeout after 100ms
    UINT8 count = 0;
    while (count < 50)
    {
        ++count;
        UINT8 response = wiringPiI2CReadReg8(sensorFD, MAX30105_MODECONFIG);
        if ((response & MAX30105_RESET) == 0) {
            break; //We're done!
        }

        usleep(2000); // 2 milliseconds
    }
}

// Configuration
//Setup the sensor
void sensorSetup(INT32 sensorFD, UINT8 powerLevel)
{
    softReset(sensorFD); //Reset all configuration, threshold, and data registers to POR values

    //FIFO Configuration
    //The chip will average multiple samples of same type together if you wish
    bitMask(sensorFD, MAX30105_FIFOCONFIG, MAX30105_SAMPLEAVG_MASK, MAX30105_SAMPLEAVG_4);
    bitMask(sensorFD, MAX30105_FIFOCONFIG, MAX30105_ROLLOVER_MASK, MAX30105_ROLLOVER_ENABLE);

    //Mode Configuration
    bitMask(sensorFD, MAX30105_MODECONFIG, MAX30105_MODE_MASK, MAX30105_MODE_REDIRONLY);
    activeLEDs = 2; //Used to control how many UINT8s to read from FIFO buffer

    //Particle Sensing Configuration
    bitMask(sensorFD, MAX30105_PARTICLECONFIG, MAX30105_ADCRANGE_MASK, MAX30105_ADCRANGE_4096);
    bitMask(sensorFD, MAX30105_PARTICLECONFIG, MAX30105_SAMPLERATE_MASK, MAX30105_SAMPLERATE_100);
    bitMask(sensorFD, MAX30105_PARTICLECONFIG, MAX30105_PULSEWIDTH_MASK, MAX30105_PULSEWIDTH_411);
    printf("FIFO regValue: %d - Mode regValue: %d - SpO2 regValue: %d\n",
            wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOCONFIG),
            wiringPiI2CReadReg8(sensorFD, MAX30105_MODECONFIG),
            wiringPiI2CReadReg8(sensorFD, MAX30105_PARTICLECONFIG));

    //LED Pulse Amplitude Configuration
    wiringPiI2CWriteReg8 (sensorFD, MAX30105_LED1_PULSEAMP, powerLevel);
    wiringPiI2CWriteReg8 (sensorFD, MAX30105_LED2_PULSEAMP, powerLevel);

    //Multi-LED Mode Configuration, Enable the reading of the three LEDs
    bitMask(sensorFD, MAX30105_MULTILEDCONFIG1, MAX30105_SLOT1_MASK, SLOT_RED_LED);
    bitMask(sensorFD, MAX30105_MULTILEDCONFIG1, MAX30105_SLOT2_MASK, SLOT_IR_LED << 4);
    printf("LED1 powerLevel: %d - LED2 powerLevel: %d - MultiLED regValue: %d\n",
            wiringPiI2CReadReg8(sensorFD, MAX30105_LED1_PULSEAMP),
            wiringPiI2CReadReg8(sensorFD, MAX30105_LED2_PULSEAMP),
            wiringPiI2CReadReg8(sensorFD, MAX30105_MULTILEDCONFIG1));

    clearFIFO(sensorFD); //Reset the FIFO before we begin checking the sensor
}

//Tell caller how many samples are available
UINT32 available(void)
{
  return (sense.head - sense.tail);
}

//Report the most recent red value
UINT32 getRed(INT32 sensorFD)
{
  //Check the sensor for new data for 250ms
  if(safeCheck(sensorFD, 250))
    return (sense.red);
  else
    return(0); //Sensor failed to find new data
}

//Report the most recent IR value
UINT32 getIR(INT32 sensorFD)
{
  //Check the sensor for new data for 250ms
  if(safeCheck(sensorFD, 250))
    return (sense.IR);
  else
    return(0); //Sensor failed to find new data
}

//Advance the tail
void nextSample(void)
{
  if(available()) //Only advance the tail if new data is available
  {
    sense.tail++;
    if (sense.tail == 32) {
        sense.tail = 0;
    }
  }
}

//Read the FIFO Write Pointer
UINT8 getWritePointer(INT32 sensorFD) {
  return (wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOWRITEPTR));
}

//Read the FIFO Read Pointer
UINT8 getReadPointer(INT32 sensorFD) {
  return (wiringPiI2CReadReg8(sensorFD, MAX30105_FIFOREADPTR));
}

//Polls the sensor for new data
//Call regularly
//If new data is available, it updates the head and tail in the main struct
//Returns number of new samples obtained
UINT16 check(INT32 sensorFD)
{
    UCHAR wrBuf[10];
    //Read register FIFO_DATA in (3-byte * number of active LED) chunks
    //Until FIFO_RD_PTR = FIFO_WR_PTR
    INT32 numberOfSamples = 0;

    UINT8 readPointer = getReadPointer(sensorFD);
    UINT8 writePointer = getWritePointer(sensorFD);

  //Do we have new data?
  if (readPointer != writePointer)
  {
    //Calculate the number of readings we need to get from sensor
    numberOfSamples = writePointer - readPointer;
    if (numberOfSamples < 0) {
        numberOfSamples += 32; //Wrap condition
    }

    //We now have the number of readings, now calc bytes to read
    int bytesLeftToRead = numberOfSamples * 6;

    //We may need to read as many as 288 bytes so we read in blocks no larger than I2C_BUFFER_LENGTH
    while (bytesLeftToRead > 0)
    {
      int toGet = bytesLeftToRead;
      if (toGet >= I2C_BUFFER_LENGTH)
      {
        //If toGet is 32 this is bad because we read 6 bytes (Red+IR * 3 = 6) at a time
        //32 % 6 = 2 left over. We don't want to request 32 bytes, we want to request 30.
        toGet = 30;
      }

      bytesLeftToRead -= toGet;
      while (toGet > 0)
      {
        sense.head++; //Advance the head of the storage struct
        if (sense.head == 32) {
            sense.head = 0;
        }

        UINT8 temp[4];
        UINT32 tempLong;

        wrBuf[0] = 0x07;                               // this is the register we wish to read from
        if ((write(sensorFD, wrBuf, 1)) != 1) {        // Send register to read from
            printf("check363 ::: Error writing to i2c slave\n");
            exit(1);
        }
        usleep(5000);

        if (read(sensorFD, wrBuf, 6) != 6) {           // Read back data into buf[]
            printf("check369 ::: Unable to read from slave\n");
            exit(1);
        }

        //Burst read three bytes - RED
        temp[3] = 0;
        temp[2] = wrBuf[0];
        temp[1] = wrBuf[1];
        temp[0] = wrBuf[2];

        //Convert array to long
        memcpy(&tempLong, temp, sizeof(tempLong));
        tempLong &= 0x3FFFF; //Zero out all but 18 bits

        sense.red = tempLong;

        if (activeLEDs > 1)
        {
          //Burst read three more bytes - IR
          temp[3] = 0;
          temp[2] = wrBuf[3];
          temp[1] = wrBuf[4];
          temp[0] = wrBuf[5];

          //Convert array to long
          memcpy(&tempLong, temp, sizeof(tempLong));
          tempLong &= 0x3FFFF; //Zero out all but 18 bits

          sense.IR = tempLong;
        }
//        printf("check426 ::: circBufIndex(%d) --> senseRed: %d - senseIR: %d\n",
//                sense.head, sense.red, sense.IR);

        toGet -= activeLEDs * 3;
      }
    } //End while (bytesLeftToRead > 0)
  } //End readPtr != writePtr

  return (numberOfSamples); //Let the world know how much new data we found
}

//Check for new data but give up after a certain amount of time
//Returns true if new data was found
//Returns false if new data was not found
BOOLEAN safeCheck(INT32 sensorFD, UINT8 maxTimeToCheck)
{
    UINT8 count = 0;

    while(1)
    {
        count++;

        if (count >= maxTimeToCheck) {
            return(FALSE);
        }

        if(check(sensorFD)) {
            //We found new data!
            return(TRUE);
        }

        usleep(1000);
    }
}
