/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringD1Ev=0x0804fd4c */
#include "CHBString.h"

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int hasData(int timeout);
    virtual void vf12();
    virtual void vf16();
    virtual int read(void *data, unsigned size);
};

CHBInputStream &operator>>(CHBInputStream &stream, int &size) __asm__("FUN_08047cc4");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &string) __asm__("FUN_080500e4");

CHBInputStream &operator>>(CHBInputStream &stream, CHBString &string)
{
    int size = 0;
    stream >> size;
    char *text = new char[size + 1];
    if (size)
        stream.read(text, size);
    text[size] = 0;
    CHBString value(text);
    string = value;
    delete[] text;
    return stream;
}
