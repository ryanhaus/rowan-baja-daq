// referenced: https://how2electronics.com/interface-bmi160-with-raspberry-pi-pico-micropython/
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <hal_led.h>
#include <hal_system.h>
#include <hal_i2c.h>

const uint16_t bmi16_i2c_addr = 0x69; // since SDO is pulled high

bool bmi160_write_register(uint8_t reg, uint8_t* payload, size_t n_bytes)
{
}

int main(void)
{
    hal_system_init();
    hal_i2c_init();

    uint8_t write_payload[] = { 0x10, 0xAA, 0xBB, 0xCC }; // Reg 0x10 + data
    uint8_t reg_addr = 0x10;
    uint8_t read_buf[3] = { 0 };

    while (true)
    {
        LED_On();
        
        // write to slave
        bool write_ok = hal_i2c_write(slave_addr, write_payload, sizeof(write_payload));
        hal_system_delay_ms(10);

        // read from slave
        bool read_ok = hal_i2c_write_read(slave_addr, &reg_addr, sizeof(reg_addr), read_buf, sizeof(read_buf));
        hal_system_delay_ms(40);

        LED_Off();

        // blink fast when ok, slow when not
        hal_system_delay_ms((write_ok || read_ok) ? 200 : 500);
    }

    return -1;
}
