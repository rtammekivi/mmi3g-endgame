#ifndef SWDLZIP_HPP
#define SWDLZIP_HPP

#include "framework/core/base/HBTypes.h"

struct z_stream
{
    UInt8* next_in;
    UInt32 avail_in;
    UInt32 total_in;
    UInt8* next_out;
    UInt32 avail_out;
    UInt32 total_out;
    char* msg;
    void* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    Int32 data_type;
    UInt32 adler;
    UInt32 reserved;
};

enum
{
    Z_NO_FLUSH = 0,
    Z_FINISH = 4,
    Z_OK = 0,
    Z_STREAM_END = 1,
    Z_BUF_ERROR = -5,
    Z_DEFAULT_COMPRESSION = -1
};

#define ZLIB_VERSION "1.2.3"

extern "C"
{
int deflateInit_(z_stream* pStream, int level, char const* pVersion, int streamSize);
int deflate(z_stream* pStream, int flush);
int deflateEnd(z_stream* pStream);
int inflateInit_(z_stream* pStream, char const* pVersion, int streamSize);
int inflate(z_stream* pStream, int flush);
int inflateEnd(z_stream* pStream);
}

#endif
