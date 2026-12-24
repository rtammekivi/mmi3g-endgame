/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __sdivsi3_i4=0x08048e3c */
#include "CSensorQueue.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

int getQueuePercent() __asm__("FUN_09383034");

int getQueuePercent()
{
    int percent = 0;
    if (sensorQueue.m_isOpen) {
        int scale = 5;
        percent = sensorQueue.getFree() / scale;
    }
    return percent / 250;
}

void CSensorQueue::peek(void *target, int size, int isTaken)
{
    if (m_tail + size <= m_size) {
        memcpy(target, m_data + m_tail, size);
    } else {
        int part = m_size - m_tail;
        memcpy(target, m_data + m_tail, part);
        memcpy((char *)target + part, m_data, size - part);
    }
    if (isTaken)
        m_tail = (m_tail + size) % m_size;
}

void CSensorQueue::put(const void *data, int size)
{
    int end = m_head + size;
    if (end < m_size) {
        memcpy(m_data + m_head, data, size);
        m_head = end;
    } else if (end == m_size) {
        memcpy(m_data + m_head, data, size);
        m_head = 0;
    } else {
        int part = m_size - m_head;
        memcpy(m_data + m_head, data, part);
        int rest = size - part;
        memcpy(m_data, (const char *)data + part, rest);
        m_head = rest;
    }
}
