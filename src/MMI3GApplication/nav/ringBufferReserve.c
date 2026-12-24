/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct SRingBuffer SRingBuffer;

typedef void (*RingBufferCallback)(SRingBuffer *buffer, int event, int result, int context, char *data, int size);

struct SRingBuffer {
    int m_0[2];
    RingBufferCallback m_callback;
    unsigned m_readIndex;
    unsigned m_writeIndex;
    unsigned m_amount;
    int m_elementSize;
    int *m_sizes;
    int *m_contexts;
    char *m_data;
};

enum { EventWritten = 1 };

enum { BufferFull = -1, BufferEmpty = -3, BufferMissing = -4, IndexInvalid = -5 };

extern const char g_ringBufferError[] __asm__("d_09a5b6a4");
extern const char g_lineFormat[] __asm__("s_09a1e244");

void warnRingBuffer(const void *config, const char *format, ...) __asm__("FUN_08e832b0");

int beginRingBufferWrite(SRingBuffer *buffer, char **data, unsigned size, int context) __asm__("FUN_09389464");

int beginRingBufferWrite(SRingBuffer *buffer, char **data, unsigned size, int context)
{
    if (!buffer) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 122, 0);
        return BufferMissing;
    }
    if (!data) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 123, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferMissing, 0, 0, 0);
        return BufferMissing;
    }
    if (!buffer->m_amount) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 124, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferEmpty, 0, 0, 0);
        return BufferEmpty;
    }
    if (size == 0 || size > buffer->m_elementSize) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 125, size);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferFull, 0, 0, 0);
        return BufferFull;
    }
    unsigned index = buffer->m_writeIndex;
    if (index >= buffer->m_amount) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 128, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, IndexInvalid, 0, 0, 0);
        return IndexInvalid;
    }
    unsigned next = index + 1;
    if (next >= buffer->m_amount)
        next = 0;
    if (next == buffer->m_readIndex) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 134, next);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventWritten, BufferFull, 0, 0, 0);
        return BufferFull;
    }
    if (buffer->m_sizes)
        buffer->m_sizes[index] = size;
    if (buffer->m_contexts)
        buffer->m_contexts[index] = context;
    *data = buffer->m_data + index * buffer->m_elementSize;
    return 0;
}
