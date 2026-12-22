/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#pragma interface

struct CMemoryRange {
    unsigned start() const __asm__("FUN_086f5fc0");
    unsigned size() const __asm__("FUN_086f5fd0");
    int id() const __asm__("FUN_086f5fe0");
    int m_0[4];
};

struct CMemoryRanges {
    CMemoryRange &at(int index) __asm__("FUN_086f6208");
    int count() const { return m_count; }
    int m_count;
    int m_4[6];
};

struct CDiagTelegram {
    virtual void v0();
    virtual void v1();
    virtual int function();
    unsigned size() __asm__("FUN_08fd6558");
    unsigned number(int index) __asm__("FUN_08fd6760");
    void setCount(unsigned short count) __asm__("FUN_08fd7054");
    void appendNumber(unsigned value) __asm__("FUN_08fd6fe4");
    void appendByte(int value) __asm__("FUN_08fd70c4");
};

CDiagTelegram *createTelegram(const void *data, int size) __asm__("FUN_08fd6fa4");

extern CMemoryRanges s_readable __asm__("d_09cf5c88");
extern CMemoryRanges s_writable __asm__("d_09cf5c6c");
extern CMemoryRanges s_erasable __asm__("d_09cf5c50");

int describeRanges(int, int, CDiagTelegram **answer) __asm__("FUN_086f7be8");

int describeRanges(int, int, CDiagTelegram **answer)
{
    int result = 2;
    CDiagTelegram *telegram = createTelegram(0, 0);
    *answer = telegram;
    if (telegram) {
        int readable = s_readable.count();
        int writable = s_writable.count();
        telegram->setCount(readable + writable);
        (*answer)->appendNumber(0xf10000);
        int i;
        for (i = 0; i < readable; i++) {
            (*answer)->appendNumber(s_readable.at(i).id());
            (*answer)->appendByte(0);
            (*answer)->appendNumber(s_readable.at(i).start());
            (*answer)->appendNumber(s_readable.at(i).size());
        }
        for (i = 0; i < writable; i++) {
            (*answer)->appendNumber(s_writable.at(i).id());
            (*answer)->appendByte(255);
            (*answer)->appendNumber(s_writable.at(i).start());
            (*answer)->appendNumber(s_writable.at(i).size());
        }
        result = 0;
    }
    return result;
}

struct CDiagListener {
    virtual void v0();
    virtual void v1();
    virtual void failed(int reason, int function, int);
};

struct CMemoryRequest {
    int find(unsigned address, unsigned size) __asm__("FUN_086f6240");
    int findReadable(unsigned address, unsigned size) __asm__("FUN_086f731c");
    int findWritable(unsigned address, unsigned size) __asm__("FUN_086f7288");
    int start(CDiagTelegram *request) __asm__("FUN_086f7628");
    int write(CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f73b0");
    int read(CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f65b8");
    int erase(CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f6760");
    int answer(CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f62d4");
    int m_0;
    CDiagListener *m_listener;
};

int CMemoryRequest::answer(CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    if (request) {
        if (request->size() > 11) {
            unsigned start = request->number(0);
            unsigned offset = request->number(1);
            unsigned size = request->number(2);
            int status = find(start + offset, size);
            if (status > -1) {
                if (size) {
                    CDiagTelegram *telegram = createTelegram(0, 0);
                    *answer = telegram;
                    if (telegram) {
                        telegram->appendByte(40);
                        result = 0;
                    }
                } else if (m_listener) {
                    m_listener->failed(10, 0, 0);
                    result = 1;
                }
            } else if (status == -1) {
                if (m_listener) {
                    m_listener->failed(10, 0, 0);
                    result = 1;
                }
            } else if (m_listener) {
                createTelegram(0, 0);
                int function = request->function();
m_listener->failed(8, function, 0);
                result = 1;
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            int function = request->function();
m_listener->failed(8, function, 0);
            result = 1;
        }
    }
    return result;
}

int CMemoryRequest::start(CDiagTelegram *request)
{
    int result = 2;
    if (request) {
        if (request->size() > 7) {
            unsigned address = request->number(0);
            address += request->number(1);
            int index = findReadable(address, 0);
            if (index > -1) {
                if (address != s_readable.at(index).start()) {
                    if (m_listener) {
                        m_listener->failed(4, 0, 0);
                        result = 1;
                    }
                } else {
                    result = 0;
                }
            } else if (index == -2) {
                index = findWritable(address, 0);
                if (index > -1) {
                    if (address != s_writable.at(index).start()) {
                    if (m_listener) {
                        m_listener->failed(4, 0, 0);
                        result = 1;
                    }
                } else {
                    result = 0;
                }
                } else if (index == -2) {
                    if (m_listener) {
                        createTelegram(0, 0);
                        int function = request->function();
                        m_listener->failed(12, function, 0);
                        result = 1;
                    }
                }
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            int function = request->function();
            m_listener->failed(12, function, 0);
            result = 1;
        }
    }
    return result;
}

int CMemoryRequest::erase(CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    if (request) {
        if (request->size() > 11) {
            unsigned start = request->number(0);
            unsigned offset = request->number(1);
            unsigned size = request->number(2);
            unsigned address = start + offset;
            int index = find(address, size);
            if (index > -1) {
                if (address != s_erasable.at(index).start()) {
                    if (m_listener) {
                        m_listener->failed(9, 0, 0);
                        result = 1;
                    }
                } else if (size) {
                    if (m_listener) {
                        m_listener->failed(10, 0, 0);
                        result = 1;
                    }
                } else {
                    CDiagTelegram *telegram = createTelegram(0, 0);
                    *answer = telegram;
                    if (telegram) {
                        (*answer)->setCount(s_erasable.at(index).id());
                        result = 0;
                    }
                }
            } else if (index == -1) {
                if (m_listener) {
                    m_listener->failed(10, 0, 0);
                    result = 1;
                }
            } else if (m_listener) {
                createTelegram(0, 0);
                int function = request->function();
                m_listener->failed(8, function, 0);
                result = 1;
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            int function = request->function();
            m_listener->failed(8, function, 0);
            result = 1;
        }
    }
    return result;
}

int CMemoryRequest::write(CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    if (request) {
        if (request->size() > 11) {
            unsigned start = request->number(0);
            unsigned offset = request->number(1);
            unsigned size = request->number(2);
            unsigned address = start + offset;
            int index = findReadable(address, size);
            if (index > -1) {
                if (size) {
                    CDiagTelegram *telegram = createTelegram(0, 0);
                    *answer = telegram;
                    if (telegram) {
                        telegram->appendByte(40);
                        result = 0;
                    }
                } else if (m_listener) {
                    m_listener->failed(5, 0, 0);
                    result = 1;
                }
            } else if (index == -1) {
                if (m_listener) {
                    m_listener->failed(5, 0, 0);
                    result = 1;
                }
            } else {
                index = findWritable(address, size);
                if (index > -1) {
                    if (size) {
                        CDiagTelegram *telegram = createTelegram(0, 0);
                        *answer = telegram;
                        if (telegram) {
                            telegram->appendByte(40);
                            result = 0;
                        }
                    } else if (m_listener) {
                        m_listener->failed(5, 0, 0);
                        result = 1;
                    }
                } else if (index == -1) {
                    if (m_listener) {
                        m_listener->failed(5, 0, 0);
                        result = 1;
                    }
                } else if (m_listener) {
                    createTelegram(0, 0);
                    int function = request->function();
                    m_listener->failed(12, function, 0);
                    result = 1;
                }
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            int function = request->function();
            m_listener->failed(12, function, 0);
            result = 1;
        }
    }
    return result;
}

static inline unsigned short highWord(unsigned value)
{
    return value >> 16;
}

static inline unsigned char highByte(unsigned short value)
{
    return value >> 8;
}

int CMemoryRequest::read(CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    if (request) {
        if (request->size() > 11) {
            unsigned start = request->number(0);
            unsigned offset = request->number(1);
            unsigned size = request->number(2);
            unsigned address = start + offset;
            int index = find(address, size);
            if (index > -1) {
                CDiagTelegram *telegram = createTelegram(0, 0);
                *answer = telegram;
                if (telegram) {
                    offset = address - s_erasable.at(index).start();
                    (*answer)->appendByte(highByte(s_erasable.at(index).id()));
                    (*answer)->appendByte((unsigned char)s_erasable.at(index).id());
                    (*answer)->appendByte(highByte(highWord(offset)));
                    (*answer)->appendByte((unsigned char)highWord(offset));
                    (*answer)->appendByte(highByte(offset));
                    (*answer)->appendByte((unsigned char)offset);
                    (*answer)->appendByte(highByte(highWord(size)));
                    (*answer)->appendByte((unsigned char)highWord(size));
                    (*answer)->appendByte(highByte(size));
                    (*answer)->appendByte((unsigned char)size);
                    result = 0;
                }
            } else if (index == -1) {
                if (m_listener) {
                    m_listener->failed(10, 0, 0);
                    result = 1;
                }
            } else if (m_listener) {
                createTelegram(0, 0);
                int function = request->function();
                m_listener->failed(8, function, 0);
                result = 1;
            }
        } else if (m_listener) {
            createTelegram(0, 0);
            int function = request->function();
            m_listener->failed(8, function, 0);
            result = 1;
        }
    }
    return result;
}
