/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"

struct CZlibStream {
    const char *m_nextIn;
    unsigned m_availableIn;
    unsigned m_totalIn;
    char *m_nextOut;
    unsigned m_availableOut;
    unsigned m_totalOut;
    int m_18[8];
};

int zlibRun(CZlibStream *stream, int flush) __asm__("FUN_08f4e064");
int zlibEnd(CZlibStream *stream) __asm__("FUN_08f4df34");

struct CSwdlFile {
    int write(const char *name, const char *data, int size) __asm__("FUN_086ec9b4");
    int read(const char *name, char *data, int size) __asm__("FUN_086ec930");
    int m_0;
};

class CAWriteFFSDataTarget {
public:
    int flush() __asm__("FUN_086e59ac");
    int m_0;
    CSwdlFile m_file;
    int m_8[9];
    CASWDLString m_name;
    short m_outputSize;
    char *m_input;
    char *m_output;
    short m_inputSize;
    int m_isRaw;
    int m_isOpen;
    CZlibStream m_stream;
};

int CAWriteFFSDataTarget::flush()
{
    int ok = 1;
    if (m_isRaw) {
        ok = m_file.write(m_name.c_str(), m_input, m_inputSize) != -1;
    } else {
        int outputSize = m_outputSize;
        m_stream.m_nextIn = m_input;
        m_stream.m_availableIn = m_inputSize;
        int result;
        for (;;) {
            m_stream.m_nextOut = m_output;
            m_stream.m_availableOut = outputSize;
            result = zlibRun(&m_stream, 4);
            if (result == 1)
                break;
            if (result || m_file.write(m_name.c_str(), m_output, m_stream.m_totalOut) == -1) {
                ok = 0;
                break;
            }
            m_stream.m_totalOut = 0;
        }
        if (ok) {
            if (m_file.write(m_name.c_str(), m_output, m_stream.m_totalOut) == -1) {
                ok = 0;
            } else {
                m_stream.m_nextOut = m_output;
                m_stream.m_availableOut = outputSize;
                m_isOpen = 0;
                if (zlibEnd(&m_stream))
                    ok = 0;
            }
        }
    }
    if (m_isOpen) {
        m_isOpen = 0;
        ok = !zlibEnd(&m_stream) && ok;
    }
    return ok;
}


class CAReadFFSDataSource {
public:
    virtual void v0();
    virtual int close();
    int fill() __asm__("FUN_086e66e8");
    int deflate() __asm__("FUN_086e666c");
    int fillBuffer() __asm__("FUN_086e67f8");
    CSwdlFile m_file;
    int m_8[9];
    CASWDLString m_name;
    int m_38[3];
    int m_44[2];
    unsigned short m_inputSize;
    char *m_input;
    char *m_output;
    unsigned m_position;
    unsigned m_available;
    unsigned m_consumed;
    int m_written;
    int m_isFinished;
    CZlibStream m_stream;
    int m_isRaw;
    int m_isPacking;
    int m_ac;
    unsigned m_size;
};

int CAReadFFSDataSource::fill()
{
    int result = 0;
    m_available += m_consumed;
    m_stream.m_nextOut = m_output;
    m_stream.m_availableOut = m_inputSize;
    while (m_stream.m_availableOut && m_stream.m_availableIn) {
        result = zlibRun(&m_stream, 0);
        if (result == 1)
            break;
        if (result)
            break;
        if (!m_stream.m_availableOut)
            break;
        if (m_stream.m_totalIn < m_size) {
            int size = m_file.read(m_name.c_str(), m_input, m_inputSize);
            if (size == -1) {
                m_available = 0;
                result = -100;
                break;
            }
            m_available = size;
            m_stream.m_nextIn = m_input;
            m_stream.m_availableIn = size;
        }
    }
    while (m_stream.m_availableOut && m_stream.m_totalIn >= m_size) {
        result = zlibRun(&m_stream, 4);
        if (result == 1)
            break;
        if (result)
            break;
    }
    if (result == 1) {
        m_written = m_stream.m_totalOut;
        m_isFinished = result;
    }
    return result == 0 || result == 1;
}

int CAReadFFSDataSource::fillBuffer()
{
    int result = 0;
    if ((m_isPacking && m_isRaw) || (!m_isPacking && !m_isRaw)) {
        if (m_position < m_available) {
            result = 1;
        } else {
            m_consumed = m_available;
            int size = m_file.read(m_name.c_str(), m_input, m_inputSize);
            if (size == -1) {
                m_available = 0;
                close();
                result = 0;
            } else {
                m_available = size;
                if (size) {
                    result = 1;
                    m_available = m_consumed + size;
                }
            }
        }
    } else if (m_consumed > m_position || m_position >= m_stream.m_totalOut) {
        m_consumed = m_stream.m_totalOut;
        if (!m_stream.m_availableIn && m_stream.m_totalIn < m_size) {
            int size = m_file.read(m_name.c_str(), m_input, m_inputSize);
            if (size == -1) {
                m_available = 0;
                close();
            } else {
                m_available = size;
                m_stream.m_nextIn = m_input;
                m_stream.m_availableIn = size;
            }
        }
        if (!m_isPacking)
            result = fill();
        else
            result = deflate();
    } else {
        result = 1;
    }
    return result;
}
