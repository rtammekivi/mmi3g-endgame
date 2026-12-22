/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c sscanf=0x0804b4d8 strcpy=0x08048cd0 _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 _ZN12CSwdlBufferC1EPci=0x0860aac4 _ZN12CSwdlBufferD1Ev=0x0860cae4 _ZN11CSwdlBufferC1EPci=0x0860aac4 _ZN11CSwdlBufferD1Ev=0x0860cae4 _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern const CHBTraceInfo s_versionFileTrace __asm__("d_09ce5570");
extern const char s_versionOpenFailed[] __asm__("s_095c9e44");
extern const char s_versionStart[] __asm__("s_095c9e7c");
extern const char s_versionFormat[] __asm__("s_095c9e88");
extern const char s_versionParseFailed[] __asm__("s_095c9e98");

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);
extern "C" char *strcpy(char *to, const char *from);
int strncmp(const char *a, const char *b, unsigned size) __asm__("FUN_0804b44c");
int removeFile(const char *name) __asm__("FUN_08049ef8");
void *opendir(const char *name) __asm__("FUN_0804ba88");
void *readdir(void *directory) __asm__("FUN_08049f4c");
int makeDirectory(const char *name, int mode) __asm__("FUN_086e9474");

extern const char s_sharedMemory[] __asm__("s_095ce870");
extern const char s_tmp[] __asm__("s_095ce87c");
extern const char s_zipSharedMemory[] __asm__("s_095ce95c");
extern const char s_zipTmp[] __asm__("s_095ce968");
extern const char s_slash[] __asm__("d_095ce978");
extern const char s_fileMark[] __asm__("s_095cc768");
extern const CHBTraceInfo s_versionTrace __asm__("d_09ce5704");
extern const char s_notFound[] __asm__("s_095cc120");
extern const char s_unexpectedSize[] __asm__("s_095cc164");
extern const char s_result[] __asm__("s_095cc1b0");

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    ~CSwdlFlashAccess();
    void lockAll() __asm__("FUN_086e2cf0");
    void lockFlash() __asm__("FUN_086e2d50");
    int m_0[5];
};

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
void normalize(CASWDLString &name) __asm__("FUN_08686554");
CASWDLString join(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

struct CSwdlFileStatus {
    int m_0[2];
    int m_size;
    int m_c[15];
};

int fileStatus(const char *name, CSwdlFileStatus *status) __asm__("FUN_086e9a9c");

struct CSwdlFile {
    int remove(const char *name) __asm__("FUN_086ec420");
    int rename(const char *from, const char *to) __asm__("FUN_086ec3ac");
    int m_0;
};

class CSwdlFileOut {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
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
    virtual int releaseFile(const CASWDLString &name);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int closeFile(const CASWDLString &name);
    int remove(const CASWDLString &name) __asm__("FUN_086e4ed8");
    int rename(const CASWDLString &from, const CASWDLString &to) __asm__("FUN_086e4ce4");
    int removeExisting(const CASWDLString &name) __asm__("FUN_086e4b88");
    CSwdlFile m_file;
    int createDirectory(const CASWDLString &name) __asm__("FUN_086e5244");
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int size(const CASWDLString &name) __asm__("FUN_086e7778");
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e732c");
    int isDirectory(const CASWDLString &name, int mode) __asm__("FUN_086e7424");
    void openDirectory(const CASWDLString &name) __asm__("FUN_086e6fa0");
    int open(const CASWDLString &name, int mode, int isBinary) __asm__("FUN_086e6970");
    int read(char *data, int size, int *count) __asm__("FUN_086e6dc8");
    int readLine(CASWDLString &line) __asm__("FUN_086e7ab4");
    int close() __asm__("FUN_086e63c4");
    int m_0[14];
    CASWDLString m_directoryName;
    void *m_directory;
    void *m_entry;
    int m_4c[26];
    CSwdlFlashAccess m_access;
};

int CSwdlFileOutZip::size(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_zipSharedMemory), 0) || startsWith(name, CASWDLString(s_zipTmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString path(name);
    normalize(path);
    CSwdlFileStatus status;
    char text[400];
    strcpy(text, path.c_str());
    if (fileStatus(text, &status) == 0)
        return status.m_size;
    return -1;
}

int CSwdlFileOut::remove(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    closeFile(name);
    CASWDLString path(name);
    normalize(path);
    char text[200];
    strcpy(text, path.c_str());
    return removeFile(text) == 0;
}

int CSwdlFileOut::createDirectory(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString path(name);
    normalize(path);
    CSwdlFileOutZip file;
    if (file.isDirectory(path, 0))
        return 1;
    CASWDLString copy(path);
    char text[252];
    strcpy(text, copy.c_str());
    return makeDirectory(text, 0755) == 0;
}

void CSwdlFileOutZip::openDirectory(const CASWDLString &name)
{
    int isFound = startsWith(name, CASWDLString(s_zipSharedMemory), 0) || startsWith(name, CASWDLString(s_zipTmp), 0);
    if (isFound)
        m_access.lockAll();
    else
        m_access.lockFlash();
    CASWDLString path(name);
    normalize(path);
    m_directory = 0;
    m_entry = 0;
    assignText(m_directoryName, join(path, CASWDLString(s_slash)));
    normalize(m_directoryName);
    char text[400];
    strcpy(text, m_directoryName.c_str());
    m_directory = opendir(text);
    if (m_directory)
        m_entry = readdir(m_directory);
}

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int control(int command, unsigned address, unsigned size, void *data) __asm__("FUN_086ded08");
    int m_0[2];
};

class CSwdlBuffer {
public:
    CSwdlBuffer(char *data, int isOwner);
    ~CSwdlBuffer();
    char *data() __asm__("FUN_0860aaf0");
    int m_0[2];
};

struct CSwdlDeviceJob {
    void findFiles(unsigned start, unsigned size) __asm__("FUN_086dba74");
    int addFile(const CASWDLString &name, const CASWDLString &path, unsigned *at, CSwdlBuffer &buffer) __asm__("FUN_086db870");
};

void CSwdlDeviceJob::findFiles(unsigned start, unsigned size)
{
    CSwdlFlash flash;
    CSwdlBuffer buffer(new char[size], 1);
    if (flash.control(10, start, size, buffer.data()))
        return;
    unsigned at = 0;
    while (at < size) {
        if (strncmp(buffer.data() + at, s_fileMark, 12) != 0) {
            at++;
        } else {
            at += 12;
            char name[200];
            strcpy(name, buffer.data() + at);
            addFile(CASWDLString(name), CASWDLString(name), &at, buffer);
        }
    }
}

struct CASWDLSvmPersistentDeviceInfo {
    int checkAccessVersionFile() __asm__("FUN_086d906c");
    CASWDLString m_name;
    CASWDLString m_accessName;
};

int CASWDLSvmPersistentDeviceInfo::checkAccessVersionFile()
{
    CHBTrace trace(&s_versionTrace);
    CSwdlFileOutZip file;
    int count = 0;
    if (!file.exists(m_accessName, 1)) {
        trace.error(s_notFound, m_accessName.c_str());
        return 0;
    }
    int size = file.size(m_accessName);
    if (size <= 0) {
        trace.error(s_unexpectedSize, size);
        return 0;
    }
    int isValid = 0;
    CSwdlBuffer buffer(new char[size], 1);
    if (file.open(m_accessName, 1, 1) && file.read(buffer.data(), size, &count) && count == size)
        isValid = 1;
    if (!isValid || !(size && count))
        trace.error(s_result, isValid, size, count);
    return isValid;
}

int CSwdlFileOut::removeExisting(const CASWDLString &name)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString path(name);
    normalize(path);
    CASWDLString copy(path);
    CSwdlFileOutZip file;
    if (!file.exists(copy, 0))
        return 1;
    return m_file.remove(copy.c_str()) != -1;
}

struct CSwdlVersionReader {
    unsigned readVersion(const CASWDLString &name) __asm__("FUN_086d1b78");
};

unsigned CSwdlVersionReader::readVersion(const CASWDLString &name)
{
    CHBTrace trace(&s_versionFileTrace);
    CSwdlFileOutZip file;
    if (!file.open(name, 1, 1)) {
        if (trace.isEnabled(64))
            trace.debug(s_versionOpenFailed, name.c_str());
        return 0;
    }
    unsigned version = 0;
    CASWDLString line;
    while (file.readLine(line)) {
        int isVersion = startsWith(line, CASWDLString(s_versionStart), 0);
        if (isVersion) {
            if (sscanf(line.c_str(), s_versionFormat, &version) != 1 && trace.isEnabled(64))
                trace.debug(s_versionParseFailed, name.c_str());
            break;
        }
    }
    file.close();
    return version;
}

int CSwdlFileOut::rename(const CASWDLString &from, const CASWDLString &to)
{
    int isVolatile = 0;
    int isFound = startsWith(from, CASWDLString(s_sharedMemory), 0) || startsWith(from, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString source(from);
    normalize(source);
    CASWDLString target(to);
    normalize(target);
    CASWDLString sourceCopy(source);
    CASWDLString targetCopy(target);
    releaseFile(target);
    releaseFile(targetCopy);
    return m_file.rename(sourceCopy.c_str(), targetCopy.c_str()) != -1;
}
