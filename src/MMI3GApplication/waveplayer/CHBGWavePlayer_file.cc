/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFile __asm__("d_09cdfef4");
extern const CHBTraceInfo traceJob __asm__("d_09cdff00");

extern const char sFindTagError[] __asm__("s_095573f4");
extern const char sFindTagNull[] __asm__("s_09557424");
extern const char sCheckHdrError[] __asm__("s_0955747c");
extern const char sCheckHdrNull[] __asm__("s_095574ac");
extern const char sUnknownWaveform[] __asm__("s_095574f4");
extern const char sWrongFormat[] __asm__("s_09557640");
extern const char sNoFile[] __asm__("s_09557670");
extern const char *const sRiffTag __asm__("d_09a37a54");
extern const char *const sWaveTag __asm__("d_09a37a50");

int *errnoPtr() __asm__("FUN_0804acc0");
const char *hbStrerror(int error) __asm__("FUN_080491bc");
int hbRead(int fd, void *buffer, int size) __asm__("FUN_0804af98");
int hbSeek(int fd, int offset, int whence) __asm__("FUN_0804a17c");
int hbClose(int fd) __asm__("FUN_0804d12c");
int hbStrncmp(const char *a, const char *b, unsigned size) __asm__("FUN_0804b0cc");
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");

struct SChunkHeader {
    char m_tag[4];
    int m_size;
};

struct SRiffHeader {
    char m_riff[4];
    int m_size;
    char m_wave[4];
};

extern const SChunkHeader emptyChunk __asm__("s_095573ec");
extern const SRiffHeader emptyRiff __asm__("s_09557470");

static inline int canSearch(int fd, const char *tag)
{
    return fd != -1 && tag;
}

int CHBGWavePlayer::findTag(int fd, const char *tag)
{
    int count = 0;
    int size = 0;
    CHBTrace trace(&traceFile);
    SChunkHeader chunk = emptyChunk;
    *errnoPtr() = 0;
    if (canSearch(fd, tag)) {
        count = hbRead(fd, &chunk, 8);
        while (count) {
            if (!hbStrncmp(tag, chunk.m_tag, 4)) {
                size = chunk.m_size;
                break;
            }
            if (hbSeek(fd, chunk.m_size, 1) < 0) {
                size = -1;
                int *error = errnoPtr();
                trace.error(sFindTagError, *error, hbStrerror(*error));
                *error = 0;
                break;
            }
            count = hbRead(fd, &chunk, 8);
        }
        int *error = errnoPtr();
        if (*error) {
            size = -1;
            trace.error(sFindTagError, *error, hbStrerror(*error));
            *error = 0;
        }
    } else {
        trace.error(sFindTagNull);
        size = -1;
    }
    return size;
}

int CHBGWavePlayer::checkHdr(int fd)
{
    int result = -1;
    CHBTrace trace(&traceFile);
    SRiffHeader header = emptyRiff;
    if (fd != -1) {
        if (hbRead(fd, &header, 12) < 0) {
            int *error = errnoPtr();
            trace.error(sCheckHdrError, *error, hbStrerror(*error));
            *error = 0;
        }
        if (!hbStrncmp(header.m_riff, sRiffTag, hbStrlen(sRiffTag)) &&
            !hbStrncmp(header.m_wave, sWaveTag, hbStrlen(sWaveTag)))
            result = 0;
        else
            result = -1;
    } else {
        trace.error(sCheckHdrNull);
    }
    return result;
}

int CHBGWavePlayer::validateData(const SWaveFormat &format)
{
    CHBTrace trace(&traceJob);
    int result;
    if (format.m_channels != 1) {
        trace.warning(sUnknownWaveform, m_instanceId);
        result = 5;
    } else {
        const SWaveLimits &limits = m_limits;
        if (format.m_samplerate <= limits.m_maxRate && format.m_samplerate >= limits.m_minRate) {
            if (format.m_samplerate >= format.m_blockAlign * 2u)
                result = 0;
            else
                result = 7;
        } else {
            result = 6;
        }
    }
    return result;
}

int CHBGWavePlayer::getFile(int index)
{
    CHBTrace trace(&traceFile);
    int fd = m_config->openFile(index);
    if (fd != -1) {
        *errnoPtr() = 0;
        if (checkHdr(fd) == -1) {
            trace.error(sWrongFormat, m_instanceId);
            hbClose(fd);
            fd = -1;
        }
    } else {
        trace.error(sNoFile, m_instanceId, index);
    }
    return fd;
}
