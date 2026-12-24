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

enum { EventRead = 3 };

enum { NothingToRead = -6, IndexInvalid = -5, BufferEmpty = -3 };

extern const char g_ringBufferError[] __asm__("d_09a5b6a4");
extern const char g_lineFormat[] __asm__("s_09a1e244");

void warnRingBuffer(const void *config, const char *format, ...) __asm__("FUN_08e832b0");

char *beginRingBufferRead(SRingBuffer *buffer, int *size, int *context) __asm__("FUN_09389334");

char *beginRingBufferRead(SRingBuffer *buffer, int *size, int *context)
{
    if (!buffer) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 73, 0);
        return 0;
    }
    if (!buffer->m_amount) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 75, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventRead, BufferEmpty, 0, 0, 0);
        return 0;
    }
    unsigned index = buffer->m_readIndex;
    if (index >= buffer->m_amount) {
        warnRingBuffer(g_ringBufferError, g_lineFormat, 79, 0);
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventRead, IndexInvalid, 0, 0, 0);
        return 0;
    }
    if (index == buffer->m_writeIndex) {
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventRead, NothingToRead, 0, 0, 0);
        return 0;
    }
    int readSize = buffer->m_sizes ? buffer->m_sizes[index] : buffer->m_elementSize;
    if (context) {
        if (buffer->m_contexts)
            *context = buffer->m_contexts[index];
        else
            *context = 0;
    }
    if (size)
        *size = readSize;
    if (!readSize) {
        if (buffer->m_callback)
            buffer->m_callback(buffer, EventRead, NothingToRead, 0, 0, 0);
        return 0;
    }
    char *data = buffer->m_data + index * buffer->m_elementSize;
    if (buffer->m_callback)
        buffer->m_callback(buffer, EventRead, 0, context ? *context : 0, data, readSize);
    return data;
}
