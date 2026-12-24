/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavTelegram.h"

struct SNavTelegramAddress;

int encodeAddress(const SNavTelegramAddress *address, int *value) __asm__("FUN_09387850");
void beginStream(CNavBitStream *stream, char *buffer, int size) __asm__("FUN_08e7d544");

class CNavTelegramWriter {
public:
    void begin(const SNavTelegramAddress *address, char *buffer, int size) __asm__("FUN_093878f0");

private:
    enum { TextSize = 512 };

    char *m_buffer;
    int m_size;
    CNavBitStream m_stream;
    char m_last[TextSize];
    int m_lastLength;
    int m_number;
    int m_period;
    int m_headLength;
};

void CNavTelegramWriter::begin(const SNavTelegramAddress *address, char *buffer, int size)
{
    m_buffer = buffer;
    m_size = size;
    beginStream(&m_stream, buffer, size);
    int value;
    int bits = encodeAddress(address, &value);
    m_stream.put(value, bits);
    m_stream.put(m_number, 7);
    m_headLength = (bits + 13) / 7;
}
