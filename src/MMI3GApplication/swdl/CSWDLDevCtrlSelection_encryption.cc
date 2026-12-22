/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _Znaj=0x0807e760 _ZN15CSwdlAutoBufferC1EPhi=0x0860aac4 _ZN15CSwdlAutoBufferD1Ev=0x0860cae4 */
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const char sAES[] __asm__("s_095a60a4");
extern const char sAes[] __asm__("s_095a60a8");

void *operator new[](unsigned size);
int time(int *t) __asm__("FUN_0804ba6c");
void seedRandom(unsigned seed) __asm__("FUN_0804b8e4");
int nextRandom() __asm__("FUN_0804ae9c");
int decryptAes(const unsigned char *key, const unsigned char *iv, unsigned char *plain, const unsigned char *cipher,
               unsigned size) __asm__("FUN_089f16d8");
int encryptAes(const unsigned char *key, const unsigned char *iv, const unsigned char *plain, unsigned char *cipher,
               unsigned size) __asm__("FUN_089f17d0");

class CSwdlAutoBuffer {
public:
    CSwdlAutoBuffer(unsigned char *data, int isArray);
    ~CSwdlAutoBuffer();
    unsigned char *get() const __asm__("FUN_0860aaf0");

private:
    unsigned char *m_data;
    int m_isArray;
};

void CSWDLDevCtrlSelection::requestDecryptFile(const CHBString &algorithm, const CHBString &file,
                                               const CSwdlBuffer &key)
{
    CSPHSwdlSelectionStub::requestDecryptFile(algorithm, file, key);
    if (algorithm != CHBString(sAES)) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 5);
        return;
    }
    if (key.count() != 32) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 4);
        return;
    }
    CSwdlInputFile input;
    if (hasFailed(input.exists(CSwdlString(file), 0))) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
        return;
    }
    CSwdlString path(file);
    if ((!path.startsWith(CSwdlString(sAes)) || path.length() <= 4u) != 0) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
        return;
    }
    path = path.mid(0, path.length() - 4);
    unsigned i;
    unsigned char keyData[32];
    for (i = 0; i < 32; i++)
        keyData[i] = key.at(i);
    int size = input.size(CSwdlString(file));
    unsigned count = 0;
    unsigned char iv[16];
    if ((!input.open(CSwdlString(file), 1, 1) || !input.read(iv, 16, count) || (count & 15)) != 0) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
        return;
    }
    CSwdlAutoBuffer plain(new unsigned char[size], 1);
    CSwdlAutoBuffer cipher(new unsigned char[size], 1);
    if (!input.read(cipher.get(), size - 16, count) || count != size - 16) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
        return;
    }
    if (decryptAes(keyData, iv, plain.get(), cipher.get(), count))
        CSPHSwdlSelectionStub::responseDecryptFile(file, 4);
    unsigned padding = plain.get()[count - 1];
    unsigned length = count - padding - 2;
    for (i = 0; i < padding; i++) {
        if (plain.get()[count - i - 1] != padding) {
            CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
            return;
        }
    }
    if (plain.get()[count - padding - 2] != '\r' || plain.get()[count - padding - 1] != '\n') {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 2);
        return;
    }
    CSwdlOutputFile output;
    if (!output.open(path, 1) || !output.write(plain.get(), length) || !output.close()) {
        CSPHSwdlSelectionStub::responseDecryptFile(file, 3);
        return;
    }
    CSPHSwdlSelectionStub::responseDecryptFile(file, 1);
}

static inline bool isComplete(int hasRead, const unsigned &count, unsigned size)
{
    return count == size && hasRead;
}

void CSWDLDevCtrlSelection::requestEncryptFile(const CHBString &algorithm, const CHBString &file,
                                               const CSwdlBuffer &key)
{
    CSPHSwdlSelectionStub::requestEncryptFile(algorithm, file, key);
    if (algorithm != CHBString(sAES)) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 5);
        return;
    }
    if (key.count() != 32) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 4);
        return;
    }
    CSwdlInputFile input;
    if (hasFailed(input.exists(CSwdlString(file), 0))) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 2);
        return;
    }
    if (hasFailed(input.open(CSwdlString(file), 1, 1))) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 2);
        return;
    }
    unsigned size = input.size(CSwdlString(file));
    bool isExtended = size % 16 > 13;
    unsigned total = (size / 16 + (isExtended ? 2 : 1)) * 16;
    unsigned char padding = total - size - 2;
    CSwdlAutoBuffer plain(new unsigned char[total], 1);
    CSwdlAutoBuffer cipher(new unsigned char[total], 1);
    if (!cipher.get() || !plain.get()) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 4);
        return;
    }
    unsigned i;
    unsigned count = 0;
    int hasRead = input.read(plain.get(), size, count);
    if (count != size)
        hasRead = 0;
    if (!hasRead) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 2);
        return;
    }
    plain.get()[size] = '\r';
    plain.get()[size + 1] = '\n';
    for (i = size + 2; i < total; i++)
        plain.get()[i] = padding;
    unsigned char keyData[32];
    for (i = 0; i < 32; i++)
        keyData[i] = key.at(i);
    seedRandom(time(0));
    unsigned char iv[16];
    for (i = 0; i < 16; i++)
        iv[i] = nextRandom();
    if (encryptAes(keyData, iv, plain.get(), cipher.get(), total) == 1) {
        CSPHSwdlSelectionStub::responseEncryptFile(file, 4);
        return;
    }
    CSwdlOutputFile output;
    if ((!output.open(CSwdlString(file + CHBString(sAes)), 1) || !output.write(iv, 16)
         || !output.write(cipher.get(), total) || !output.close()) != 0) {
        CSPHSwdlSelectionStub::responseEncryptFile(file + CHBString(sAes), 3);
        return;
    }
    CSPHSwdlSelectionStub::responseEncryptFile(file + CHBString(sAes), 1);
}
