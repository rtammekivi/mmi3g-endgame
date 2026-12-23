/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN9CDiagTextC1Ei=0x086f169c _ZN9CDiagFileC1EPKc=0x086f4e88 _ZN9CDiagFileD1Ev=0x086f4ef0 */
#include "CHBString.h"
#include "libcImports.h"

struct CMemoryRanges {
    void clear() __asm__("FUN_086f6ab4");
};

struct CDiagBuffer {
    unsigned size() __asm__("FUN_08fd6558");
};

class CDiagText {
public:
    CDiagText(int);
    int m_0;
};

class CDiagFile {
public:
    CDiagFile(const char *name);
    ~CDiagFile();
    void setName(const char *name) __asm__("FUN_086f4f9c");
    int size() __asm__("FUN_086f5964");
    int m_0[66];
};

extern CMemoryRanges s_writable __asm__("d_09cf5c6c");
extern unsigned s_nextAddress __asm__("d_09a39584");
extern const char *s_mainDirectory __asm__("d_09a39590");
extern const char *s_spareDirectory __asm__("d_09a3958c");
extern const char *s_defaultDirectory __asm__("d_09a39588");
extern const char s_fileName[] __asm__("s_095d28f0");

extern "C" int sprintf(char *text, const char *format, ...) __asm__("FUN_0804bf58");
void readBytes(CDiagBuffer *buffer, unsigned char *to, CDiagText *text) __asm__("FUN_08fd648c");

#define WORD(data) ((unsigned short)((unsigned char)(data)[1] | (unsigned short)(data)[0] << 8))
#define LONG(data) (WORD((data) + 2) | (unsigned)WORD(data) << 16)

struct CDiagHandler {
    int readWritableFiles(CDiagBuffer *input) __asm__("FUN_086f8224");
    void addFile(unsigned address, int size, unsigned id, const char *directory) __asm__("FUN_086f81f0");
};

int CDiagHandler::readWritableFiles(CDiagBuffer *input)
{
    int result = 2;
    if (input) {
        s_writable.clear();
        unsigned size = input->size();
        unsigned char *data = new unsigned char[size];
        if (data) {
            int isValid = 1;
            CDiagText text(0);
            unsigned position = 0;
            readBytes(input, data, &text);
            while (position < size) {
                short left = size - position;
                if (left > 3) {
                    unsigned type = LONG(data + position);
                    if (left > 7) {
                        position += 8;
                        left = size - position;
                        unsigned value;
                        switch (type) {
                        case 1:
                        case 5:
                            if (left > 0) {
                                value = data[position];
                                position += 1;
                            } else {
                                isValid = 0;
                            }
                            break;
                        case 2:
                        case 6:
                            if (left > 1) {
                                value = data[position + 1] | data[position] << 8;
                                position += 2;
                            } else {
                                isValid = 0;
                            }
                            break;
                        case 3:
                        case 7:
                            if (left > 3) {
                                value = LONG(data + position);
                                position += 4;
                            } else {
                                isValid = 0;
                            }
                            break;
                        case 0:
                        case 8:
                        case 9:
                            isValid = 0;
                            break;
                        default:
                            isValid = 0;
                            break;
                        }
                        if (isValid == 1) {
                            char *name = new char[strlen(s_mainDirectory) + 13];
                            if (name) {
                                sprintf(name, s_fileName, s_mainDirectory, value);
                                CDiagFile file(name);
                                int length = file.size();
                                if (length != -1) {
                                    addFile(s_nextAddress, length, value, s_mainDirectory);
                                    s_nextAddress += length;
                                    if (!length)
                                        s_nextAddress++;
                                } else {
                                    char *spareName = new char[strlen(s_spareDirectory) + 13];
                                    if (spareName) {
                                        sprintf(spareName, s_fileName, s_spareDirectory, value);
                                        file.setName(spareName);
                                        length = file.size();
                                        if (length != -1) {
                                            addFile(s_nextAddress, length, value, s_spareDirectory);
                                            s_nextAddress += length;
                                            if (!length)
                                                s_nextAddress++;
                                        } else {
                                            char *defaultName = new char[strlen(s_defaultDirectory) + 13];
                                            if (defaultName) {
                                                sprintf(defaultName, s_fileName, s_defaultDirectory, value);
                                                file.setName(defaultName);
                                                length = file.size();
                                                if (length != -1) {
                                                    addFile(s_nextAddress, length, value, s_defaultDirectory);
                                                    s_nextAddress += length;
                                                    if (!length)
                                                        s_nextAddress++;
                                                }
                                                delete[] defaultName;
                                            } else {
                                                delete[] data;
                                                delete[] name;
                                                delete[] spareName;
                                                return 2;
                                            }
                                        }
                                        delete[] spareName;
                                    } else {
                                        delete[] data;
                                        delete[] name;
                                        return 2;
                                    }
                                }
                                delete[] name;
                            } else {
                                delete[] data;
                                return 2;
                            }
                        } else {
                            position = size;
                        }
                    } else {
                        position = size;
                    }
                } else {
                    position = size;
                }
            }
            delete[] data;
            result = 0;
        }
    }
    return result;
}
