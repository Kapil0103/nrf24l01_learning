
#include <Arduino.h>
#include "nrf24l01.h"

void setup()
{
    Serial.begin(115200);
    delay(2000);

    while (!Serial)
    {
        delay(10);
    }

    Serial.println("XIAO nrf52840 ready");

    nrf_init();

    uint8_t status = nrf_read_status();

    Serial.print("STATUS: 0x");
    Serial.println(status, HEX);

    nrf_write_register(0x05, 0x4C);

    uint8_t channel = nrf_read_register(0x05);

    Serial.print("RF_CH: 0x");
    Serial.println(channel, HEX);
}

void loop()
{
}
