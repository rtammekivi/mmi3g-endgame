#include <string.h>
#include "bitstream.h"

class BitReader {
public:
    BitReader(const unsigned char *p);
    unsigned read(int n);
private:
    BitStream m_s;
    int m_ok;
};

BitReader::BitReader(const unsigned char *p)
{
    memset(&m_s, 0, sizeof(m_s));
    m_ok = 1;
    bitInit(&m_s, p);
}

unsigned BitReader::read(int n)
{
    unsigned long v;
    if (bitRead(&m_s, &v, n) < 0) {
        m_ok = 0;
        return 0;
    }
    return v;
}
