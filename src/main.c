#include "LPC17xx.h"
#include "GLCD.h"
#include "media.h"

static volatile uint32_t clock_ms;
void SysTick_Handler(void) { clock_ms += 10; }

/* Sample every course tick. Two identical samples qualify a change.
   A held joystick produces just one event, even across a screen change. */
int main(void) {
    unsigned int sample, previous = 0, accepted = 0;
    uint32_t now, sampled_at;
    SystemCoreClockUpdate();
    GLCD_Init();
    KBD_Init();
    SysTick_Config(SystemCoreClock / 100U);
    NVIC_SetPriority(SysTick_IRQn, 0); /* Keep input time alive during USB work. */
    media_draw();
    sampled_at = clock_ms;
    for (;;) {
        now = clock_ms;
        if (now == sampled_at) continue;
        sampled_at = now;
        sample = get_button();
        if (sample == previous && sample != accepted) {
            accepted = sample;
            if (sample) media_key(sample, now);
        }
        previous = sample;
        media_tick(now);
    }
}
