#ifndef CSQUEEZER_H
#define CSQUEEZER_H

#pragma interface

#include "CGnTrace.h"

struct z_stream {
    const unsigned char *next_in;
    unsigned avail_in;
    unsigned long total_in;
    unsigned char *next_out;
    unsigned avail_out;
    unsigned long total_out;
    char *msg;
    void *state;
    void *zalloc;
    void *zfree;
    void *opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

enum { Z_OK = 0, Z_STREAM_END = 1, Z_FINISH = 4, Z_STREAM_ERROR = -2, Z_BUF_ERROR = -5 };

extern "C" {
void *memset(void *data, int value, __SIZE_TYPE__ size);
int deflateInit_(z_stream *stream, int level, const char *version, int size);
int deflate(z_stream *stream, int flush);
int deflateEnd(z_stream *stream);
int deflateReset(z_stream *stream);
int inflateInit_(z_stream *stream, const char *version, int size);
int inflate(z_stream *stream, int flush);
int inflateEnd(z_stream *stream);
int inflateReset(z_stream *stream);
}

class CSqueezer {
public:
    enum { EDeflate = 0, EInflate = 1 };

    CSqueezer(unsigned mode) : m_mode(mode)
    {
        memset(&m_stream, 0, sizeof m_stream);
        m_size = 0;
        m_totalIn = 0;
        m_totalOut = 0;
    }
    ~CSqueezer();
    static bool create(unsigned mode, CSqueezer *&instance) __asm__("FUN_0924b18c");
    int uncompress(const unsigned char *source, unsigned size, unsigned &uncompressedSize, unsigned char *target,
                   unsigned targetSize) __asm__("FUN_0924b384");

private:
    int reset()
    {
        m_size = 0;
        m_totalIn += m_stream.total_in;
        m_totalOut += m_stream.total_out;
        return m_mode == EDeflate ? deflateReset(&m_stream) == Z_OK : inflateReset(&m_stream) == Z_OK;
    }
    int run(int flush);

    unsigned m_mode;
    z_stream m_stream;
    unsigned m_size;
    unsigned m_totalIn;
    unsigned m_totalOut;
};

#endif
