//==============================================================================
// File        : i2c_reg_test.c
// Description : Auto-generated register read/write test
//==============================================================================

#include "peripheral.h"

//------------------------------------------------------------------------
// Register base address / offset / width / mask defines
//------------------------------------------------------------------------
//#define I2C_BASE_ADDR 0x0008_4000

//#define I2C_CTRL_OFFSET 0x0000  // RW, 4-bit, Starts an I²C transaction. Hardware clears this bit automatically after the transaction starts.
#define I2C_CTRL_OFFSET_WIDTH 4
#define I2C_CTRL_OFFSET_MASK 0x0000000F

//#define I2C_SLV_ADDR_OFFSET 0x0004  // RW, 7-bit, Stores the 7-bit I²C slave address.
#define I2C_SLV_ADDR_OFFSET_WIDTH 7
#define I2C_SLV_ADDR_OFFSET_MASK 0x0000007F

//#define I2C_REG_ADDR_OFFSET 0x0008  // RW, 8-bit, Stores the internal register address of the target slave device.
#define I2C_REG_ADDR_OFFSET_WIDTH 8
#define I2C_REG_ADDR_OFFSET_MASK 0x000000FF

//#define I2C_DATA_IN_OFFSET 0x000C  // RW, 32-bit, Stores transmit data for I²C write operations.
#define I2C_DATA_IN_OFFSET_WIDTH 32
#define I2C_DATA_IN_OFFSET_MASK 0xFFFFFFFF

//#define I2C_DATA_OUT_OFFSET 0x0010  // RO, 32-bit, Stores received data after an I²C read transaction.
#define I2C_DATA_OUT_OFFSET_WIDTH 32
#define I2C_DATA_OUT_OFFSET_MASK 0xFFFFFFFF

//#define I2C_STATUS_OFFSET 0x0014  // RO, 3-bit, Indicates the I²C controller is busy.
#define I2C_STATUS_OFFSET_WIDTH 3
#define I2C_STATUS_OFFSET_MASK 0x00000007

//#define I2C_CLKDIV_OFFSET 0x0018  // RW, 16-bit, Programmable clock divider used to generate the I²C SCL clock.
#define I2C_CLKDIV_OFFSET_WIDTH 16
#define I2C_CLKDIV_OFFSET_MASK 0x0000FFFF

#define TEST_WR_DATA 0xA5A5A5A5

int main(void)
{
    uint32_t wdata;
    uint32_t rdata;
    uint32_t handshake_from_sv_to_c = 0;

    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }

    // I2C_CTRL_OFFSET (0x0000, RW, 4-bit) - Starts an I²C transaction. Hardware clears this bit automatically after the transaction starts.
    wdata = TEST_WR_DATA;
    mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, wdata);
    rdata = mmio_read(I2C_BASE_ADDR + I2C_CTRL_OFFSET);
    if ((rdata & I2C_CTRL_OFFSET_MASK) != (wdata & I2C_CTRL_OFFSET_MASK)-1) {
        error_print(57005);
    }
    info_print(rdata & I2C_CTRL_OFFSET_MASK);

    // I2C_SLV_ADDR_OFFSET (0x0004, RW, 7-bit) - Stores the 7-bit I²C slave address.
    wdata = TEST_WR_DATA;
    mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, wdata);
    rdata = mmio_read(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET);
    if ((rdata & I2C_SLV_ADDR_OFFSET_MASK) != (wdata & I2C_SLV_ADDR_OFFSET_MASK)) {
        error_print(57005);
    }
    info_print(rdata & I2C_SLV_ADDR_OFFSET_MASK);

    // I2C_REG_ADDR_OFFSET (0x0008, RW, 8-bit) - Stores the internal register address of the target slave device.
    wdata = TEST_WR_DATA;
    mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, wdata);
    rdata = mmio_read(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET);
    if ((rdata & I2C_REG_ADDR_OFFSET_MASK) != (wdata & I2C_REG_ADDR_OFFSET_MASK)) {
        error_print(57005);
    }
    info_print(rdata & I2C_REG_ADDR_OFFSET_MASK);

    // I2C_DATA_IN_OFFSET (0x000C, RW, 32-bit) - Stores transmit data for I²C write operations.
    wdata = TEST_WR_DATA;
    mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, wdata);
    rdata = mmio_read(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET);
    if ((rdata & I2C_DATA_IN_OFFSET_MASK) != (wdata & I2C_DATA_IN_OFFSET_MASK)) {
        error_print(57005);
    }
    info_print(rdata & I2C_DATA_IN_OFFSET_MASK);

    // I2C_DATA_OUT_OFFSET (0x0010, RO, 32-bit) - Stores received data after an I²C read transaction.
    rdata = mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);
    info_print(rdata & I2C_DATA_OUT_OFFSET_MASK);

    // I2C_STATUS_OFFSET (0x0014, RO, 3-bit) - Indicates the I²C controller is busy.
    rdata = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
    info_print(rdata & I2C_STATUS_OFFSET_MASK);

    // I2C_CLKDIV_OFFSET (0x0018, RW, 16-bit) - Programmable clock divider used to generate the I²C SCL clock.
    wdata = TEST_WR_DATA;
    mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET, wdata);
    rdata = mmio_read(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET);
    if ((rdata & I2C_CLKDIV_OFFSET_MASK) != (wdata & I2C_CLKDIV_OFFSET_MASK)) {
        error_print(57005);
    }
    info_print(rdata & I2C_CLKDIV_OFFSET_MASK);

    send_handshake_to_sv();
    return 0;
}
