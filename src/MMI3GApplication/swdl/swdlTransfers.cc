/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"

int openDevice(const char *name, int flags, int mode) __asm__("FUN_086e86f4");
void *createDeviceFile(void *owner, int fd) __asm__("FUN_086edb90");
void *openDeviceFile(int, void *owner, const CHBString &name, unsigned mode) __asm__("FUN_086de224");

void *openDeviceFile(int, void *owner, const CHBString &name, unsigned mode)
{
    void *file = 0;
    int fd = -1;
    switch (mode) {
    case 0:
        fd = openDevice(name.c_str(), 0, 0);
        break;
    case 1:
        fd = openDevice(name.c_str(), 1, 0);
        break;
    case 2:
        fd = openDevice(name.c_str(), 409, 438);
        break;
    case 3:
        fd = openDevice(name.c_str(), 2, 0);
        break;
    }
    if (fd != -1)
        file = createDeviceFile(owner, fd);
    return file;
}

struct CSwdlVersionKey {
    int kind() __asm__("FUN_086e3330");
    int m_0;
    union {
        unsigned m_word;
        unsigned char m_bytes[4];
    };
    unsigned char m_8;
};

int CSwdlVersionKey::kind()
{
    int kind = 4;
    if (m_8 == m_bytes[0] && m_8)
        kind = 0;
    else if (!(m_word & 0x00ff00ff) && m_bytes[3])
        kind = 3;
    else if (!(m_word & 0xffff00ff) && m_bytes[1])
        kind = 1;
    else if (!m_8 || !m_word)
        kind = 2;
    return kind;
}

struct CSwdlSource {
    virtual void v0();
    virtual void v1();
    virtual int read(char *value);
    virtual void v3();
    virtual void v4();
    virtual int readSize(int *size);
};

struct CSwdlSink {
    void open() __asm__("FUN_08682738");
    void write(const char &value) __asm__("FUN_0868275c");
};

int copyBytes(CSwdlSource *from, CSwdlSink *to) __asm__("FUN_086ee404");

int copyBytes(CSwdlSource *from, CSwdlSink *to)
{
    to->open();
    int size = 0;
    if (!from->readSize(&size))
        return 0;
    for (int i = 0; i < size; i++) {
        char value = 0;
        if (!from->read(&value))
            return 0;
        to->write(value);
    }
    return 1;
}
