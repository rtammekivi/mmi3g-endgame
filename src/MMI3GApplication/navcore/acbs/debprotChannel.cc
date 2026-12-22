/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN14CDebprotStreamC2EPK8SDebprot=0x08e83748 _ZN21CDebprotChannelStreamC1EPK8SDebprot=0x08e83bb4 _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c _ZTV21CDebprotChannelStream=0x09874fc8 */
#include "debprot.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" unsigned strlen(const char *text);

enum { MaximumChannelIndex = 126, NoTimeout = -1 };

struct SChannelLock {
    int m_values[4];
};

class CDebprotChannelStream : public CDebprotStream {
public:
    CDebprotChannelStream(const SDebprot *config);
    virtual void vprint(const char *format, DebprotArguments arguments);

    short m_channel;
    unsigned m_size;
    SChannelLock *m_lock;
    char m_buffer[80];
};

typedef void (*FormatWriter)(void *context, unsigned size, const char *text);

extern SChannelLock g_channelLocks[] __asm__("d_09d12b88");
extern unsigned char g_channelLockIndices[] __asm__("d_09d12bd8");

int takeChannelLock(SChannelLock *lock, int timeout) __asm__("FUN_08e890c4");
int getDefaultChannel() __asm__("FUN_08f4ba18");
int writeChannel(const char *text, unsigned size, short channel) __asm__("FUN_08e8a7a8");
int formatText(const char *format, void (*writer)(const char *, unsigned, void *), void *context,
                DebprotArguments arguments) __asm__("FUN_08e862b4");
void writeFormattedText(const char *text, unsigned size, void *stream) __asm__("FUN_08e83ce0");

void vprintToChannel(CDebprotChannelStream *stream, const char *format, DebprotArguments arguments) __asm__("FUN_08e83a94");
void appendToChannel(CDebprotChannelStream *stream, const char *text, unsigned size) __asm__("FUN_08e83c64");
void writeToChannel(CDebprotChannelStream *stream, const char *text, int size) __asm__("FUN_08e83d0c");

void vprintToChannel(CDebprotChannelStream *stream, const char *format, DebprotArguments arguments)
{
    formatText(format, writeFormattedText, stream, arguments);
}

CDebprotChannelStream::CDebprotChannelStream(const SDebprot *config)
    : CDebprotStream(config), m_channel(0), m_size(0), m_lock(0)
{
    memset(m_buffer, 0, sizeof(m_buffer));
    if (config)
        m_channel = config->m_channel;
    if (!m_channel)
        m_channel = getDefaultChannel();
    if ((unsigned short)(m_channel - 1) <= MaximumChannelIndex && g_channelLockIndices[m_channel]) {
        m_lock = &g_channelLocks[g_channelLockIndices[m_channel]];
        if (takeChannelLock(m_lock, NoTimeout))
            m_lock = 0;
    }
}

void appendToChannel(CDebprotChannelStream *stream, const char *text, unsigned size)
{
    if (!size)
        return;
    unsigned used = stream->m_size;
    if (used && size + used > sizeof(stream->m_buffer)) {
        writeChannel(stream->m_buffer, used, stream->m_channel);
        used = 0;
    }
    if (size > sizeof(stream->m_buffer)) {
        writeChannel(text, size, stream->m_channel);
    } else {
        memcpy(stream->m_buffer + used, text, size);
        used += size;
    }
    stream->m_size = used;
}

void writeToChannel(CDebprotChannelStream *stream, const char *text, int size)
{
    if (!text)
        return;
    unsigned length = size < 0 ? strlen(text) : size;
    if (!length)
        return;
    if (length <= 4) {
        appendToChannel(stream, text, length);
        return;
    }
    if (stream->m_size) {
        if (length + stream->m_size <= sizeof(stream->m_buffer)) {
            appendToChannel(stream, text, length);
            return;
        }
        writeChannel(stream->m_buffer, stream->m_size, stream->m_channel);
        stream->m_size = 0;
    }
    writeChannel(text, length, stream->m_channel);
}
