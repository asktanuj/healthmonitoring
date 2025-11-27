/*************************************************** 
 This is a library written for the Maxim MAX30105 Optical Smoke Detector
 It should also work with the MAX30102. However, the MAX30102 does not have a Green LED.

 These sensors use I2C to communicate, as well as a single (optional)
 interrupt line that is not currently supported in this driver.
 
 Written by Peter Jansen and Nathan Seidle (SparkFun)
 BSD license, all text above must be included in any redistribution.
 *****************************************************/

#pragma once

#if (ARDUINO >= 100)
 #include "Arduino.h"
#else
// #include "WProgram.h"
#endif
#include "global.h"
//#include <Wire.h>

#define MAX30105_ADDRESS          0x57 //7-bit I2C Address
//Note that MAX30102 has the same I2C address and Part ID
#define I2C_CIRC_BUF_DEPTH   (32)

#define I2C_SPEED_STANDARD        100000
#define I2C_SPEED_FAST            400000

//Define the size of the I2C buffer based on the platform the user has
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)

  //I2C_BUFFER_LENGTH is defined in Wire.H
  #define I2C_BUFFER_LENGTH BUFFER_LENGTH

#elif defined(__SAMD21G18A__)

  //SAMD21 uses RingBuffer.h
  #define I2C_BUFFER_LENGTH SERIAL_BUFFER_SIZE

#else

  //The catch-all default is 32
  #define I2C_BUFFER_LENGTH 32

#endif

//class MAX30105 {
// public:
//  MAX30105(void);

//  BOOLEAN begin(TwoWire &wirePort = Wiresss, uint32_t i2cSpeed = I2C_SPEED_STANDARD, uint8_t i2caddr = MAX30105_ADDRESS);

  UINT32 getRed(INT32 sensorFD); //Returns immediate red value
  UINT32 getIR(INT32 sensorFD); //Returns immediate IR value
  BOOLEAN safeCheck(INT32 sensorFD, UINT8 maxTimeToCheck); //Given a max amount of time, check for new data

  // Configuration
  void softReset();
  void shutDown(); 
  void wakeUp(); 

  void setLEDMode(UINT8 mode);

  void setADCRange(UINT8 adcRange);
  void setSampleRate(UINT8 sampleRate);
  void setPulseWidth(UINT8 pulseWidth);

  void setPulseAmplitudeRed(UINT8 value);
  void setPulseAmplitudeIR(UINT8 value);
  void setPulseAmplitudeGreen(UINT8 value);
  void setPulseAmplitudeProximity(UINT8 value);

  void setProximityThreshold(UINT8 threshMSB);

  //Multi-led configuration mode (page 22)
  void enableSlot(UINT8 slotNumber, UINT8 device); //Given slot number, assign a device to slot
  void disableSlots(INT32 sensorFD);
  
  // Data Collection

  //Interrupts (page 13, 14)
  UINT8 getINT1(void); //Returns the main interrupt group
  UINT8 getINT2(void); //Returns the temp ready interrupt
  void enableAFULL(INT32 sensorFD); //Enable/disable individual interrupts
  void disableAFULL(INT32 sensorFD);
  void enableDATARDY(INT32 sensorFD);
  void disableDATARDY(INT32 sensorFD);
  void enableALCOVF(INT32 sensorFD);
  void disableALCOVF(INT32 sensorFD);
  void enablePROXINT(INT32 sensorFD);
  void disablePROXINT(INT32 sensorFD);
  void enableDIETEMPRDY(INT32 sensorFD);
  void disableDIETEMPRDY(INT32 sensorFD);

  //FIFO Configuration (page 18)
  void setFIFOAverage(UINT8 samples);
  void enableFIFORollover();
  void disableFIFORollover();
  void setFIFOAlmostFull(UINT8 samples);
  
  //FIFO Reading
  UINT16 check(INT32 sensorFD); //Checks for new data and fills FIFO
  UINT32 available(void); //Tells caller how many new samples are available (head - tail)
  void nextSample(void); //Advances the tail of the sense array
  UINT32 getFIFORed(void); //Returns the FIFO sample pointed to by tail
  UINT32 getFIFOIR(void); //Returns the FIFO sample pointed to by tail
  UINT32 getFIFOGreen(void); //Returns the FIFO sample pointed to by tail

  UINT8 getWritePointer(INT32 sensorFD);
  UINT8 getReadPointer(INT32 sensorFD);
  void clearFIFO(INT32 sensorFD); //Sets the read/write pointers to zero

  //Proximity Mode Interrupt Threshold
  void setPROXINTTHRESH(UINT8 val);

  // Die Temperature
  float readTemperature();
  float readTemperatureF();

  // Detecting ID/Revision
  UINT8 getRevisionID();
  UINT8 readPartID();

  // Setup the IC with user selectable settings
  extern void sensorSetup(INT32 sensorFD, UINT8 powerLevel);

  // Low-level I2C communication
  UINT8 readRegister8(UINT8 address, UINT8 reg);
  void writeRegister8(UINT8 address, UINT8 reg, UINT8 value);

  UINT8 _i2caddr;

  //activeLEDs is the number of channels turned on, and can be 1 to 3. 2 is common for Red+IR.
  UINT8 activeLEDs; //Gets set during setup. Allows check() to calculate how many bytes to read from FIFO
  UINT8 revisionID;

  void readRevisionID();
  void bitMask(INT32 sensorFD, UINT8 reg, UINT8 mask, UINT8 thing);
 
   #define STORAGE_SIZE 4 //Each long is 4 bytes so limit this to fit on your micro
  typedef struct Record
  {
    UINT32 red;
    UINT32 IR;
    UINT32 head;
    UINT32 tail;
  } sense_struct; //This is our circular buffer of readings from the sensor
