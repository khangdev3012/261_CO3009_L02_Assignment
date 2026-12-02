#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR_7BIT     0x38
#define DHT20_I2C_ADDR          (DHT20_I2C_ADDR_7BIT << 1)

typedef struct {
    float temperature;
    float humidity;
    uint8_t is_valid;
} DHT20_Data_t;

uint8_t dht20_init(void);
void dht20_trigger_measure(void);
void dht20_read_result(void);
DHT20_Data_t dht20_get_data(void);

#endif /* INC_DHT20_H_ */
