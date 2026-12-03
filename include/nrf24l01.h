#ifndef NRF24L01_H
#define NRF24L01_H

#include <Arduino.h>

#define NRF_CSN D2
#define NRF_CE D3
#define NRF_IRQ D4

// Register addresses
#define NRF_REG_CONFIG      0x00
#define NRF_REG_EN_AA       0x01
#define NRF_REG_EN_RXADDR   0x02
#define NRF_REG_SETUP_AW    0x03
#define NRF_REG_SETUP_RETR  0x04
#define NRF_REG_RF_CH       0x05
#define NRF_REG_RF_SETUP    0x06
#define NRF_REG_STATUS      0x07
#define NRF_REG_RX_ADDR_PO  0x0A
#define NRF_REG_TX_ADDR     0x10
#define NRF_REG_FIFO_STATUS 0x17

// commands
#define NRF_CMD_FLUSH_TX 0xE1
#define NRF_CMD_FLUSH_RX 0xE2

// CONFIG register bit masks
#define NRF_CONFIG_EN_CRC (1<< 3)
#define NRF_CONFIG_CRCP (1 << 2)
#define NRF_CONFIG_PWR_UP (1 << 1)
#define NRF_CONFIG_PRIM_RX (1 << 0)

#define NRF_FIFO_TX_EMPTY (1 << 4)
#define NRF_FIFO_TX_FULL  (1 << 5)
#define NRF_FIFO_RX_EMPTY (1 << 0)
#define NRF_FIFO_RX_FULL  (1 << 1)

// Driver funstions
void nrf_init(void);
uint8_t spi_transfer_byte(uint8_t data);
uint8_t nrf_read_status(void);
uint8_t nrf_read_register(uint8_t reg);
void nrf_write_register(uint8_t reg, uint8_t value);

void nrf_set_tx_mode(void);
void nrf_set_rx_mode(void);

void nrf_ce_enable(void);
void nrf_ce_disable(void);
void nrf_power_up(void);
void nrf_standby(void);
void nrf_start_rx(void);
void nrf_start_tx(void);
void nrf_write_payload(const uint8_t *data, uint8_t length);
void nrf_flush_tx(void);
void nrf_flush_rx(void);
void nrf_clear_status_flags(uint8_t flags);
extern volatile bool nrf_irq_fired;
void nrf_irq_handler(void);

#endif