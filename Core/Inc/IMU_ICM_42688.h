/*
 * IMU_ICM_42688.h
 *
 *  Created on: May 31, 2026
 *      Author: HARISH S
 */

#ifndef INC_IMU_ICM_42688_H_
#define INC_IMU_ICM_42688_H_
//
//#define SLAVE_ADDRESS (0x68<<1)
//#define WHO_AM_I (0x75)
//
//#define PWR_ADDRESS (0x4E)
//#define PWR_MGMT_OFFSET (0x1F)
//
//#define DEVICE_CONFIG_ADDRESS (0x11)
//#define DEVICE_CONFIG_OFFSET (1<<0)
//
//#define GYRO_CONFIG_ADDRESS (0x4f)
//#define GYRO_CONFIG_OFFSET (0xE1)
//
//#define ACCEL_CONFIG_ADDRESS (0x50)
//#define ACCEL_CONFIG_offest (3<<5)
//
//#define FIFO_CONFIG1_ADDRESS (0x5f)
//#define FIFO_CONFIG1_OFFSET (1<<4)
//
//#define START_ADDRESS_DATA (0x1F)

#define SLAVE_ADDRESS (0x68<<1)
#define WHO_AM_I (0x75)

#define DEVICE_CONFIG_ADDRESS (0x11) // soft rest BANK 0
#define DEVICE_CONFIG_OFFSET (0x01)

#define PWR_ADDRESS (0x4E)
#define PWR_MGMT_OFFSET (0x0F) // B0

#define REG_BANK_SEL (0x76)
#define REG_BANK0_SEL (0x00)
#define REG_BANK1_SEL (0x01)

#define SENSOR_CONFIG0 (0x03)
#define SENSOR_CONFIG0_OFFSET (111111<<0)

#define INTF_CONFIG1_ADDRESS (0x4D) //B0
#define INTF_CONFIG1_CLK_OOFSET (0x01)

#define TEMP_DATA1_ADDRESS (0x1D) //B0

#define GYRO_CONFIG_ADDRESS (0x4f)  //B0
#define GYRO_CONFIG_OFFSET (0x46)

#define ACCEL_CONFIG_ADDRESS (0x50) //B0
#define ACCEL_CONFIG_offest (0x46)

#define START_ADDRESS_DATA (0x1F) //B0

void I2C_Init_slave();
void Read_Data();

#endif /* INC_IMU_ICM_42688_H_ */
