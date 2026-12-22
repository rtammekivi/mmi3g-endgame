/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN9CDiagFileC1EPKc=0x086f4e88 _ZN9CDiagFileD1Ev=0x086f4ef0 _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "libcImports.h"

#pragma interface

struct CMemoryRange {
    unsigned start() const __asm__("FUN_086f5fc0");
    unsigned size() const __asm__("FUN_086f5fd0");
    const char *directory() const __asm__("FUN_086f71b4");
    int id() const __asm__("FUN_086f5fe0");
    int m_0[4];
};

struct CMemoryRanges {
    CMemoryRange &at(int index) __asm__("FUN_086f6208");
    void remove(int from, int to) __asm__("FUN_086f6c48");
    int count() const { return m_count; }
    int m_count;
    int m_4[6];
};

struct CDiagTelegram {
    virtual void v0();
    virtual void v1();
    virtual CDiagTelegram *clone();
    unsigned size() __asm__("FUN_08fd6558");
    unsigned number(int index) __asm__("FUN_08fd6760");
    void append(int size, const void *data) __asm__("FUN_08fd6e2c");
    void setCount(unsigned short count) __asm__("FUN_08fd7054");
    void appendNumber(unsigned value) __asm__("FUN_08fd6fe4");
    void appendByte(int value) __asm__("FUN_08fd70c4");
};

CDiagTelegram *createTelegram(const void *data, int size) __asm__("FUN_08fd6fa4");

extern CMemoryRanges s_readable __asm__("d_09cf5c88");
extern CMemoryRanges s_writable __asm__("d_09cf5c6c");
extern CMemoryRanges s_erasable __asm__("d_09cf5c50");

extern const char s_fileName[] __asm__("s_095d28f0");

extern "C" int sprintf(char *text, const char *format, ...) __asm__("FUN_0804bf58");

class CDiagFile {
public:
    CDiagFile(const char *name);
    ~CDiagFile();
    int open(int mode) __asm__("FUN_086f541c");
    int seek(int position) __asm__("FUN_086f5294");
    int read(unsigned size, void **data, int *done) __asm__("FUN_086f5124");
    int m_0[66];
};

struct CDiagListener {
    virtual void v0();
    virtual void v1();
    virtual void failed(int reason, CDiagTelegram *telegram, int);
};

struct CMemoryRequest {
    int read(CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f7778");
    int findReadable(unsigned address, unsigned size) __asm__("FUN_086f731c");
    int findWritable(unsigned address, unsigned size) __asm__("FUN_086f7288");
    int m_0;
    CDiagListener *m_listener;
};

int CMemoryRequest::read(CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    if (request) {
        if (request->size() > 11) {
            unsigned address = request->number(0);
            unsigned offset = request->number(1);
            unsigned size = request->number(2);
            address += offset;
            int range = findReadable(address, size);
            if (range > -1) {
                char *name = new char[strlen(s_readable.at(range).directory()) + 13];
                if (name) {
                    int id = s_readable.at(range).id();
                    sprintf(name, s_fileName, s_readable.at(range).directory(), id);
                    CDiagFile file(name);
                    if (file.open(0) == 1) {
                        if (file.seek(address - s_readable.at(range).start()) == 1) {
                            void *data = 0;
                            int done = 0;
                            if (file.read(size, &data, &done) == 1) {
                                *answer = createTelegram(0, 0);
                                if (*answer) {
                                    (*answer)->append(done, data);
                                    result = 0;
                                }
                            } else if (m_listener) {
                                m_listener->failed(5, 0, 0);
                                result = 1;
                            }
                            if (data) {
                                delete[] (char *)data;
                                data = 0;
                            }
                        } else if (m_listener) {
                            m_listener->failed(5, 0, 0);
                            result = 1;
                        }
                    }
                    delete[] name;
                } else if (m_listener) {
                    m_listener->failed(4, 0, 0);
                    result = 1;
                }
            } else if (range == -1) {
                if (m_listener) {
                    m_listener->failed(5, 0, 0);
                    result = 1;
                }
            } else {
                range = findWritable(address, size);
                if (range > -1) {
                    char *name = new char[strlen(s_writable.at(range).directory()) + 13];
                    if (name) {
                        int id = s_writable.at(range).id();
                        sprintf(name, s_fileName, s_writable.at(range).directory(), id);
                        CDiagFile file(name);
                        if (file.open(0) == 1) {
                            if (file.seek(address - s_writable.at(range).start()) == 1) {
                                void *data = 0;
                                int done = 0;
                                if (file.read(size, &data, &done) == 1) {
                                    *answer = createTelegram(0, 0);
                                    (*answer)->append(done, data);
                                    result = 0;
                                } else if (m_listener) {
                                    m_listener->failed(5, 0, 0);
                                    result = 1;
                                }
                                if (data) {
                                    delete[] (char *)data;
                                    data = 0;
                                }
                            } else if (m_listener) {
                                m_listener->failed(5, 0, 0);
                                result = 1;
                            }
                        } else if (m_listener) {
                            m_listener->failed(4, 0, 0);
                            result = 1;
                        }
                        delete[] name;
                    }
                } else if (range == -1) {
                    if (m_listener) {
                        m_listener->failed(5, 0, 0);
                        result = 1;
                    }
                } else if (m_listener) {
                    createTelegram(0, 0);
                    CDiagTelegram *copy = request->clone();
                    m_listener->failed(12, copy, 0);
                    result = 1;
                }
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            CDiagTelegram *copy = request->clone();
            m_listener->failed(12, copy, 0);
            result = 1;
        }
    }
    return result;
}
