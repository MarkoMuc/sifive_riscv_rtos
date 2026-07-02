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

void Task0();
void Task1();
void Task2();
void Task3();
#endif
