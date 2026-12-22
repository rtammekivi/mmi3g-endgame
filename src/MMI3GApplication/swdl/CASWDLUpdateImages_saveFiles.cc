/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"

extern const char s_error[] __asm__("s_095cc754");
extern const char s_directory[] __asm__("s_095cc758");
extern const char s_separator[] __asm__("d_095cc75c");
extern const char s_file[] __asm__("s_095cc760");

CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
int operator==(const CASWDLString &a, const char *b) __asm__("FUN_08609d2c");

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int isDirectory(const CASWDLString &name, int mode) __asm__("FUN_086e7424");
    void openDirectory(const CASWDLString &name) __asm__("FUN_086e6fa0");
    int nextEntry(CASWDLString &name, CASWDLString *type) __asm__("FUN_086e7100");
    int m_0[50];
};

struct CASWDLUpdateImages {
    int saveFile(const CASWDLString &name, int address) __asm__("FUN_086db300");
    int saveFiles(const CASWDLString &name, int address) __asm__("FUN_086db5b8");
};

int CASWDLUpdateImages::saveFiles(const CASWDLString &name, int address)
{
    int position = address;
    CSwdlFileOutZip directory;
    if (directory.isDirectory(name, 0))
        return 0;
    directory.openDirectory(name);
    CASWDLString entry;
    CASWDLString type;
    while (directory.nextEntry(entry, &type)) {
        if (type == s_error)
            return -1;
        if (type == s_directory) {
            int size = saveFiles(name + CASWDLString(s_separator) + entry, position);
            if (size == -1)
                return -1;
            position += size;
        } else if (type == s_file) {
            int size = saveFile(name + CASWDLString(s_separator) + entry, position);
            if (size == -1)
                return -1;
            position += size;
        }
    }
    return position - address;
}
