/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBParaBool.h"

extern const CHBTraceInfo traceReadFromStream __asm__("d_09a6ba4c");
extern const CHBTraceInfo traceValidateStream __asm__("d_09a6ba40");
extern const char msgReadError[] __asm__("s_093d8c60");
extern const char msgValidateError[] __asm__("s_093d8c7c");

int CHBParaBool::recover()
{
    int recovered = 0;
    switch (m_error) {
    case PARAMETER_OK:
        recovered = 1;
        break;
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
    case PARAMETER_BAD_POSITION:
        m_error = PARAMETER_OK;
        if (isValidValue())
            recovered = 1;
        break;
    }
    return recovered;
}

int CHBParaBool::readFromStream(CHBStream *stream, int statusOnly)
{
    int result = 0;
    CHBTrace trace(&traceReadFromStream);
    if (stream) {
        unsigned char value = 0;
        int count = stream->read(&value, size());
        if (count == size()) {
            m_requested = value == 1;
            if (statusOnly || !mostConfiguration()->keepsSetValues())
                m_current = m_requested;
            m_error = PARAMETER_OK;
            setPending(1);
            setRequested(1);
            result = 1;
        } else {
            m_error = PARAMETER_BAD_STREAM;
            trace.warning(msgReadError);
        }
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    return result;
}

int CHBParaBool::validateStream(CHBStream *stream)
{
    int result = 0;
    CHBTrace trace(&traceValidateStream);
    if (stream) {
        unsigned char value;
        int count = stream->read(&value, size());
        if (count == size()) {
            if (value <= 1)
                result = 1;
            else
                m_error = PARAMETER_OUT_OF_RANGE;
        } else {
            m_error = PARAMETER_BAD_STREAM;
        }
    } else {
        m_error = PARAMETER_NO_STREAM;
    }
    if (!result && m_error != PARAMETER_BAD_STREAM)
        trace.warning(msgValidateError);
    return result;
}
