
#include <Arduino.h>
#include <SPI.h>
#include "nrf24l01.h"




void nrf_init(void)
{
    SPI.begin();

    pinMode(NRF_CSN, OUTPUT);
    digitalWrite(NRF_CSN, HIGH);

    pinMode(NRF_CE, OUTPUT);
    digitalWrite(NRF_CE, LOW);

    pinMode(NRF_IRQ, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(NRF_IRQ), nrf_irq_handler, FALLING);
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

void nrf_set_tx_mode(void)
{
    uint8_t config = nrf_read_register(NRF_REG_CONFIG);

    config |= NRF_CONFIG_PWR_UP;
    config &= ~NRF_CONFIG_PRIM_RX;

    nrf_write_register(NRF_REG_CONFIG, config);
}

void nrf_set_rx_mode(void)
{
    uint8_t config = nrf_read_register(NRF_REG_CONFIG);

    config |= NRF_CONFIG_PWR_UP;
    config |= NRF_CONFIG_PRIM_RX;

    nrf_write_register(NRF_REG_CONFIG, config);
}

void nrf_ce_enable(void)
{
    digitalWrite(NRF_CE, HIGH);
}

void nrf_ce_disable(void)
{
    digitalWrite(NRF_CE, LOW);
}

void nrf_power_up(void)
{
    uint8_t config = nrf_read_register(NRF_REG_CONFIG);

    config |= NRF_CONFIG_PWR_UP;

    nrf_write_register(NRF_REG_CONFIG, config);

    delay(2);
}

void nrf_standby(void)
{
    nrf_ce_disable();
}

void nrf_start_rx(void)
{
    uint8_t config = nrf_read_register(NRF_REG_CONFIG);

    config |= NRF_CONFIG_PWR_UP;
    config |= NRF_CONFIG_PRIM_RX;

    nrf_write_register(NRF_REG_CONFIG, config);
    delay(2);

    nrf_ce_enable();
}

void nrf_start_tx(void)
{
    uint8_t config = nrf_read_register(NRF_REG_CONFIG);

    config |= NRF_CONFIG_PWR_UP;
    config &= ~NRF_CONFIG_PRIM_RX;

    nrf_write_register(NRF_REG_CONFIG, config);
    delay(2);

    nrf_ce_enable();
    delayMicroseconds(15);
    nrf_ce_disable();
}

void nrf_write_payload(const uint8_t *data, uint8_t length)
{
    digitalWrite(NRF_CSN, LOW);

    spi_transfer_byte(0xA0);

    for (uint8_t i = 0; i < length; i++)
    {
        spi_transfer_byte(data[i]);
    }

    digitalWrite(NRF_CSN, HIGH);
}

void nrf_flush_tx(void)
{
    digitalWrite(NRF_CSN, LOW);
    spi_transfer_byte(NRF_CMD_FLUSH_TX);
    digitalWrite(NRF_CSN, HIGH);
}

void nrf_flush_rx(void)
{
    digitalWrite(NRF_CSN, LOW);
    spi_transfer_byte(NRF_CMD_FLUSH_RX);
    digitalWrite(NRF_CSN, HIGH);
}

void nrf_clear_status_flags(uint8_t flags)
{
    nrf_write_register(NRF_REG_STATUS, flags);
}

volatile bool nrf_irq_fired = false;
void nrf_irq_handler(void)
{
    nrf_irq_fired = true;
}