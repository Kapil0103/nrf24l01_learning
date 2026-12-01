
#include <Arduino.h>
#include <SPI.h>
#include "nrf24l01.h"

#define NRF_CSN D2
#define NRF_CE D3

void nrf_init(void)
{
    SPI.begin();

    pinMode(NRF_CSN, OUTPUT);
    digitalWrite(NRF_CSN, HIGH);

    pinMode(NRF_CE, OUTPUT);
    digitalWrite(NRF_CE, LOW);
}

uint8_t spi_transfer_byte(uint8_t data)
{
    return SPI.transfer(data);
}

uint8_t nrf_read_status(void)
{
    digitalWrite(NRF_CSN, LOW);

    uint8_t received = spi_transfer_byte(0xFF);

    digitalWrite(NRF_CSN, HIGH);

    return received;
}

uint8_t nrf_read_register(uint8_t reg)
{
    digitalWrite(NRF_CSN, LOW);

    spi_transfer_byte(reg);

    uint8_t received = spi_transfer_byte(0xFF);

    digitalWrite(NRF_CSN, HIGH);

    return received;
}

void nrf_write_register(uint8_t reg, uint8_t value)
{
    digitalWrite(NRF_CSN, LOW);

    spi_transfer_byte(0x20 | (reg & 0x1F));

    spi_transfer_byte(value);

    digitalWrite(NRF_CSN, HIGH);
}
