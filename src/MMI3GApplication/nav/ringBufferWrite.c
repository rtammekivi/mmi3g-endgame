/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct SRingBuffer SRingBuffer;

typedef void (*RingBufferCallback)(SRingBuffer *buffer, int event, int result, int context, char *data, int size);

struct SRingBuffer {
    int m_0[2];
    RingBufferCallback m_callback;
    volatile unsigned m_readIndex;
    volatile unsigned m_writeIndex;
    unsigned m_amount;
    int m_elementSize;
    int *m_sizes;
    int *m_contexts;
    char *m_data;
};

enum { EventWritten = 1 };

enum { BufferFull = -1, BufferEmpty = -3, BufferMissing = -4 };

extern const char g_ringBufferError[] __asm__("d_09a5b6a4");
extern const char g_lineFormat[] __asm__("s_09a1e244");

void warnRingBuffer(const void *config, const char *format, ...) __asm__("FUN_08e832b0");

int finishRingBufferWrite(SRingBuffer *buffer) __asm__("FUN_093895cc");

int finishRingBufferWrite(SRingBuffer *buffer)
{
    if (!buffer) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 166, 0);
        return BufferMissing;
    }
    if (!buffer->m_amount) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 168, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferEmpty, 0, 0, 0);
        return BufferEmpty;
    }
    unsigned index = buffer->m_writeIndex;
    unsigned next = index + 1;
    if (next >= buffer->m_amount)
        next = 0;
    if (next == buffer->m_readIndex) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 177, next);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferFull, 0, 0, 0);
        return BufferFull;
    }
    buffer->m_writeIndex = next;
    if (buffer->m_callback) {
        buffer->m_callback(buffer, EventWritten, 0,
                           buffer->m_contexts ? buffer->m_contexts[index] : 0,
                           buffer->m_data + index * buffer->m_elementSize,
                           buffer->m_sizes ? buffer->m_sizes[index] : buffer->m_elementSize);
    }
    return 0;
}
