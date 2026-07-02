#ifndef TASKS_H_
#define TASKS_H_

#define NTASK 4
#define TASK_STACK_SIZE 256
#define WORD_SIZE 4
#define CONTEXT_SIZE (32 * WORD_SIZE)

typedef struct {
  unsigned int *sp;        // SP register
  void (*pTaskFunction)(); // Pointer to the void function of the task
} TCB_Type;

typedef struct {
  unsigned int mepc;    // (sp+0)
  unsigned int x1;      // (sp+1)
  unsigned int t5;      // (sp+2)
  unsigned int x6;      // (sp+3)
  unsigned int x7;      // (sp+4)
  unsigned int x8;      // (sp+5)
  unsigned int x9;      // (sp+6)
  unsigned int x10;     // (sp+7)
  unsigned int x11;     // (sp+8)
  unsigned int x12;     // (sp+9)
  unsigned int x13;     // (sp+10)
  unsigned int x14;     // (sp+11)
  unsigned int x15;     // (sp+12)
  unsigned int x16;     // (sp+13)
  unsigned int x17;     // (sp+14)
  unsigned int x18;     // (sp+15)
  unsigned int x19;     // (sp+16)
  unsigned int x20;     // (sp+17)
  unsigned int x21;     // (sp+18)
  unsigned int x22;     // (sp+19)
  unsigned int x23;     // (sp+20)
  unsigned int x24;     // (sp+21)
  unsigned int x25;     // (sp+22)
  unsigned int x26;     // (sp+23)
  unsigned int x27;     // (sp+24)
  unsigned int x28;     // (sp+25)
  unsigned int x29;     // (sp+26)
  unsigned int x30;     // (sp+27)
  unsigned int x31;     // (sp+28)
  unsigned int mstatus; // (sp+29)
  unsigned int unused1; // (sp+30)
  unsigned int unused2; // (sp+31)
} Context_TypeDef;

void TaskCreate(TCB_Type *pTCB, unsigned int *pTaskStackBase,
                void (*TaskFunction)());
void TaskInit(TCB_Type *pTCB);
void InitScheduler(unsigned int *pStackRegion, TCB_Type pTCB[],
                   void (*TaskFunctions[])());
int SelectNewTask(int current_task);
void primitivedelay(unsigned int delay);

void Task0();
void Task1();
void Task2();
void Task3();

__attribute__((always_inline)) static inline void __SAVE_CONTEXT(void) {
  __asm__ volatile(" addi sp, sp, -128       \n"
                   " sw x1, 		1*4(sp)      \n"
                   " sw x5, 		2*4(sp)      \n"
                   " sw x6, 		3*4(sp)      \n"
                   " sw x7, 		4*4(sp)      \n"
                   " sw x8, 		5*4(sp)      \n"
                   " sw x9, 		6*4(sp)      \n"
                   " sw x10, 	7*4(sp)      \n"
                   " sw x11, 	8*4(sp)      \n"
                   " sw x12, 	9*4(sp)      \n"
                   " sw x13, 	10*4(sp)     \n"
                   " sw x14, 	11*4(sp)     \n"
                   " sw x15, 	12*4(sp)     \n"
                   " sw x16, 	13*4(sp)     \n"
                   " sw x17, 	14*4(sp)     \n"
                   " sw x18, 	15*4(sp)     \n"
                   " sw x19, 	16*4(sp)     \n"
                   " sw x20, 	17*4(sp)     \n"
                   " sw x21, 	18*4(sp)     \n"
                   " sw x22, 	19*4(sp)     \n"
                   " sw x23, 	20*4(sp)     \n"
                   " sw x24, 	21*4(sp)     \n"
                   " sw x25, 	22*4(sp)     \n"
                   " sw x26, 	23*4(sp)     \n"
                   " sw x27, 	24*4(sp)     \n"
                   " sw x28, 	25*4(sp)     \n"
                   " sw x29, 	26*4(sp)     \n"
                   " sw x30, 	27*4(sp)     \n"
                   " sw x31, 	28*4(sp)     \n"
                   " csrr t0, mepc            \n"
                   " sw t0, 	    0*4(sp)      \n"
                   " csrr t0, mstatus         \n"
                   " sw t0, 	    29*4(sp)     \n");
}

__attribute__((always_inline)) static inline void __RESTORE_CONTEXT(void) {
  __asm__ volatile(" lw t0, 	    0*4(sp)      \n"
                   " csrw mepc, t0            \n"
                   " lw t0, 	    29*4(sp)     \n"
                   " csrw mstatus, t0         \n"
                   " lw x1, 		1*4(sp)      \n"
                   " lw x5, 		2*4(sp)      \n"
                   " lw x6, 		3*4(sp)      \n"
                   " lw x7, 		4*4(sp)      \n"
                   " lw x8, 		5*4(sp)      \n"
                   " lw x9, 		6*4(sp)      \n"
                   " lw x10, 	7*4(sp)      \n"
                   " lw x11, 	8*4(sp)      \n"
                   " lw x12, 	9*4(sp)      \n"
                   " lw x13, 	10*4(sp)     \n"
                   " lw x14, 	11*4(sp)     \n"
                   " lw x15, 	12*4(sp)     \n"
                   " lw x16, 	13*4(sp)     \n"
                   " lw x17, 	14*4(sp)     \n"
                   " lw x18, 	15*4(sp)     \n"
                   " lw x19, 	16*4(sp)     \n"
                   " lw x20, 	17*4(sp)     \n"
                   " lw x21, 	18*4(sp)     \n"
                   " lw x22, 	19*4(sp)     \n"
                   " lw x23, 	20*4(sp)     \n"
                   " lw x24, 	21*4(sp)     \n"
                   " lw x25, 	22*4(sp)     \n"
                   " lw x26, 	23*4(sp)     \n"
                   " lw x27, 	24*4(sp)     \n"
                   " lw x28, 	25*4(sp)     \n"
                   " lw x29, 	26*4(sp)     \n"
                   " lw x30, 	27*4(sp)     \n"
                   " lw x31, 	28*4(sp)     \n"
                   " addi sp, sp, 128         \n");
}

__attribute__((always_inline)) static inline void
__set_SP(unsigned int stack_pointer) {
  __asm__ volatile(" add sp, x0, %0      \n" ::"r"(stack_pointer));
}

__attribute__((always_inline)) static inline unsigned int __get_SP() {
  unsigned int stack_pointer;
  __asm__ volatile(" add %0, x0, sp      \n" : "=r"(stack_pointer));
  return stack_pointer;
}

void mtime_delay(unsigned int miliseconds);
#endif
