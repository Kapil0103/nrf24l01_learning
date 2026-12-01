#ifndef NRF24L01_H
#define NRF24L01_H

#include <Arduino.h>

void nrf_init(void);

uint8_t spi_transfer_byte(uint8_t data);
uint8_t nrf_read_status(void);
uint8_t nrf_read_register(uint8_t reg);
void nrf_write_register(uint8_t reg, uint8_t value);

#endif 