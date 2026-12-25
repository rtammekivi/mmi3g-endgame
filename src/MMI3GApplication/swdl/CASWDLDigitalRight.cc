/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringD1Ev=0x08609ae0 _ZN10CSWKeyListC1Eii=0x0860f3d4 _ZN10CSWKeyListD1Ev=0x0860c7a4 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN9CHBStringC1EPKc=0x08078040 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _Znaj=0x0807e760 _ZN13CSWByteBufferC1EPhb=0x0860aac4 _ZN13CSWByteBufferD1Ev=0x0860cae4 */
#include "CASWDLDigitalRight.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"
#include "CSWDeviceList.h"
#include "CSWFile.h"
#include "CSWLock.h"
#include "CSWString.h"

class CSWPublicKey {
public:
    int count() const { return m_count; }
    unsigned char &at(int index) __asm__("FUN_08085ef4");
    bool read(CHBString &error) __asm__("FUN_0869ef60");

private:
    int m_count;
};

class CSWByteBuffer {
public:
    CSWByteBuffer(unsigned char *data, bool isOwner);
    ~CSWByteBuffer();
    unsigned char *get() const __asm__("FUN_0860aaf0");

private:
    unsigned char *m_data;
    int m_isOwner;
};

struct EscSha1Context {
    unsigned m_0[23];
};

int escSha1Init(EscSha1Context *context) __asm__("FUN_089f0790");
int escSha1Update(EscSha1Context *context, const unsigned char *data, int length) __asm__("FUN_089f07d0");
int escSha1Finish(EscSha1Context *context, unsigned char *digest) __asm__("FUN_089f0874");
int escSha1Calc(const unsigned char *data, int length, unsigned char *digest) __asm__("FUN_089f09d0");
int escRsaDecryptSignature(const unsigned char *signature, const unsigned char *key, unsigned char *plain,
                           int exponent) __asm__("FUN_089f0dac");
int compareBytes(const void *left, const void *right, unsigned size) __asm__("FUN_0804b44c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void *fillMemory(void *memory, int value, unsigned size) __asm__("FUN_0804b7cc");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("FUN_08049910");
int printLog(const char *format, ...) __asm__("FUN_08048fc4");

extern CSWPublicKey s_publicKey __asm__("d_09ce4984");
extern CHBString s_error __asm__("d_09ce4994");
extern const CHBTraceInfo s_traceReadKey __asm__("d_09ce4998");
extern const CHBTraceInfo s_traceRead __asm__("d_09ce49b0");
extern const CHBTraceInfo s_traceNameId __asm__("d_09ce49a4");
extern const CHBTraceInfo s_traceId __asm__("d_09ce49bc");
extern char s_verifySection[] __asm__("d_09ce497c");
extern const CHBTraceInfo s_traceVerify __asm__("d_09ce49c8");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce49d4");
extern const char s_contentNotValid[] __asm__("s_095bf7fc");
extern const char s_empty[] __asm__("d_095bf7c0");
extern const char s_logDirectory[] __asm__("s_095bf7c4");
extern const char s_slash[] __asm__("s_095bf7f4");
extern const char s_nameFormat[] __asm__("s_095bf820");
extern const char s_checkContent[] __asm__("s_095bf828");
extern const char s_name[] __asm__("s_095bf844");
extern const char s_checkFailed[] __asm__("s_095bf84c");
extern const char s_file[] __asm__("s_095bf7a8");
extern const char s_wrongSize[] __asm__("s_095bf880");
extern const char s_outOfMemory[] __asm__("s_095bf894");
extern const char s_openFailed[] __asm__("s_095bf8a4");
extern const char s_readFailed[] __asm__("s_095bf8b8");
extern const char s_wrongReadSize[] __asm__("s_095bf8d0");
extern const char s_closeFailed[] __asm__("s_095bf8e8");
extern const char s_sha1CalcFailed[] __asm__("s_095bf8f8");
extern const char s_sha1InitFailed[] __asm__("s_095bf914");
extern const char s_sha1HeadFailed[] __asm__("s_095bf92c");
extern const char s_sha1TailFailed[] __asm__("s_095bf948");
extern const char s_sha1FinishFailed[] __asm__("s_095bf96c");
extern const char s_readKeyFailed[] __asm__("s_095bf988");
extern const char s_keyError[] __asm__("s_095bf9ac");
extern const char s_checkSignature[] __asm__("s_095bf9c8");
extern const char s_compareFailed[] __asm__("s_095bf9e0");
extern const char s_byteFormat[] __asm__("s_095bf9f0");
extern const char s_checkSignFailed[] __asm__("s_095bfa04");
extern const char s_decryptFailed[] __asm__("s_095bfa24");
extern const char s_decryptFailedTrace[] __asm__("s_095bfa48");
extern const char s_fscPrefix[] __asm__("s_095bfa6c");
extern const char s_keyFile[] __asm__("s_095bfa74");
extern const char s_logSeparator[] __asm__("d_095bfa80");
extern const char s_logExtension[] __asm__("s_095bfa84");
extern const char s_replaceFrom[] __asm__("d_095bfa94");
extern const char s_replaceTo[] __asm__("d_095bfa98");
extern const char s_logError[] __asm__("s_095bfa9c");
extern const char s_writeError[] __asm__("s_095bfac0");

unsigned CASWDLDigitalRight::id() const
{
    CHBTrace trace(&s_traceId);
    return m_content.m_id;
}

int CASWDLDigitalRight::nextLogNumber()
{
    CSWFileReader reader;
    CSWString path;
    for (int i = 1; i <= 11; i++) {
        path = CSWString(s_empty);
        ((path += CSWString(s_logDirectory)) += CSWString(s_slash)) << i;
        if (!reader.directoryExists(path, 0))
            return i;
    }
    return 1;
}

static inline int isTrue(int value)
{
    return value;
}

void CASWDLDigitalRight::read()
{
    CHBTrace trace(&s_traceRead);
    CSWFileReader reader;
    reader.open(CSWString(m_path), 0, true);
    int count = 0;
    unsigned char buffer[202];
    fillMemory(buffer, 0, 202);
    unsigned char next = 0;
    int complete = reader.readBlock(buffer, 202, count);
    int atEnd = reader.read(next);
    atEnd ^= 1;
    m_valid = complete && count == 202 && isTrue(atEnd);
    if (m_valid) {
        unsigned char t = buffer[2];
        buffer[2] = buffer[5];
        buffer[5] = t;
        t = buffer[3];
        buffer[3] = buffer[4];
        buffer[4] = t;
        copyMemory(&m_content, buffer, 202);
    } else {
        s_error.format(s_contentNotValid, complete, atEnd, count, 202);
    }
}

unsigned CASWDLDigitalRight::nameId() const
{
    CHBTrace trace(&s_traceNameId);
    CHBStringIterator slash = m_path.findLast(CHBString(s_slash));
    CHBString name = m_path.mid(slash);
    unsigned id = 0;
    scanText(name.c_str(), s_nameFormat, &id);
    return id;
}

bool CASWDLDigitalRight::checkContent()
{
    bool valid = false;
    CHBTrace trace(&s_traceCheck);
    unsigned expected = nameId();
    if (m_valid && m_content.m_0 == 0x80 && m_content.m_type == 0x80 && id() == expected)
        valid = true;
    trace.info(s_checkContent, s_name, valid);
    if (!valid && m_valid)
        s_error.format(s_checkFailed, m_content.m_type, id(), expected);
    return valid;
}

bool CASWDLDigitalRight::readKey(unsigned char *key, CHBString &error)
{
    CHBTrace trace(&s_traceReadKey);
    if (s_publicKey.count() != 128 && !s_publicKey.read(error))
        return false;
    for (unsigned i = 0; i < 128; i++)
        key[i] = s_publicKey.at(127 - i);
    return true;
}

bool CASWDLDigitalRight::verify(const CHBString &path, const CSWKeyList &signature, int offset, int length,
                                int &keyMissing)
{
    CSWLock lock(s_verifySection);
    keyMissing = 0;
    CHBTrace trace(&s_traceVerify);
    if (signature.count() != 128) {
        hbAssertFailed(219, s_file);
        s_error.format(s_wrongSize, signature.count(), 128);
        return false;
    }
    CSWFileReader reader;
    int size = reader.size(CSWString(path));
    CSWByteBuffer buffer(new unsigned char[size], true);
    int count = 0;
    if (!buffer.get()) {
        s_error = s_outOfMemory;
        hbAssertFailed(233, s_file);
        return false;
    }
    int isClosed = reader.open(CSWString(path), 1, true) ^ 1;
    if (isClosed) {
        s_error.format(s_openFailed, path.c_str());
        hbAssertFailed(238, s_file);
        return false;
    }
    if (!reader.readBlock(buffer.get(), size, count)) {
        s_error.format(s_readFailed, size);
        hbAssertFailed(243, s_file);
        return false;
    }
    if (count != size) {
        s_error.format(s_wrongReadSize, count, size);
        hbAssertFailed(248, s_file);
        return false;
    }
    if (!reader.close()) {
        s_error = s_closeFailed;
        hbAssertFailed(253, s_file);
        return false;
    }
    unsigned char digest[20];
    if (offset < 0) {
        int error = escSha1Calc(buffer.get(), size, digest);
        if (error) {
            s_error.format(s_sha1CalcFailed, error, size);
            hbAssertFailed(264, s_file);
            return false;
        }
    } else {
        EscSha1Context context;
        int error = escSha1Init(&context);
        if (error) {
            s_error.format(s_sha1InitFailed, error);
            hbAssertFailed(274, s_file);
            return false;
        }
        if (offset > 0) {
            error = escSha1Update(&context, buffer.get(), offset);
            if (error) {
                s_error.format(s_sha1HeadFailed, error, offset);
                hbAssertFailed(283, s_file);
                return false;
            }
        }
        error = escSha1Update(&context, buffer.get() + (offset + length), size - length - offset);
        if (error) {
            s_error.format(s_sha1TailFailed, error, offset, length, size);
            hbAssertFailed(294, s_file);
            return false;
        }
        error = escSha1Finish(&context, digest);
        if (error) {
            s_error.format(s_sha1FinishFailed, error);
            hbAssertFailed(301, s_file);
            return false;
        }
    }
    unsigned char reversed[128];
    for (unsigned i = 0; i < 128; i++)
        reversed[i] = signature.at(127 - i);
    unsigned char key[128];
    CHBString keyError;
    if (!readKey(key, keyError)) {
        keyMissing = 1;
        trace.error(s_readKeyFailed, s_name, keyError.c_str());
        s_error = CHBString(s_keyError) + keyError;
        return true;
    }
    unsigned char block[128];
    int error = escRsaDecryptSignature(reversed, key, block, 0x10001);
    if (error == 0) {
        unsigned char plain[128];
        for (int i = 0; i < 20; i++)
            plain[i] = block[19 - i];
        bool isValid = compareBytes(plain, digest, 20) == 0;
        trace.info(s_checkSignature, s_name, isValid);
        if (!isValid) {
            s_error = s_compareFailed;
            CHBString line;
            for (unsigned i = 0; i < 20; i++) {
                line.format(s_byteFormat, plain[i], digest[i], plain[i] != digest[i]);
                s_error.append(line);
            }
            trace.error(s_checkSignFailed, line.c_str());
        }
        return isValid;
    }
    s_error.format(s_decryptFailed, error);
    trace.error(s_decryptFailedTrace, s_name);
    return false;
}

void CASWDLDigitalRight::log(const CHBString &name, const CHBString &reason)
{
    CSWFileWriter writer;
    CSWString path;
    CSWFileReader reader;
    int number = nextLogNumber();
    int i = 0;
    for (i = number; i <= number + 1; i++) {
        path = CSWString(s_empty);
        ((path += CSWString(s_logDirectory)) += CSWString(s_slash)) << i;
        if (reader.directoryExists(path, 0)) {
            writer.removeFiles(path);
            writer.removeDirectory(path);
        }
    }
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWString stamp = container->trainName();
    path = CSWString(s_empty);
    ((path += CSWString(s_logDirectory)) += CSWString(s_slash)) << number;
    CSWString fscPath(path);
    (fscPath += CSWString(s_fscPrefix)) += CSWString(name);
    CSWString keyPath(path);
    keyPath += CSWString(s_keyFile);
    ((((path += CSWString(s_slash)) += CSWString(reason)) += CSWString(s_logSeparator)) += stamp) +=
        CSWString(s_logExtension);
    path = path.replace(CSWString(s_replaceFrom), CSWString(s_replaceTo));
    int failed = !writer.create(path) || !writer.open(path, 0) || !writer.writeLine(CSWString(s_error)) || !writer.close();
    if (failed) {
        hbAssertFailed(410, s_file);
        printLog(s_logError, s_error.c_str());
    }
    CSWKeyList key(128, 1);
    if (s_publicKey.count() != 128)
        hbAssertFailed(415, s_file);
    for (i = 0; i < s_publicKey.count(); i++) {
        const char &byte = (const char &)s_publicKey.at(i);
        key.append(byte);
    }
    if (key.count() == 128) {
        if (!writer.open(keyPath, 1) || !writer.write(key) || !writer.close()) {
            hbAssertFailed(426, s_file);
            printLog(s_writeError);
        }
    }
    if (m_valid) {
        if (!writer.open(fscPath, 1) || !writer.write(&m_content, 202) || !writer.close()) {
            hbAssertFailed(436, s_file);
            printLog(s_writeError);
        }
    }
}
