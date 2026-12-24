// Minimal from-scratch TD-3 custom firmware skeleton.
// Builds as an application image for the stock loader (app base 0x08002800,
// initial SP 0x20001A20). Drives the pitch PWM compare register the stock
// firmware uses (timer 1, channel 0 at 0x40000034, per the jamtronix notes)
// with a slow ramp, so an emulator/synth can sonify it.

#include <stdint.h>

#define PWM_CMP   (*(volatile uint32_t *)0x40000034)  // TIMER1 CH0 compare (pitch CV PWM)
#define SCRATCH   (*(volatile uint32_t *)0x20000000)
#define MARKER    (*(volatile uint32_t *)0x20000004)

void Reset_C(void);

void Reset_C(void)
{
    uint32_t i = 0;
    MARKER = 0x54443300;                // marker: "TD3\0"
    for (;;) {
        uint32_t phase = i & 0x7FF;
        uint32_t v = phase < 0x400 ? phase : 0x7FF - phase;   // triangle
        PWM_CMP = 0x800 + v * 4;
        SCRATCH = i;
        for (volatile uint32_t d = 0; d < 2000; d++) { }
        i++;
    }
}
