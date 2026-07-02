#include "tasks.h"
#include "hal_gpio.h"
#include <stdint.h>

extern GPIO_TypeDef *GPIO;

TCB_Type TCB[NTASK];
TCB_Type *pTCB = (TCB_Type *)&TCB[0];
unsigned int stackRegion[NTASK * TASK_STACK_SIZE];
volatile int current_task = -1;

extern unsigned int mtime_int_flag;

void mtime_delay(unsigned int miliseconds) {
  // Counts miliseconds
  for (int i = 0; i < miliseconds; i++) {
    while (!mtime_int_flag) {
    }
    mtime_int_flag = 0;
  }
}

void TaskCreate(TCB_Type *pTCB, unsigned int *pTaskStackBase,
                void (*TaskFunction)()) {

  pTCB->sp = (unsigned int *)pTaskStackBase; // Top of the SW stack frame
  pTCB->pTaskFunction = TaskFunction;
}

void TaskInit(TCB_Type *pTCB) {
  Context_TypeDef *pStackFrame;

  // Make the room for the stack frame and set pointer to the top of stack
  // frame:
  pStackFrame = (Context_TypeDef *)((void *)pTCB->sp - sizeof(Context_TypeDef));

  // populate Stack Frame
  pStackFrame->mepc = (unsigned int)(pTCB->pTaskFunction);
  pStackFrame->x1 = 0xFFFFFFFF; // (ra: task never exits)
  pStackFrame->mstatus =
      (0x03 << 11) | (0x01 << 7); // value 0x1880: set MPP=11 and MPIE = 1

  // Set task's stack pointer in the TCB to point at the top of the task's SW
  // stack frame
  pTCB->sp = (unsigned int *)pStackFrame;
}

void InitScheduler(unsigned int *pStackRegion, TCB_Type pTCB[],
                   void (*TaskFunctions[])()) {
  unsigned int *pTaskStackBase;

  // Create all tasks:
  for (int i = 0; i < NTASK; i++) {
    pTaskStackBase = pStackRegion + (i + 1) * TASK_STACK_SIZE;
    TaskCreate(&pTCB[i], pTaskStackBase, TaskFunctions[i]);
  }

  // Initialize all tasks:
  for (int i = 0; i < NTASK; i++) {
    TaskInit(&pTCB[i]);
  }

  // set PSP to Task0.SP:
  //__set_SP((unsigned int*)pTCB[0].sp);
}

int SelectNewTask(int current_task) {
  // Volatile due to SelectNewTask being called by mtime_handler (interrupt).
  // Might not be needed.
  volatile int new_task;

  new_task = current_task + 1; // round robin
  if (new_task == NTASK) {
    new_task = 0;
  }

  return new_task;
}

void primitivedelay(unsigned int delay) {
  while (delay > 0) {
    __asm__ volatile("nop ;"
                     "nop");
    delay--;
  }
}

void Task0() {
  while (1) {
    // HAL_GPIO_TogglePin(GPIO, LED_BLUE_PIN)
    // primitivedelay0(100000);

    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_RESET);
    primitivedelay(50000);
    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_SET);
    primitivedelay(500000);
  }
}

void Task1() {
  while (1) {
    __asm__ volatile("nop ;"
                     "nop");
  }
}

void Task2() {
  primitivedelay(150000);
  while (1) {
    // HAL_GPIO_TogglePin(GPIO, LED_RED_PIN);
    HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_RESET);
    primitivedelay(50000);
    HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_SET);
    primitivedelay(500000);
  }
}

void Task3() {
  primitivedelay(300000);
  while (1) {
    __asm__ volatile("nop ;"
                     "nop");
    HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_RESET);
    primitivedelay(50000);
    HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_SET);
    primitivedelay(500000);
  }
}
