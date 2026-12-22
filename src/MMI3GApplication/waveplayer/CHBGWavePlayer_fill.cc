/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFile __asm__("d_09cdfef4");
extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sFile[] __asm__("s_09557234");
extern const char sData[] __asm__("s_0955776c");
extern const char sFillWrongFormat[] __asm__("s_09557738");
extern const char sFillNoBuffer[] __asm__("s_09557774");
extern const char sFillShortRead[] __asm__("s_095577ac");
extern const char sFillError[] __asm__("s_095577f0");
extern const char sFillShortWrite[] __asm__("s_09557824");
extern const char sFillNoData[] __asm__("s_0955788c");
extern const char sFillNullFile[] __asm__("s_095578dc");
extern const char sStreamOpenFailed[] __asm__("s_09557adc");
extern const char sStreamNoBuffer[] __asm__("s_09557b1c");
extern const char sStreamShortRead[] __asm__("s_09557b54");
extern const char sStreamError[] __asm__("s_09557b98");
extern const char sStreamShortWrite[] __asm__("s_09557bcc");
extern const char sStreamNoData[] __asm__("s_09557c34");
extern const char sStreamNoSamples[] __asm__("s_09557c84");
extern const char sStreamShortGenerated[] __asm__("s_09557cec");

int *errnoPtr() __asm__("FUN_0804acc0") __attribute__((const));
const char *hbStrerror(int error) __asm__("FUN_080491bc");
int hbRead(int fd, void *buffer, int size) __asm__("FUN_0804af98");
int hbClose(int fd) __asm__("FUN_0804d12c");
void *hbMalloc(unsigned size) __asm__("FUN_0805e5e0");
void *hbAlloc(unsigned size) __asm__("FUN_0807e3b0");
void hbFree(void *p, unsigned size) __asm__("FUN_0807e428");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

int CHBGWavePlayer::fillStreamH(int fd, CHBWaveStream *stream)
{
    CHBTrace trace(&traceJob);
    int result = 0;
    if (fd != -1) {
        if (checkHdr(fd) == -1) {
            trace.error(sFillWrongFormat, m_instanceId);
            hbClose(fd);
        } else {
            stream->rewind();
            stream->m_position = 0;
            stream->m_writePos = 0;
            int size = findTag(fd, sData);
            void *buffer;
            bool found = false;
            if (size >= 0) {
                found = true;
                stream->m_size = size;
                buffer = hbAlloc(size);
                if (!buffer) {
                    trace.error(sFillNoBuffer, m_instanceId);
                } else {
                    int count = hbRead(fd, buffer, size);
                    if (count < size)
                        trace.error(sFillShortRead, m_instanceId);
                    if (count < 0) {
                        trace.error(sFillError, m_instanceId, *errnoPtr(), hbStrerror(*errnoPtr()));
                        *errnoPtr() = 0;
                    }
                    if (stream->write(buffer, count) != count)
                        trace.error(sFillShortWrite, m_instanceId, count);
                    stream->rewind();
                    result = 1;
                }
            } else {
                stream->m_size = 0;
                trace.error(sFillNoData, m_instanceId);
            }
            if (found) {
                hbClose(fd);
                if (buffer)
                    hbFree(buffer, size);
            }
        }
    } else {
        hbAssertFailed(1176, sFile);
        trace.error(sFillNullFile, m_instanceId);
    }
    return result;
}

int CHBGWavePlayer::fillStream(int index, CHBWaveStream *stream)
{
    CHBTrace trace(&traceFile);
    int result = 0;
    int size;
    void *buffer;
    if (index != INDEX_SYNTHESIZER) {
        int fd = getFile(index);
        if (fd == -1) {
            trace.error(sStreamOpenFailed, m_instanceId, index);
        } else {
            stream->rewind();
            stream->m_position = 0;
            stream->m_writePos = 0;
            size = findTag(fd, sData);
            bool found = false;
            if (size >= 0) {
                found = true;
                stream->m_size = size;
                buffer = hbAlloc(size);
                if (!buffer) {
                    trace.error(sStreamNoBuffer, m_instanceId);
                } else {
                    int count = hbRead(fd, buffer, size);
                    if (count < size)
                        trace.error(sStreamShortRead, m_instanceId);
                    if (count < 0) {
                        trace.error(sStreamError, m_instanceId, *errnoPtr(), hbStrerror(*errnoPtr()));
                        *errnoPtr() = 0;
                    }
                    if (stream->write(buffer, count) != count)
                        trace.error(sStreamShortWrite, m_instanceId, count);
                    stream->rewind();
                    result = 1;
                }
            } else {
                stream->m_size = 0;
                trace.error(sStreamNoData, m_instanceId);
            }
            if (found) {
                hbClose(fd);
                if (buffer)
                    hbFree(buffer, size);
            }
        }
    } else {
        stream->rewind();
        stream->m_position = 0;
        stream->m_writePos = 0;
        size = m_synthesizer.samplerate() - 1;
        size += size;
        buffer = hbMalloc(size);
        if (!buffer) {
            trace.error(sStreamNoBuffer, m_instanceId);
        } else {
            m_loopBody.rewind();
            int count = m_loopBody.read(buffer, size);
            m_loopBody.rewind();
            if (count != size) {
                trace.error(sStreamNoSamples, m_instanceId);
            } else {
                int fade = size >> 2;
                fadeIn((short *)buffer, fade);
                int offset = (size - fade) & ~3;
                fadeOut((short *)((char *)buffer + offset), size - offset);
                if (stream->write(buffer, size) != size)
                    trace.error(sStreamShortGenerated, m_instanceId, size);
                stream->rewind();
                result = 1;
            }
        }
    }
    return result;
}
