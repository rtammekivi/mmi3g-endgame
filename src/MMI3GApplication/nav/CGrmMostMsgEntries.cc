/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: strlen=0x0804cc08 _ZN13CNetworkShortC1ERKs=0x08204764 _ZN12CNetworkLongC1ERKi=0x08204580 */
#include "CGrmMostMsg.h"

void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");
extern "C" unsigned strlen(const char *text);
int printText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");

class CNetworkShort {
public:
    CNetworkShort(const short &value);

private:
    short m_value;
};

class CNetworkLong {
public:
    CNetworkLong(const int &value);

private:
    int m_value;
};

extern const char s_number[] __asm__("s_0941b8c0");

void CGrmMostMsgRouteInfo::begin()
{
    m_stream.clear();
    m_count = 0;
    m_countPosition = m_stream.position();
    m_stream.writeCount(int(m_count));
    m_startPosition = m_stream.position();
    m_stream.writeLong(0);
}

unsigned short CGrmMostMsgRouteInfo::addEntry(int route, int number, unsigned short previousLength)
{
    SEntry *entry = (SEntry *)m_stream.data();
    hbMemset(entry, 0, sizeof *entry);
    printText(entry->m_text, sizeof entry->m_text, s_number, number);
    entry->m_length = (strlen(entry->m_text) + 24) & ~3;
    entry->m_previousLength = previousLength;
    entry->m_route = route;
    entry->m_8 = 0;
    entry->m_12 = 1;
    entry->m_16 = 0;
    m_stream.advance(entry->m_length);
    return entry->m_length;
}

void CGrmMostMsgReorder::begin()
{
    if (m_stream.isEmpty() && m_stream.available() > 8) {
        m_startPosition = m_stream.position();
        m_stream.writeNetworkLong(CNetworkLong(0));
        m_countPosition = m_stream.position();
        m_stream.writeNetworkLong(CNetworkLong(0));
    }
}

void CGrmMostMsgReorder::writeEntryCount(int count)
{
    m_stream.replaceNetworkLong(CNetworkLong(count), m_countPosition);
}

int CGrmMostMsgReorder::add(short segment)
{
    if (m_isWritable) {
        begin();
        int position = m_stream.position();
        CNetworkShort stored(segment);
        int isWritten = m_stream.writeNetworkShort(stored);
        if (!isWritten) {
            m_stream.setPosition(position);
            m_isWritable = isWritten;
            return -1;
        }
        m_count++;
        writeEntryCount(m_count);
        return 0;
    }
    return -1;
}
