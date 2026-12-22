/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CSwdlImageC1Ev=0x086ab764 _ZN10CSwdlImageC1ERKS_=0x086ab898 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_updateTrace __asm__("d_09ce554c");
extern const char s_ipl[] __asm__("s_095ca094");
extern const char s_fpga[] __asm__("s_095ca098");
extern const char s_emergencyFpga[] __asm__("s_095ca298");
extern const char s_emergencyIfs[] __asm__("s_095ca2a4");
extern const char s_infoDirectory[] __asm__("s_095ca2ac");
extern const char s_fileType[] __asm__("s_095ca2bc");
extern const char s_infoEnding[] __asm__("s_095ca2c4");
extern const char s_startAddress[] __asm__("s_095ca2d0");
extern const char s_size[] __asm__("s_095ca2e4");
extern const char s_errorType[] __asm__("s_095ca2f0");
extern const char s_hexFormat[] __asm__("s_095ca18c");
extern const char s_versionsFile[] __asm__("s_095c9e0c");

int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int operator==(const CASWDLString &a, const char *b) __asm__("FUN_08609d2c");
int operator!=(const CASWDLString &a, const char *b) __asm__("FUN_08609d74");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString part(const CASWDLString &text, int from, int to) __asm__("FUN_08609bb0");
int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");

struct CSwdlImage {
    CSwdlImage();
    CSwdlImage(const CSwdlImage &image);
    CASWDLString m_name;
    unsigned m_address;
    unsigned m_size;
    int m_kind;
    int m_18;
};

struct CSwdlImageList {
    void clear() __asm__("FUN_086d3650");
    void update() __asm__("FUN_086d3b18");
};

unsigned imageSize(unsigned address) __asm__("FUN_086d2494");
void addImage(CSwdlImage image, CSwdlImageList *images, int isForced) __asm__("FUN_086d33f4");

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    void openDirectory(const CASWDLString &name) __asm__("FUN_086e6fa0");
    int nextEntry(CASWDLString &name, CASWDLString *type) __asm__("FUN_086e7100");
    int open(const CASWDLString &name, int mode, int isBinary) __asm__("FUN_086e6970");
    int readLine(CASWDLString &line) __asm__("FUN_086e7ab4");
    int close() __asm__("FUN_086e63c4");
    int m_0[50];
};

void CSwdlImageList::update()
{
    CHBTrace trace(&s_updateTrace);
    clear();
    {
        CSwdlImage image;
        assignText(image.m_name, CASWDLString(s_ipl));
        image.m_address = 0;
        image.m_size = 0x40000;
        image.m_kind = 0;
        addImage(image, this, 0);
    }
    {
        CSwdlImage image;
        assignText(image.m_name, CASWDLString(s_fpga));
        image.m_address = 0x40000;
        image.m_size = 0xc0000;
        image.m_kind = 1;
        addImage(image, this, 1);
    }
    {
        CSwdlImage image;
        assignText(image.m_name, CASWDLString(s_emergencyFpga));
        image.m_address = 0x100000;
        image.m_size = 0xc0000;
        image.m_kind = 2;
        addImage(image, this, 1);
    }
    {
        CSwdlImage image;
        assignText(image.m_name, CASWDLString(s_emergencyIfs));
        image.m_address = 0x1c0000;
        image.m_size = imageSize(image.m_address);
        image.m_kind = 5;
        addImage(image, this, 1);
    }
    CSwdlFileOutZip file;
    CASWDLString directory(s_infoDirectory);
    file.openDirectory(directory);
    CASWDLString name;
    CASWDLString type;
    while (file.nextEntry(name, &type)) {
        if (type == s_fileType) {
            int position = findText(name, CASWDLString(s_infoEnding), 0);
            if (position < 0 || position != name.length() - 9)
                continue;
            int isMissing = file.open(directory + name, 1, 1) ^ 1;
            if (isMissing)
                continue;
            CSwdlImage image;
            assignText(image.m_name, part(name, 0, position));
            CASWDLString line;
            while (file.readLine(line)) {
                if (startsWith(line, CASWDLString(s_startAddress), 0))
                    sscanf(line.mid(16).c_str(), s_hexFormat, &image.m_address);
                else if (startsWith(line, CASWDLString(s_size), 0))
                    sscanf(line.mid(8).c_str(), s_hexFormat, &image.m_size);
            }
            file.close();
            if (image.m_size == 0) {
                image.m_size = imageSize(image.m_address);
                if (image.m_size == 0)
                    continue;
                image.m_kind = 3;
            } else {
                image.m_kind = 6;
            }
            addImage(image, this, 0);
        } else if (!(type != s_errorType)) {
            hbAssertFailed(600, s_versionsFile);
        }
    }
}
