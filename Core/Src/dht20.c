#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

static DHT20_Data_t sensor_data = {0.0f, 0.0f, 0};

static uint8_t dht20_calc_crc8(const uint8_t *data, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x80) {
                crc = (uint8_t)((crc << 1) ^ 0x31);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

uint8_t dht20_init(void) {
    uint8_t status = 0;
    uint8_t cmd_status = 0x71;

    HAL_Delay(100);

    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, &cmd_status, 1, 20) != HAL_OK) {
        return 0;
    }
    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status, 1, 20) != HAL_OK) {
        return 0;
    }

    if ((status & 0x18) != 0x18) {
        uint8_t reset_regs[3] = {0x1B, 0x1C, 0x1E};
        for (uint8_t i = 0; i < 3; i++) {
            uint8_t tx[3] = {reset_regs[i], 0x00, 0x00};
            HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, tx, 3, 20);
        }
        HAL_Delay(10);
    }

    return 1;
}

void dht20_trigger_measure(void) {
    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, cmd, 3, 10) != HAL_OK) {
        sensor_data.is_valid = 0;
    }
}

void dht20_read_result(void) {
    uint8_t rx[7] = {0};

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx, 7, 15) != HAL_OK) {
        sensor_data.is_valid = 0;
        return;
    }

    if ((rx[0] & 0x80) != 0) {
        return;
    }

    if (dht20_calc_crc8(rx, 6) != rx[6]) {
        sensor_data.is_valid = 0;
        return;
    }

    uint32_t raw_humi = ((uint32_t)rx[1] << 12) | ((uint32_t)rx[2] << 4) | ((uint32_t)rx[3] >> 4);
    uint32_t raw_temp = (((uint32_t)rx[3] & 0x0FU) << 16) | ((uint32_t)rx[4] << 8) | (uint32_t)rx[5];

    sensor_data.humidity    = ((float)raw_humi / 1048576.0f) * 100.0f;
    sensor_data.temperature = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;
    sensor_data.is_valid    = 1;
}

DHT20_Data_t dht20_get_data(void) {
    return sensor_data;
}
