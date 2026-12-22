/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN9CDiagTextC1Ei=0x086f169c */
#include "CHBString.h"
#include "libcImports.h"

struct CDiagBuffer {
    virtual void v0();
    virtual void release();
    virtual CDiagBuffer *clone();
    int size() __asm__("FUN_08fd6558");
    int byteAt(int index) __asm__("FUN_08fd6760");
};

CDiagBuffer *createBuffer(int kind, int size) __asm__("FUN_08fd6fa4");
void addByte(CDiagBuffer *buffer, int value) __asm__("FUN_08fd6fe4");

struct CDiagListener {
    virtual void v0();
    virtual void v1();
    virtual void answer(int code, CDiagBuffer *data, int);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int fail(int code, const char *text);
};

struct CMemoryRange {
    unsigned start() const __asm__("FUN_086f5fc0");
};

struct CMemoryRanges {
    CMemoryRange &at(int index) __asm__("FUN_086f6208");
};

extern CMemoryRanges s_ranges __asm__("d_09cf5c50");
extern const char s_noInput[] __asm__("s_095d3100");
extern const char s_noFunction[] __asm__("s_095d3124");

struct CDiagHandler {
    int selectRange(CDiagBuffer *data) __asm__("FUN_086f63fc");
    int checkRange(CDiagBuffer *data) __asm__("FUN_086f64c0");
    int selectModule(CDiagBuffer *data) __asm__("FUN_086f7544");
    int removeRanges(CDiagBuffer *data) __asm__("FUN_086f6d2c");
    int evaluate(int function, CDiagBuffer *data, CDiagBuffer **result) __asm__("FUN_086f9428");
    int findRange(unsigned address, int size) __asm__("FUN_086f6240");
    int findModule(unsigned address, int size) __asm__("FUN_086f7288");
    int findBlock(unsigned address, int size) __asm__("FUN_086f731c");
    int removeRange(int id) __asm__("FUN_086f6cc0");
    int m_0;
    CDiagListener *m_listener;
};

int CDiagHandler::selectRange(CDiagBuffer *data)
{
    int result = 2;
    if (data) {
        if (data->size() > 7u) {
            unsigned address = data->byteAt(0);
            int size = data->byteAt(1);
            int range = findRange(address + size, 0);
            if (range > -1) {
                result = 0;
            } else if (range == -2) {
                if (m_listener) {
                    createBuffer(0, 0);
                    result = 1;
                    CDiagBuffer *copy = data->clone();
                    m_listener->answer(8, copy, 0);
                }
            }
        } else {
            if (m_listener) {
                createBuffer(0, 0);
                result = 1;
                CDiagBuffer *copy = data->clone();
                m_listener->answer(8, copy, 0);
            }
        }
    }
    return result;
}

int CDiagHandler::checkRange(CDiagBuffer *data)
{
    int result = 2;
    if (data) {
        if (data->size() > 7u) {
            unsigned address = data->byteAt(0);
            address += data->byteAt(1);
            int range = findRange(address, 0);
            if (range >= 0) {
                if (address != s_ranges.at(range).start()) {
                    if (m_listener) {
                        m_listener->answer(9, 0, 0);
                        result = 1;
                    }
                } else {
                    result = 0;
                }
            } else {
                if (m_listener) {
                    createBuffer(0, 0);
                    result = 1;
                    CDiagBuffer *copy = data->clone();
                    m_listener->answer(8, copy, 0);
                }
            }
        } else {
            if (m_listener) {
                createBuffer(0, 0);
                result = 1;
                CDiagBuffer *copy = data->clone();
                m_listener->answer(8, copy, 0);
            }
        }
    }
    return result;
}

int CDiagHandler::selectModule(CDiagBuffer *data)
{
    int result = 2;
    if (data) {
        if (data->size() > 7u) {
            unsigned address = data->byteAt(0);
            address += data->byteAt(1);
            int range = findBlock(address, 0);
            if (range > -1) {
                result = 0;
            } else if (range == -2) {
                range = findModule(address, 0);
                if (range > -1) {
                    result = 0;
                } else if (range == -2) {
                    if (m_listener) {
                        createBuffer(0, 0);
                        result = 1;
                        CDiagBuffer *copy = data->clone();
                        m_listener->answer(12, copy, 0);
                    }
                }
            }
        } else {
            if (m_listener) {
                createBuffer(0, 0);
                result = 1;
                CDiagBuffer *copy = data->clone();
                m_listener->answer(12, copy, 0);
            }
        }
    }
    return result;
}

struct CDiagText {
    CDiagText(int);
    int m_0;
};

void readBytes(CDiagBuffer *buffer, unsigned char *to, CDiagText *text) __asm__("FUN_08fd648c");

int CDiagHandler::removeRanges(CDiagBuffer *data)
{
    int result = 2;
    if (data) {
        if (data->size() == 2) {
            unsigned char *bytes = new unsigned char[data->size()];
            if (bytes) {
                CDiagText text(0);
                readBytes(data, bytes, &text);
                int id = bytes[1] | bytes[0] << 8;
                delete[] bytes;
                if (removeRange(id) == 1) {
                    result = 0;
                } else if (m_listener) {
                    m_listener->answer(11, 0, 0);
                    result = 1;
                }
            }
        } else if (m_listener) {
            m_listener->answer(11, 0, 0);
            result = 1;
        }
    }
    return result;
}

int CDiagHandler::evaluate(int function, CDiagBuffer *data, CDiagBuffer **result)
{
    if (!data) {
        if (m_listener)
            return m_listener->fail(2049, s_noInput);
        return 2;
    }
    if (!function) {
        unsigned char next = 1;
        unsigned char bit;
        int mask = data->byteAt(0);
        for (bit = 0; bit < 8; bit++) {
            int flag = 1 << bit;
            if (mask & flag) {
                CDiagBuffer *value = createBuffer(0, 0);
                addByte(value, data->byteAt(next));
                if (m_listener)
                    m_listener->answer(bit + 1, value, 0);
                next++;
                if (value)
                    value->release();
            }
        }
        *result = data->clone();
        return 0;
    }
    if (m_listener)
        return m_listener->fail(2049, s_noFunction);
    return 2;
}
