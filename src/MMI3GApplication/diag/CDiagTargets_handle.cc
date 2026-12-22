/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fno-gcse */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "libcImports.h"

#pragma interface

struct CDiagBuffer {
    int size() __asm__("FUN_08fd6558");
    int byteAt(int index) __asm__("FUN_08fd6760");
    void copyTo(char *text) __asm__("FUN_08fd64e8");
};

CDiagBuffer *createBuffer(int size, const char *data) __asm__("FUN_08fd6fa4");
void addByte(CDiagBuffer *buffer, int value) __asm__("FUN_08fd6fe4");
void addShort(CDiagBuffer *buffer, int value) __asm__("FUN_08fd701c");
void addBytes(CDiagBuffer *buffer, int size, const char *data) __asm__("FUN_08fd6e2c");

class CDiagTarget {
public:
    virtual void v0();
    virtual void v1();
    virtual int select(int index);
    virtual int start();
    virtual int read(int index, const char **data, int *size);
    virtual int write(const char *data, int size);
    virtual int state();
    virtual int version();
    virtual int prepare(int index);
    void setName(const char *name) __asm__("FUN_086f4f9c");
    const char *name() __asm__("FUN_086f4464");
};

struct CDiagTargets {
    int handle(unsigned request, int id, CDiagBuffer *input, CDiagBuffer *&output) __asm__("FUN_086f46cc");
    CDiagTarget *find(int id) __asm__("FUN_086f468c");
};

int CDiagTargets::handle(unsigned request, int id, CDiagBuffer *input, CDiagBuffer *&output)
{
    CDiagTarget *target = find(id);
    int result = 1;
    char *text = 0;
    int size = 0;
    if (!target)
        return 0;
    switch (request) {
    case 1:
    case 7:
        if (!input)
            return 0;
        size = input->size();
        text = new char[size + 1];
        if (!text)
            return 0;
        input->copyTo(text);
        text[size] = 0;
        break;
    case 2:
    case 5:
    case 6:
    case 24:
        output = createBuffer(0, 0);
        break;
    }
    switch (request) {
    case 1:
        target->setName(text);
        break;
    case 2: {
        int length = strlen(target->name());
        addBytes(output, length, target->name());
        break;
    }
    case 8:
        if (input)
            result = target->select(input->byteAt(0));
        break;
    case 9:
        result = target->start();
        break;
    case 7:
        result = target->write(text, size);
        break;
    case 6:
        if (input) {
            const char *data;
            size = input->byteAt(0);
            int count = 0;
            target->read(size, &data, &count);
            addBytes(output, count, data);
        }
        break;
    case 26:
        if (input) {
            int index = input->byteAt(0);
            if (target->prepare(index) == 1) {
                output = createBuffer(0, 0);
                if (output)
                    addByte(output, index);
                else
                    result = 0;
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
        break;
    case 5:
        addShort(output, target->version());
        break;
    case 24:
        result = target->state();
        break;
    default:
        result = 0;
        break;
    }
    if (text)
        delete[] text;
    return result;
}
