/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "navQueues.h"

void fillBytes(char *target, char value, int count)
{
    for (; count; --count)
        *target++ = value;
}

void sendDebugMessage(int id, const char *text, int value1, int value2, int value3, int value4)
{
    int *queue = debugQueue();
    if (queue && queue[5]) {
        SDebugMessage message;
        message.m_id = id;
        int isDone = 0;
        for (unsigned i = 0; i < DEBUG_TEXT_SIZE; ++i) {
            if (isDone || !text[i]) {
                message.m_text[i] = 0;
                isDone = 1;
            } else {
                message.m_text[i] = text[i];
            }
        }
        message.m_values[0] = value1;
        message.m_values[1] = value2;
        message.m_values[2] = value3;
        message.m_values[3] = value4;
        slotQueue_write(queue, &message, sizeof(message), 0);
    }
}

int *slotQueue_validate(SSlotQueue *queue)
{
    navQueues_initialize();
    int *data = queue->m_queue;
    if (!data || !data[5])
        return 0;
    if (queue->m_magic1 == SLOT_QUEUE_MAGIC && queue->m_magic2 == queue->m_magic1 && queue->m_magic3 == queue->m_magic2)
        return data;
    return 0;
}
