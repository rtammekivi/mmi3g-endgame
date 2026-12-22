/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBParaStream.h"

const void *streamData(const CHBMessageStream *stream) __asm__("FUN_0807d964");
int isEqual(const CHBMessageStream &first, const CHBMessageStream &second) __asm__("FUN_0807d8e4");
void appendStream(CHBMessageStream *stream, CHBStream *source, unsigned length) __asm__("FUN_0807db64");

extern const CHBTraceInfo traceSetValueStream __asm__("d_09a6b98c");
extern const CHBTraceInfo traceWriteToStream __asm__("d_09a6b980");
extern const CHBTraceInfo traceReadFromStream __asm__("d_09a6b974");
extern const CHBTraceInfo traceValidateStream __asm__("d_09a6b968");
extern const char msgTooLong[] __asm__("s_093d85e4");
extern const char msgSetError[] __asm__("s_093d8608");
extern const char msgWriteError[] __asm__("s_093d8620");
extern const char msgValidateError[] __asm__("s_093d8638");

int CHBParaStream::setValueStream(const CHBMessageStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceSetValueStream);
    if (stream) {
        if (m_limited) {
            if (stream->m_size <= m_maxLength) {
                if (!isEqual(m_current, *stream) || !isValid())
                    setChanged(1);
                m_current = *stream;
                setPending(0);
                setValid(1);
                m_error = PARAMETER_OK;
                result = 1;
            } else {
                trace.error(msgTooLong, stream->m_size, m_maxLength);
                m_error = PARAMETER_BAD_LENGTH;
            }
        } else {
            if (!isEqual(m_current, *stream) || !isValid())
                setChanged(1);
            m_current = *stream;
            setPending(0);
            setValid(1);
            m_error = PARAMETER_OK;
            result = 1;
        }
    } else {
        m_error = PARAMETER_OUT_OF_RANGE;
    }
    if (!result)
        trace.warning(msgSetError);
    return result;
}

int CHBParaStream::recover()
{
    int recovered = 0;
    switch (m_error) {
    case PARAMETER_OK:
        recovered = 1;
        break;
    case PARAMETER_BAD_LENGTH:
    case PARAMETER_OUT_OF_RANGE:
        m_error = PARAMETER_OK;
        if (isValidValue())
            recovered = 1;
        break;
    case PARAMETER_NOT_SET:
        m_error = PARAMETER_OK;
        if (isValidValue())
            recovered = 1;
        break;
    }
    return recovered;
}

int CHBParaStream::writeToStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceWriteToStream);
    if (stream) {
        const void *data = streamData(&m_current);
        int size = m_current.m_size;
        result = size == stream->write(data, size);
        if (!result) {
            trace.error(msgWriteError);
            m_error = PARAMETER_BAD_LENGTH;
        }
    }
    return result;
}

int CHBParaStream::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    CHBTrace trace(&traceReadFromStream);
    if (stream) {
        CHBMessageStream unused;
        if (stream->m_size) {
            unsigned length = m_limited ? m_maxLength : stream->m_size;
            CHBMessageStream value;
            m_requested = value;
            appendStream(&m_requested, stream, length);
            if (statusOnly || !mostConfiguration()->keepsSetValues())
                m_current = m_requested;
            setPending(1);
            setRequested(1);
            resetError();
            result = 1;
        } else {
            CHBMessageStream value;
            m_requested = value;
            if (statusOnly || !mostConfiguration()->keepsSetValues())
                m_current = m_requested;
            setPending(1);
            setRequested(1);
            resetError();
            result = 1;
        }
    } else {
        m_error = PARAMETER_BAD_LENGTH;
    }
    return result;
}

int CHBParaStream::validateStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceValidateStream);
    if (stream) {
        if (m_limited == 1) {
            char *data = new char[m_maxLength];
            unsigned count = stream->read(data, m_maxLength);
            if (count == 0)
                result = 1;
            else if (count <= m_maxLength)
                result = 1;
            else
                m_error = PARAMETER_BAD_LENGTH;
            delete[] data;
        } else {
            char *data = new char[20];
            int count = stream->read(data, 20);
            if (count) {
                while (count == 20)
                    count = stream->read(data, 20);
            }
            result = 1;
            delete[] data;
        }
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgValidateError);
    return result;
}
