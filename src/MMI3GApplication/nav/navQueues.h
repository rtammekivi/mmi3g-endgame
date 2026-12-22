#ifndef NAVQUEUES_H
#define NAVQUEUES_H

extern "C" {
#include "navDataQueue.h"
}

enum { SLOT_QUEUE_MAGIC = 0xeaae };

enum { DEBUG_TEXT_SIZE = 128 };

struct SSlotState {
    int m_state;
};

struct SSlotQueue {
    int m_slotCount;
    unsigned m_slotSize;
    int m_queue[10];
    int m_magic1;
    SSlotState *m_slots;
    int m_magic2;
    char *m_storage;
    int m_magic3;
};

struct SDebugMessage {
    int m_id;
    char m_text[DEBUG_TEXT_SIZE];
    int m_values[4];
};

void fillBytes(char *target, char value, int count) __asm__("FUN_081fc040");
void slotQueue_initialize(SSlotQueue *queue, int slotCount, unsigned slotSize, SSlotState *slots, char *storage, const char *name,
                          int id, NavQueueHandler handler) __asm__("FUN_081fc05c");
void sendDebugMessage(int id, const char *text, int value1, int value2, int value3, int value4) __asm__("FUN_081fc184");
int navQueues_initialize() __asm__("FUN_081fc214");
int *slotQueue_validate(SSlotQueue *queue) __asm__("FUN_081fc968");
int *debugQueue() __asm__("FUN_081fcab0");
void hriQueue_handle(SNavDataQueue *queue, int event, int result, int reserved, const void *data, unsigned size)
    __asm__("FUN_081fcdc8");
int slotQueue_write(int *queue, const void *data, unsigned size, int timeout) __asm__("FUN_08ea1938");
int onceControl(int *state, int command) __asm__("FUN_0804b36c");
void yieldTask() __asm__("FUN_08e87c24");

#endif
