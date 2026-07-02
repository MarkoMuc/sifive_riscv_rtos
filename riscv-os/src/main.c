#include <stdint.h>

#include "hal_gpio.h"
#include "main.h"
#include "tasks.h"

// CLINT (Core-Local Interruptor) memory map
#define CLINT_BASE 0x02000000
#define CLINT_MSIP 0x02000000
#define CLINT_MTIME 0x0200bff8
#define CLINT_MTIME_CMP 0x02004000

#define MTIME_ADDRESS ((uint64_t *)CLINT_MTIME)
#define MTIMECMP_ADDRESS ((uint64_t *)CLINT_MTIME_CMP)

GPIO_TypeDef *GPIO = GPIO_BASE_ADDRESS;

extern TCB_Type TCB[NTASK];
void (*TaskFunctions[NTASK])();

extern unsigned int stackRegion[NTASK * TASK_STACK_SIZE];
extern volatile int current_task;

unsigned int mtime_int_flag = 0;

__attribute__((weak, interrupt)) void mtime_handler(void) {

  volatile unsigned int mcause_value;
  __asm__ volatile("csrr %0, mcause"
                   : "=r"(mcause_value) /* output */
                   :                    /* input : none */
                   : /* clobbers: none */);

  if (mcause_value & 0x80000007) {

    __SAVE_CONTEXT(); // Push context on current stack (interrupted task)
    TCB[current_task].sp = (unsigned int *)__get_SP(); // Save current SP

    // Switch context:
    current_task = SelectNewTask(current_task);

    // Restore context: read SP of new task, then restore context
    __set_SP((unsigned int)TCB[current_task].sp);
    __RESTORE_CONTEXT();

    // Increment timer compare by 1 ms:
    *(uint64_t *)MTIMECMP_ADDRESS = *(uint64_t *)MTIME_ADDRESS + (uint64_t)33;

    // set the flag:
    mtime_int_flag = 1;
  } else {
    __asm__ volatile("nop");
  }
}

int main() {
  GPIO_InitTypeDef cfg = {0};
  cfg.Mode = GPIO_MODE_OUTPUT;
  cfg.Pin = LED_BLUE_PIN | LED_GREEN_PIN | LED_RED_PIN;
  HAL_GPIO_Init(GPIO, &cfg);
  HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN | LED_BLUE_PIN | LED_RED_PIN,
                    GPIO_PIN_SET);

  TaskFunctions[0] = Task0;
  TaskFunctions[1] = Task1;
  TaskFunctions[2] = Task2;
  TaskFunctions[3] = Task3;

  InitScheduler(stackRegion, TCB, TaskFunctions);
  current_task = 0;

  _register_handler(_vector_table, INT_MODE_VECTORED);
  _enable_global_interrupts();

  __asm__ volatile("ecall"); // Turns on mtimer interrupts and loads task0

  while (1) {
  }

  return 0;
}
