/*
 * IMU_ICM_42688.c
 *
 *  Created on: May 31, 2026
 *      Author: HARISH S
 */
#include "IMU_ICM_42688.h"
#include"main.h"
#include<stdio.h>

extern I2C_HandleTypeDef hi2c1;

HAL_StatusTypeDef status, D_status, P_status, R_status, C_status, G_status, A_status;

float roll  = 0;
float pitch = 0;
float yaw   = 0;

void I2C_Init_slave(){
	// Initiate the I2C and sensor registers

	D_status = HAL_I2C_IsDeviceReady(&hi2c1, SLAVE_ADDRESS , 3, 100);
	if(D_status == HAL_OK)
			printf("Device ready \t\n");
		else
			printf("some problem.... \r\n");

	uint8_t PWR_OFFSET = PWR_MGMT_OFFSET;
	P_status = HAL_I2C_Mem_Write(&hi2c1, SLAVE_ADDRESS, PWR_ADDRESS, 1, &PWR_OFFSET, 1, 100);

	if(P_status == HAL_OK)
		printf("POWER_ON.... \t\n");
	else
		printf("POWER_ON FAILED \r\n");



    uint8_t CLK_OOFSET = INTF_CONFIG1_CLK_OOFSET;
    C_status = HAL_I2C_Mem_Write(&hi2c1, SLAVE_ADDRESS, INTF_CONFIG1_ADDRESS, 1, &CLK_OOFSET, 1, 100);
	if(C_status == HAL_OK)
		printf("CLOCK DONE.... \t\n");
	else
		printf("CLOCK FAILED \r\n");


//	uint8_t FIFO_OFFSET = FIFO_CONFIG1_OFFSET;
//	status = HAL_I2C_Mem_Write(&hi2c1, SLAVE_ADDRESS, FIFO_CONFIG1_ADDRESS, 1, &FIFO_OFFSET, 1, 100);

	uint8_t GYRO_OFFSET = GYRO_CONFIG_OFFSET;
	G_status = HAL_I2C_Mem_Write(&hi2c1, SLAVE_ADDRESS, GYRO_CONFIG_ADDRESS, 1, &GYRO_OFFSET, 1, 100);
	if(G_status == HAL_OK)
		printf("GYRO DONE.... \t\n");
	else
		printf("GYRO FAILED \r\n");

	uint8_t ACCEL_offest = ACCEL_CONFIG_offest;
	A_status = HAL_I2C_Mem_Write(&hi2c1, SLAVE_ADDRESS, ACCEL_CONFIG_ADDRESS, 1, &ACCEL_offest, 1, 100);
	if(A_status == HAL_OK)
		printf("ACC DONE.... \t\n");
	else
		printf("ACC FAILED \r\n");

	printf( " I2C_INITIATED_SUCESSFULLY \r\n");
}

void Read_Data (){

	uint8_t who_data[10] = {0};
//	status = HAL_I2C_Mem_Read(&hi2c1, SLAVE_ADDRESS, WHO_AM_I, 1, who_data, 11, 100);
//	//printf("who_data: %X \r\n", who_data[0]);
//
//	//	//Read the data from sensor

	uint8_t buffer[12] = {0};
	status = HAL_I2C_Mem_Read(&hi2c1, SLAVE_ADDRESS, START_ADDRESS_DATA, 1, buffer, 14, 100);
	status = HAL_I2C_Mem_Read(&hi2c1, SLAVE_ADDRESS, TEMP_DATA1_ADDRESS, 1, buffer, 14, 100);

	int32_t ACC_RAW_X = (uint32_t)((buffer[0]<<8) | buffer[1]); //(int16_t) ((data[6] << 8) | data[7]);
	int32_t ACC_RAW_Y = (uint32_t)((buffer[2]<<8) | buffer[3]);
	int32_t ACC_RAW_Z = (uint32_t)((buffer[4]<<8) | buffer[5]);

	int32_t GYRO_RAW_X = (uint32_t)((buffer[6]<<8) | buffer[7]);
	int32_t GYRO_RAW_Y = (uint32_t)((buffer[8]<<8) | buffer[9]);
	int32_t GYRO_RAW_Z = (uint32_t)((buffer[10]<<8) | buffer[11]);
//
//	printf("G_X_6: %ld \r\n", buffer[6]);
//	printf("G_X_7: %ld \r\n", buffer[7]);
//	printf("G_Y_8: %ld \r\n", buffer[8]);
//	printf("G_Y_9: %ld \r\n", buffer[9]);
//	printf("G_Z_10: %ld \r\n", buffer[10]);
//	printf("G_Z_11: %ld \r\n", buffer[11]);
//	printf("\n");

//	printf("RAW_ACCEL_X: %d \r\n", ACC_RAW_X);
//	printf("RAW_ACCEL_Y: %d \r\n", ACC_RAW_Y);
//	printf("RAW_ACCEL_Z: %d \r\n", ACC_RAW_Z);
//	printf("RAW_GYRO_X: %ld \r\n", GYRO_RAW_X);
//	printf("RAW_GYRO_Y: %ld \r\n", GYRO_RAW_Y);
//	printf("RAW_GYRO_Z: %ld \r\n", GYRO_RAW_Z);
//	printf("\n");


	float ax = ACC_RAW_X / 8192.0f;
	float ay = ACC_RAW_Y / 8192.0f;
	float az = ACC_RAW_Z / 8192.0f;

	float gx = GYRO_RAW_X / 65.5f;
	float gy = GYRO_RAW_Y /65.5f;
	float gz = GYRO_RAW_Z / 65.5f;

	printf("acc_mag: %.2f \r\n", acc_mag);
	printf("ax: %.2f \r\n", ax);
	printf("ay: %.2f \r\n", ay);
	printf("az: %.2f \r\n", az);
	printf("gx: %.2f \r\n", gx);
	printf("gy: %.2f \r\n", gy);
	printf("gz: %.2f \r\n", gz);
	printf("\n");


}
