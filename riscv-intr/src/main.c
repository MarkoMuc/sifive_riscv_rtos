#include <stdint.h>

#include "hal_gpio.h"
#include "main.h"

// CLINT (Core-Local Interruptor) memory map
#define CLINT_BASE 0x02000000
#define CLINT_MSIP 0x02000000
#define CLINT_MTIME 0x0200bff8
#define CLINT_MTIME_CMP 0x02004000

#define MTIME_ADDRESS ((uint64_t *)CLINT_MTIME)
#define MTIMECMP_ADDRESS ((uint64_t *)CLINT_MTIME_CMP)

// Pointer to the GPIO device (global so the handler can reach it)
GPIO_TypeDef *GPIO = GPIO_BASE_ADDRESS;

enum { RED, GREEN, BLUE } state;

// Set by the handler so the rest of the program can observe a tick
unsigned int mtime_int_flag = 0;

// Machine-timer interrupt handler.
//   interrupt -> compiler emits the register save/restore and 'mret'
//   weak      -> overrides the default slot-7 entry in the vector table
__attribute__((weak, interrupt)) void mtime_handler(void) {

  volatile unsigned int mcause_value;
  // mcause is a non memory-mapped CSR, so it can only be read with a
  // CSR instruction — hence the inline assembly:
  __asm__ volatile("csrr %0, mcause"
                   : "=r"(mcause_value) /* output */
                   :                    /* input : none */
                   : /* clobbers: none */);

  if (mcause_value & 0x80000007) {
    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN | LED_GREEN_PIN | LED_RED_PIN,
                      GPIO_PIN_SET);
    switch (state) {
    case RED:
      HAL_GPIO_TogglePin(GPIO, LED_RED_PIN);
      state = GREEN;
      break;
    case GREEN:
      HAL_GPIO_TogglePin(GPIO, LED_GREEN_PIN);
      state = BLUE;
      break;
    case BLUE:
      HAL_GPIO_TogglePin(GPIO, LED_BLUE_PIN);
      state = RED;
      break;
    default:
      state = RED;
    }

    // (+16384 ticks ~ 0.5 s, since mtime runs at 32768 Hz)
    *(uint64_t *)MTIMECMP_ADDRESS =
        *(uint64_t *)MTIME_ADDRESS + (uint64_t)16384;
  } else { // not the timer — ignore
    __asm__ volatile("nop");
  }
}

int main() {
  GPIO_InitTypeDef cfg = {0};
  cfg.Mode = GPIO_MODE_OUTPUT;
  cfg.Pin = LED_BLUE_PIN | LED_GREEN_PIN | LED_RED_PIN;
  HAL_GPIO_Init(GPIO, &cfg);
  HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_SET);
  state = RED;

  _register_handler(_vector_table, INT_MODE_VECTORED);
  _enable_global_interrupts();
  *(volatile uint64_t *)MTIMECMP_ADDRESS = (uint64_t)16384;
  _enable_mtimer_interrupt();

  while (1) {
  }

  return 0;
}
