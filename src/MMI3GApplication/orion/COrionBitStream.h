#ifndef CORIONBITSTREAM_H
#define CORIONBITSTREAM_H

class COrionBitStream {
public:
    COrionBitStream(const unsigned char *data) : m_next(reinterpret_cast<const unsigned *>(data)), m_current(0), m_bits(0)
    {
        if (reinterpret_cast<unsigned>(m_next) & 1) {
            const unsigned char *source = reinterpret_cast<const unsigned char *>(m_next);
            m_current = *source;
            m_bits = 8;
            m_next = reinterpret_cast<const unsigned *>(source + 1);
        }
        if (reinterpret_cast<unsigned>(m_next) >> 1 & 1) {
            const unsigned short *source = reinterpret_cast<const unsigned short *>(m_next);
            unsigned value = *source;
            m_current |= value << m_bits;
            m_bits += 16;
            m_next = reinterpret_cast<const unsigned *>(source + 1);
        }
    }
    static void *operator new(unsigned, void *memory) throw() { return memory; }

    unsigned read32(unsigned short bits)
    {
        unsigned value = m_current;
        short rest = m_bits - bits;
        if (rest >= 0) {
            m_current >>= bits;
            m_bits = rest;
        } else {
            m_current = *m_next++;
            value |= m_current << m_bits;
            m_bits = rest + 32;
            if (m_bits)
                m_current >>= -rest;
            else
                m_current = 0;
        }
        return value;
    }

    unsigned readBit()
    {
        unsigned value;
        if (m_bits) {
            value = m_current & 1;
            m_current >>= 1;
            m_bits--;
        } else {
            m_current = *m_next++;
            m_bits = 31;
            value = m_current & 1;
            m_current >>= 1;
        }
        return value;
    }

    unsigned long long read64(unsigned short bits)
    {
        unsigned long long value = m_current;
        short rest = m_bits - bits;
        if (rest >= 0) {
            m_current >>= bits;
            m_bits = rest;
        } else if (rest >= -32) {
            m_current = *m_next++;
            value |= static_cast<unsigned long long>(m_current) << m_bits;
            m_bits = rest + 32;
            if (m_bits)
                m_current >>= -rest;
            else
                m_current = 0;
        } else {
            unsigned long long low = *m_next++;
            m_current = *m_next;
            m_next++;
            value |= low << m_bits | static_cast<unsigned long long>(m_current) << (m_bits + 32);
            m_bits = rest + 64;
            if (m_bits)
                m_current >>= 32 - rest;
            else
                m_current = 0;
        }
        return value;
    }

    const unsigned *m_next;
    unsigned m_current;
    unsigned short m_bits;
};

template <class T, class TRaw>
inline T extendBits(TRaw value, unsigned short bits)
{
    unsigned short shift = sizeof(T) * 8 - bits;
    return static_cast<T>(value << shift) >> shift;
}

template <class T>
struct SBitReader {
    static T read(COrionBitStream *stream, unsigned short bits) { return extendBits<T>(stream->read32(bits), bits); }
};

template <>
struct SBitReader<long long> {
    static long long read(COrionBitStream *stream, unsigned short bits)
    {
        return extendBits<long long>(stream->read64(bits), bits);
    }
};

template <>
struct SBitReader<unsigned long long> {
    static unsigned long long read(COrionBitStream *stream, unsigned short bits)
    {
        return extendBits<unsigned long long>(stream->read64(bits), bits);
    }
};

#endif
