#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#define DHT20_I2C_ADDR (0x38 << 1)

void dht20_init(void);
void dht20_update_task(void);

#endif /* INC_DHT20_H_ */
