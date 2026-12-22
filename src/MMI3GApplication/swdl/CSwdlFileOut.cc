/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZTV12CSwdlFileOut=0x095ce7ec _ZTV15CSwdlFileOutZip=0x095ce8e0 _ZN15CSwdlFileOutputC2Ev=0x086e4458 _ZN18CSwdlFileOutputZipC2Ev=0x086ee3a0 _ZN13CSwdlFileNameC1Ev=0x086ec61c _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZTV16CSwdlFlashAccess=0x095ce68c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 */
#include "CASWDLString.h"
#include "libcImports.h"

#pragma interface

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();
    void *m_vtable;
    void *m_mutex;
};

extern char s_usersMutex[] __asm__("d_09cf588c");
extern const char s_accessFile[] __asm__("s_095ce69c");
extern const char s_noName[] __asm__("d_095ce8a4");
extern const char s_closedName[] __asm__("d_095ce958");
extern const char s_zlibVersion[] __asm__("s_095ce938");

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    virtual void release();
    void lockAll() __asm__("FUN_086e2cf0");
    void lockFlash() __asm__("FUN_086e2d50");
    void lockDevice() __asm__("FUN_086e2db0");
    void startWatch() __asm__("FUN_086e2df8");
    void close() __asm__("FUN_086e3080");

    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

CSwdlFlashAccess::CSwdlFlashAccess(int exclusive, int flash, int lock, int watch) : m_4(0), m_8(0), m_c(0), m_10(0)
{
    CSwdlDeviceLock guard(s_usersMutex);
    if (exclusive) {
        if (flash)
            hbAssertFailed(64, s_accessFile);
        lockAll();
    }
    if (flash)
        lockFlash();
    if (lock)
        lockDevice();
    if (watch)
        startWatch();
}

struct CSwdlStream {
    unsigned char *m_nextIn;
    unsigned m_availableIn;
    unsigned m_totalIn;
    unsigned char *m_nextOut;
    unsigned m_availableOut;
    unsigned m_totalOut;
    char *m_message;
    void *m_state;
    void *m_alloc;
    void *m_free;
    void *m_opaque;
    int m_dataType;
    unsigned m_adler;
    unsigned m_reserved;
};

class CSwdlFileName {
public:
    CSwdlFileName();
    int create(const char *name) __asm__("FUN_086ecdfc");
    int open(const char *name) __asm__("FUN_086ece18");
    int prepare(const char *name, int from, int size) __asm__("FUN_086ec8d8");
    int read(const char *name, const void *data, int size) __asm__("FUN_086ec9b4");
    int copy(const char *from, const char *to) __asm__("FUN_086ec338");
    int close(const char *name) __asm__("FUN_086ecf24");
    int m_0[10];
};

class CSwdlFileOutput {
public:
    CSwdlFileOutput();
    virtual void v0();
    virtual void v1();
    virtual int release();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int prepareFile(const CASWDLString &name);
};

class CSwdlFileOutputZip {
public:
    CSwdlFileOutputZip();
    virtual void v0();
};

class CSwdlFileOut : public CSwdlFileOutput {
public:
    CSwdlFileOut();
    virtual void close();
    int open(const CASWDLString &name, int isRaw) __asm__("FUN_086e5588");
    int openStream() __asm__("FUN_086e5544");
    int prepare(int size) __asm__("FUN_086e4acc");
    int copy(const CASWDLString &from, const CASWDLString &to) __asm__("FUN_086e4e48");
    int write(const void *data, unsigned size) __asm__("FUN_086e5814");
    int flush() __asm__("FUN_086e58c8");
    int close(int) __asm__("FUN_086e5ac0");
    int finish() __asm__("FUN_086e59ac");

    CSwdlFileName m_file;
    CASWDLString m_name;
    short m_block;
    unsigned char *m_data;
    unsigned char *m_40;
    short m_used;
    int m_isOpen;
    int m_4c;
    CSwdlStream m_stream;
    int m_88;
    CSwdlFlashAccess m_access;
};

CSwdlFileOut::CSwdlFileOut()
    : m_block(4095), m_data(0), m_40(0), m_used(0), m_isOpen(0), m_4c(0), m_88(0), m_access(0, 0, 0, 0)
{
    m_stream.m_nextIn = 0;
    m_stream.m_availableIn = 0;
    m_stream.m_totalIn = 0;
    m_stream.m_nextOut = 0;
    m_stream.m_availableOut = 0;
    m_stream.m_totalOut = 0;
    m_stream.m_message = 0;
    m_stream.m_state = 0;
    m_stream.m_alloc = 0;
    m_stream.m_free = 0;
    m_stream.m_opaque = 0;
    m_stream.m_dataType = 0;
    m_stream.m_adler = 0;
    m_stream.m_reserved = 0;
}

int CSwdlFileOut::prepare(int size)
{
    int result = 0;
    if (!m_name.isEmpty() && m_isOpen) {
        result = m_file.prepare(m_name.c_str(), 0, size) != -1;
        if (result)
            m_used = 0;
    }
    return result;
}

void normalize(CASWDLString &name) __asm__("FUN_08686554");
const char *pathOf(const CASWDLString &name) __asm__("FUN_08609c86");

int CSwdlFileOut::copy(const CASWDLString &from, const CASWDLString &to)
{
    CASWDLString source(from);
    normalize(source);
    CASWDLString target(to);
    normalize(target);
    prepareFile(target);
    const char *sourcePath = source.c_str();
    return m_file.copy(sourcePath, target.c_str()) != -1;
}

int deflateInit(CSwdlStream *stream, int level, const char *version, int size) __asm__("FUN_08f4ea1c");
int deflate(CSwdlStream *stream, int flush) __asm__("FUN_08f4e064");
int deflateEnd(CSwdlStream *stream) __asm__("FUN_08f4df34");
int inflateInit(CSwdlStream *stream, const char *version, int size) __asm__("FUN_08f4c908");
int inflateEnd(CSwdlStream *stream) __asm__("FUN_08f4db28");
int inflate(CSwdlStream *stream, int flush) __asm__("FUN_08f4c9e8");

class CSwdlFileOutZip : public CSwdlFileOutputZip {
public:
    CSwdlFileOutZip();
    virtual int close() __asm__("FUN_086e63c4");
    int openStream() __asm__("FUN_086e62b8");
    int readBlock() __asm__("FUN_086e666c");
    int prepare(int size) __asm__("FUN_086e6f1c");
    int isComplete() __asm__("FUN_086e6e38");
    int readByte(unsigned char *value) __asm__("FUN_086e65b8");

    CSwdlFileName m_file;
    CASWDLString m_name;
    CASWDLString m_target;
    int m_44;
    int m_48;
    unsigned short m_block;
    int m_50;
    unsigned char *m_buffer;
    unsigned m_position;
    int m_5c;
    int m_60;
    unsigned m_total;
    int m_finished;
    CSwdlStream m_stream;
    int m_packing;
    int m_unpacking;
    int m_isStreamOpen;
    unsigned m_size;
    CSwdlFlashAccess m_access;
};

CSwdlFileOutZip::CSwdlFileOutZip()
    : m_44(0), m_48(0), m_block(4095), m_50(0), m_buffer(0), m_position(0), m_5c(0), m_60(0), m_total(0),
      m_finished(0), m_packing(0), m_unpacking(1), m_isStreamOpen(0), m_size(0), m_access(0, 0, 0, 0)
{
    m_stream.m_nextIn = 0;
    m_stream.m_availableIn = 0;
    m_stream.m_totalIn = 0;
    m_stream.m_nextOut = 0;
    m_stream.m_availableOut = 0;
    m_stream.m_totalOut = 0;
    m_stream.m_message = 0;
    m_stream.m_state = 0;
    m_stream.m_alloc = 0;
    m_stream.m_free = 0;
    m_stream.m_opaque = 0;
    m_stream.m_dataType = 0;
    m_stream.m_adler = 0;
    m_stream.m_reserved = 0;
}

int CSwdlFileOutZip::openStream()
{
    if (!m_unpacking && m_packing) {
        if (m_isStreamOpen)
            deflateEnd(&m_stream);
        m_stream.m_alloc = 0;
        m_stream.m_free = 0;
        m_stream.m_opaque = 0;
        int error = deflateInit(&m_stream, -1, s_zlibVersion, 56);
        m_isStreamOpen = error == 0;
        return error == 0;
    }
    if (!m_packing && m_unpacking) {
        if (m_isStreamOpen)
            inflateEnd(&m_stream);
        m_stream.m_alloc = 0;
        m_stream.m_free = 0;
        m_stream.m_opaque = 0;
        int error = inflateInit(&m_stream, s_zlibVersion, 56);
        m_isStreamOpen = error == 0;
        return error == 0;
    }
    return 1;
}

int CSwdlFileOutZip::readBlock()
{
    int result = 0;
    m_5c += m_60;
    m_stream.m_nextOut = m_buffer;
    m_stream.m_availableOut = m_block;
    while (m_stream.m_availableOut) {
        result = inflate(&m_stream, 0);
        if (result != 0)
            break;
    }
    if (result == 1) {
        m_total = m_stream.m_totalOut;
        m_finished = result;
    }
    return result == 0 || result == 1 || result == -5;
}

int CSwdlFileOutZip::prepare(int size)
{
    int result = 0;
    if (!m_name.isEmpty() && m_packing && m_unpacking) {
        result = m_file.prepare(m_name.c_str(), 0, size) != -1;
        if (result) {
            m_position = 0;
            m_60 = size;
            m_5c = 0;
        }
    }
    return result;
}

int CSwdlFileOutZip::isComplete()
{
    int result = 1;
    if (!m_name.isEmpty() && m_size) {
        if ((m_unpacking && m_packing) || (!m_unpacking && !m_packing))
            result = m_position >= m_size;
        else
            result = m_finished && m_position >= m_total;
    }
    return result;
}

int CSwdlFileOutZip::readByte(unsigned char *value)
{
    if (!m_buffer || !m_50)
        return 0;
    int result = 0;
    if ((m_unpacking && m_packing) || (!m_unpacking && !m_packing)) {
        if (m_position < (unsigned)m_5c) {
            *value = ((unsigned char *)m_50)[m_position - m_60];
            result = 1;
            m_position++;
        }
    } else if (m_finished && m_position >= m_total) {
        if (!m_unpacking) {
            m_isStreamOpen = 0;
            deflateEnd(&m_stream);
        } else {
            m_isStreamOpen = 0;
            inflateEnd(&m_stream);
        }
        result = 0;
    } else if (m_position < m_stream.m_totalOut && m_position - m_60 < m_block) {
        *value = m_buffer[m_position - m_60];
        result = 1;
        m_position++;
    }
    return result;
}

int CSwdlFileOut::write(const void *data, unsigned size)
{
    int result = 1;
    if (m_isOpen) {
        result = m_file.read(m_name.c_str(), data, size) != -1;
    } else {
        m_stream.m_nextIn = (unsigned char *)data;
        m_stream.m_availableIn = size;
        unsigned block = m_block;
        while (m_stream.m_totalOut < block && m_stream.m_availableIn) {
            m_stream.m_nextOut = m_40;
            m_stream.m_availableOut = block;
            if (deflate(&m_stream, 0) || m_file.read(m_name.c_str(), m_40, m_stream.m_totalOut) == -1) {
                result = 0;
                break;
            }
            m_stream.m_totalOut = 0;
        }
    }
    return result;
}

int CSwdlFileOut::flush()
{
    int result;
    if (m_isOpen)
        result = m_file.read(m_name.c_str(), m_data, m_used) != -1;
    else
        result = write(m_data, m_used);
    m_used = 0;
    return result;
}

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

int CSwdlFileOut::close(int)
{
    int result = 1;
    m_access.close();
    m_88 = 0;
    if (!m_name.isEmpty()) {
        int finished = finish();
        int closed = m_file.close(m_name.c_str()) != -1;
        result = 0;
        if (closed) {
            if (finished)
                result = 1;
        }
    }
    if (m_data) {
        delete[] m_data;
        m_data = 0;
    }
    if (m_40) {
        delete[] m_40;
        m_40 = 0;
    }
    assignText(m_name, CASWDLString(s_noName));
    return result;
}

extern const char s_sharedMemory[] __asm__("s_095ce870");
extern const char s_tmp[] __asm__("s_095ce87c");
extern const char s_packedSuffix[] __asm__("s_095ce89c");
extern const char s_packedUpperSuffix[] __asm__("s_095ce8a0");

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
void normalize(CASWDLString &name) __asm__("FUN_08686554");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int operator==(const CASWDLString &a, const char *b) __asm__("FUN_08609d2c");

int CSwdlFileOut::open(const CASWDLString &name, int isRaw)
{
    m_used = 0;
    if (!m_data)
        m_data = new unsigned char[m_block];
    if (!m_40)
        m_40 = new unsigned char[m_block];
    if (!m_name.isEmpty())
        release();
    int isVolatile;
    if ((isVolatile = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0)))
        m_access.lockAll();
    else
        m_access.lockFlash();
    m_isOpen = isRaw;
    CASWDLString path(name);
    normalize(path);
    int isComplete;
    if ((isComplete = m_isOpen || path.mid(path.length() - 2) == s_packedSuffix
            || path.mid(path.length() - 2) == s_packedUpperSuffix))
        assignText(m_name, path);
    else
        assignText(m_name, path + CASWDLString(s_packedSuffix));
    int result = 0;
    if (m_data && m_40 && openStream()) {
        if (m_88)
            result = m_file.create(m_name.c_str()) != -1;
        else
            result = m_file.open(m_name.c_str()) != -1;
    }
    if (!result)
        release();
    return result;
}

int CSwdlFileOutZip::close()
{
    int isClosed = 1;
    m_access.close();
    m_5c = 0;
    m_60 = 0;
    if (m_50) {
        delete[] (unsigned char *)m_50;
        m_50 = 0;
    }
    if (m_buffer) {
        delete[] m_buffer;
        m_buffer = 0;
    }
    m_position = 0;
    if (!m_name.isEmpty())
        isClosed = m_file.close(m_name.c_str()) != -1;
    assignText(m_name, CASWDLString(s_closedName));
    if (!m_unpacking && m_packing && m_isStreamOpen) {
        m_isStreamOpen = 0;
        isClosed = isClosed && deflateEnd(&m_stream) == 0;
    } else if (m_unpacking && !m_packing && m_isStreamOpen) {
        m_isStreamOpen = 0;
        isClosed = inflateEnd(&m_stream) == 0 && isClosed;
    }
    return isClosed;
}
