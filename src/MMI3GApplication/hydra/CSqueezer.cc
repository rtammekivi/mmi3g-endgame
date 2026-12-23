/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 memset=0x0804b7cc _ZN9CSqueezerD1Ev=0x0924b170 */
#include "CSqueezer.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CGnTraceContext traceCreate __asm__("d_099f3334");
extern const CGnTraceContext traceUncompress __asm__("d_099f3340");
extern const CGnTraceContext traceRun __asm__("d_099f334c");
extern const char s_modeValid[] __asm__("s_099f2b90");
extern const char s_invalidMode[] __asm__("s_099f2bd0");
extern const char s_instanceNull[] __asm__("s_099f2bf4");
extern const char s_noOverride[] __asm__("s_099f2c04");
extern const char s_squeezerNotNull[] __asm__("s_099f2c38");
extern const char s_canNotCreate[] __asm__("s_099f2c48");
extern const char s_version[] __asm__("s_099f2c80");
extern const char s_created[] __asm__("s_099f2c88");
extern const char s_resultOk[] __asm__("s_099f2cb4");
extern const char s_initFailed[] __asm__("s_099f2cc0");
extern const char s_resetFailed[] __asm__("s_099f2d48");
extern const char s_noStreamError[] __asm__("s_099f2d70");
extern const char s_inconsistent[] __asm__("s_099f2d88");
extern const char s_noProgress[] __asm__("s_099f2db8");
extern const char s_noBufferError[] __asm__("s_099f2df4");
extern const char s_bufferTooSmall[] __asm__("s_099f2e08");
extern const char s_outputAvailable[] __asm__("s_099f2e2c");

CSqueezer::~CSqueezer()
{
    if (m_mode == EDeflate)
        deflateEnd(&m_stream);
    else
        inflateEnd(&m_stream);
}

bool CSqueezer::create(unsigned mode, CSqueezer *&instance)
{
    CGnTraceScope trace(&traceCreate);
    if (mode > EInflate) {
        GN_ASSERT(&traceCreate, GnError, 77, s_modeValid, (s_invalidMode));
        return false;
    }
    if (instance) {
        GN_ASSERT(&traceCreate, GnError, 85, s_instanceNull, (s_noOverride));
        return false;
    }
    CSqueezer *squeezer = new CSqueezer(mode);
    if (!squeezer) {
        GN_ASSERT(&traceCreate, GnError, 94, s_squeezerNotNull, (s_canNotCreate));
        return false;
    }
    squeezer->m_stream.zalloc = 0;
    squeezer->m_stream.zfree = 0;
    squeezer->m_stream.opaque = 0;
    int result;
    if (mode == EDeflate)
        result = deflateInit_(&squeezer->m_stream, -1, s_version, sizeof(z_stream));
    else
        result = inflateInit_(&squeezer->m_stream, s_version, sizeof(z_stream));
    if (result == Z_OK) {
        GN_TRACE(&traceCreate, GnInfo, (s_created));
        instance = squeezer;
        return true;
    }
    GN_ASSERT(&traceCreate, GnError, 124, s_resultOk, (s_initFailed));
    delete squeezer;
    return false;
}

inline int CSqueezer::run(int flush)
{
    CGnTraceScope trace(&traceRun);
    int status = 1;
    int result = m_mode == EDeflate ? deflate(&m_stream, flush) : inflate(&m_stream, flush);
    m_size -= m_stream.avail_out;
    int failed = result != Z_STREAM_END;
    if (failed || (m_stream.avail_out == 0 && m_stream.avail_in != 0)) {
        if (result == Z_STREAM_ERROR)
            GN_ASSERT(&traceRun, GnError, 321, s_noStreamError, (s_inconsistent));
        if (result == Z_BUF_ERROR)
            GN_ASSERT(&traceRun, GnError, 324, s_noBufferError, (s_noProgress));
        if (m_stream.avail_out == 0)
            GN_ASSERT(&traceRun, GnError, 329, s_outputAvailable, (s_bufferTooSmall));
        status = 0;
    }
    return status;
}

int CSqueezer::uncompress(const unsigned char *source, unsigned size, unsigned &uncompressedSize, unsigned char *target,
                          unsigned targetSize)
{
    CGnTraceScope trace(&traceUncompress);
    if (!size) {
        uncompressedSize = 0;
        return 1;
    }
    if (!reset()) {
        GN_TRACE(&traceUncompress, GnError, (s_resetFailed));
        return 0;
    }
    m_stream.next_in = source;
    m_stream.avail_in = size;
    m_stream.next_out = target;
    m_stream.avail_out = targetSize;
    m_size = targetSize;
    int status = run(Z_FINISH);
    uncompressedSize = status ? m_stream.total_out : 0;
    return status;
}
