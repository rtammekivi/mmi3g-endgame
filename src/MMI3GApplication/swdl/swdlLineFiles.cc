/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN13CSwdlChecksumC1Ei=0x086c4c4c _ZN13CSwdlChecksumD1Ev=0x086c4c74 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"
#include "libcImports.h"

extern const char s_versionsFile[] __asm__("s_095c9e0c");
extern const char s_versionsChecksum[] __asm__("s_095ca110");
extern const char s_versionsNewline[] __asm__("d_095ca10c");
extern const char s_versionsFormat[] __asm__("s_095ca18c");
extern const char s_devicesFile[] __asm__("s_095cc090");
extern const char s_devicesChecksum[] __asm__("s_095cc39c");
extern const char s_devicesNewline[] __asm__("d_095cc3a4");
extern const char s_devicesFormat[] __asm__("s_095cc3a8");

extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");

class CStringList {
public:
    CStringList();
    ~CStringList();
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &item) __asm__("FUN_08064d54");
    CStringList &operator=(const CStringList &list) __asm__("FUN_080b1208");
    int m_0[4];
};

class CSwdlChecksum {
public:
    CSwdlChecksum(int type);
    ~CSwdlChecksum();
    void add(const CASWDLString &text) __asm__("FUN_086c4da0");
    int m_0[2];
    unsigned sum() const { return m_sum; }
    unsigned m_sum;
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e732c");
    int open(const CASWDLString &name, int mode, int isBinary) __asm__("FUN_086e6970");
    int readLine(CASWDLString &line) __asm__("FUN_086e7ab4");
    int m_0[50];
};

int readVersionLines(const CASWDLString &name, CStringList &lines) __asm__("FUN_086d2cd8");

struct CSwdlDeviceInfo {
    int readLines(const CASWDLString &name, CStringList &lines) __asm__("FUN_086d9fb8");
};

int readVersionLines(const CASWDLString &name, CStringList &lines)
{
    lines.clear();
    CSwdlFileOutZip file;
    if (file.exists(name, 0)) {
        if (!file.open(name, 1, 1)) {
            hbAssertFailed(809, s_versionsFile);
            return 0;
        }
        CSwdlChecksum checksum(1);
        CStringList content;
        CASWDLString line;
        int isRead;
        int isFound = 0;
        do {
            isRead = file.readLine(line);
            if (startsWith(line, CASWDLString(s_versionsChecksum), 0)) {
                isFound = 1;
            } else {
                checksum.add(line + CASWDLString(s_versionsNewline));
                content.append(line.text());
            }
            if (!isRead)
                break;
        } while (!isFound);
        if (!isRead) {
            hbAssertFailed(832, s_versionsFile);
            return 0;
        }
        if (!isFound)
            hbAssertFailed(833, s_versionsFile);
        unsigned sum = 0;
        sscanf(line.mid(4).c_str(), s_versionsFormat, &sum);
        if (sum != checksum.sum()) {
            hbAssertFailed(838, s_versionsFile);
            return 0;
        }
        lines = content;
    }
    return 1;
}

int CSwdlDeviceInfo::readLines(const CASWDLString &name, CStringList &lines)
{
    lines.clear();
    CSwdlFileOutZip file;
    if (file.exists(name, 0)) {
        if (!file.open(name, 1, 1)) {
            hbAssertFailed(168, s_devicesFile);
            return 0;
        }
        CSwdlChecksum checksum(1);
        CStringList content;
        CASWDLString line;
        int isRead;
        int isFound = 0;
        do {
            isRead = file.readLine(line);
            if (startsWith(line, CASWDLString(s_devicesChecksum), 0)) {
                isFound = 1;
            } else {
                checksum.add(line + CASWDLString(s_devicesNewline));
                content.append(line.text());
            }
            if (!isRead)
                break;
        } while (!isFound);
        if (!isRead) {
            hbAssertFailed(191, s_devicesFile);
            return 0;
        }
        if (!isFound)
            hbAssertFailed(192, s_devicesFile);
        unsigned sum = 0;
        sscanf(line.mid(4).c_str(), s_devicesFormat, &sum);
        if (sum != checksum.sum()) {
            hbAssertFailed(197, s_devicesFile);
            return 0;
        }
        lines = content;
    }
    return 1;
}
