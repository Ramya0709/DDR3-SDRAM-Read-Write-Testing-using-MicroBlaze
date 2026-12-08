/*
 * ddr3_rw_simple.c
 * Basic DDR3 write / read / verify for MicroBlaze on the KC705 (XC7K325T).
 *
 * Path: MicroBlaze M_AXI_DP -> AXI SmartConnect -> MIG 7 Series -> DDR3
 * Output: AXI UART Lite, 115200 8N1
 *
 * Linker script: keep all sections in local BRAM (not DDR3).
 */

#include "xil_io.h"       /* Xil_Out32(), Xil_In32() */
#include "xil_printf.h"   /* xil_printf()            */
#include "xil_types.h"    /* u32, UINTPTR            */

/* DDR3 base address from the Vivado Address Editor (mig_7series_0). */
#define DDR3_BASE   0x80000000U

#define NUM_WORDS   5

int main(void)
{
    /* DDR3 addresses to test (base + offset). */
    const UINTPTR addr[NUM_WORDS] = {
        DDR3_BASE + 0x00000000U,
        DDR3_BASE + 0x00000004U,
        DDR3_BASE + 0x00001000U,
        DDR3_BASE + 0x00100000U,
        DDR3_BASE + 0x10000000U
    };

    /* Predefined data written to the addresses above. */
    const u32 data[NUM_WORDS] = {
        0x12345678U,
        0xDEADBEEFU,
        0xAAAAAAAAU,
        0x55555555U,
        0xCAFEBABEU
    };

    u32 read_val;
    int i;
    int errors = 0;

    xil_printf("\r\nKC705 MicroBlaze DDR3 read/write test\r\n");

    /* 1. Write every value to DDR3. */
    for (i = 0; i < NUM_WORDS; i++) {
        Xil_Out32(addr[i], data[i]);
    }

    /* 2-4. Read each value back, compare it and print the result. */
    xil_printf("Address      Written      Read         Result\r\n");
    for (i = 0; i < NUM_WORDS; i++) {
        read_val = Xil_In32(addr[i]);

        if (read_val == data[i]) {
            xil_printf("0x%08x   0x%08x   0x%08x   PASS\r\n",
                       (unsigned int)addr[i], data[i], read_val);
        } else {
            xil_printf("0x%08x   0x%08x   0x%08x   FAIL\r\n",
                       (unsigned int)addr[i], data[i], read_val);
            errors++;
        }
    }

    /* Overall result. */
    if (errors == 0) {
        xil_printf("DDR3 test PASSED\r\n");
    } else {
        xil_printf("DDR3 test FAILED: %d error(s)\r\n", errors);
    }

    return 0;
}
