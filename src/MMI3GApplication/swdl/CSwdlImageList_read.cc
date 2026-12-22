/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CSwdlImageC1Ev=0x086ab764 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

extern const CHBTraceInfo s_imagesTrace __asm__("d_09ce5540");
extern const char s_versionsFile[] __asm__("s_095c9e0c");
extern const char s_hexFormat[] __asm__("s_095ca18c");
extern const char s_numberFormat[] __asm__("s_095ca190");
extern const char s_startAddress[] __asm__("s_095ca1d8");
extern const char s_imageSize[] __asm__("s_095ca1ec");
extern const char s_imageType[] __asm__("s_095ca1f8");
extern const char s_application[] __asm__("s_095ca204");
extern const char s_dummyImage[] __asm__("s_095ca210");
extern const char s_true[] __asm__("s_095ca21c");
extern const char s_imageAdded[] __asm__("s_095ca224");
extern const char s_imageRejected[] __asm__("s_095ca268");

int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int operator==(const CASWDLString &a, const char *b) __asm__("FUN_08609d2c");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

struct CSwdlImage {
    CSwdlImage();
    CASWDLString m_name;
    unsigned m_address;
    unsigned m_size;
    int m_kind;
    int m_isHidden;
};

class CStringList {
public:
    CStringList();
    ~CStringList();
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &item) __asm__("FUN_08064d54");
    int indexOf(const CHBString &item) __asm__("FUN_080af8b8");
    int m_0[4];
};

extern CStringList s_ignoredImages __asm__("d_09ce54fc");

struct CSwdlImageList {
    void clear() __asm__("FUN_086d3650");
    void append(const CSwdlImage &image) __asm__("FUN_086d33dc");
    int read() __asm__("FUN_086d3668");
};

struct CSwdlPersistence {
    int findModule(const CASWDLString &name) __asm__("FUN_086e08e8");
    CASWDLString sectionName(int section) __asm__("FUN_086dfbc8");
    CASWDLString value(int section, const CASWDLString &name) __asm__("FUN_086e12cc");
    int hasKey(const CASWDLString &module, const CASWDLString &image, unsigned index, int device, const CASWDLString &key)
        __asm__("FUN_086dfcac");
    int read(const CASWDLString &module, const CASWDLString &image, unsigned index, int device, const CASWDLString &key,
        const CASWDLString &name, CASWDLString &value) __asm__("FUN_086e1a94");
    int m_0[8];
    int m_position;
};

class CSwdlHardwareInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const CASWDLString &index();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual const CASWDLString &name();
};

struct CSwdlConfiguration {
    CSwdlHardwareInfo *hardware() __asm__("FUN_08677100");
    CSwdlPersistence *persistence() __asm__("FUN_08677a48");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");
int imageKind(const CASWDLString &text) __asm__("FUN_086d2648");
int saveIgnoredImages() __asm__("FUN_086d2864");

int CSwdlImageList::read()
{
    CHBTrace trace(&s_imagesTrace);
    CSwdlConfiguration *configuration = swdlConfiguration();
    if (!configuration)
        hbAssertFailed(616, s_versionsFile);
    CSwdlPersistence *persistence = configuration->persistence();
    persistence->m_position = 0;
    const CASWDLString &module = configuration->hardware()->name();
    if (persistence->findModule(CASWDLString(module)) == -1)
        return 0;
    clear();
    CStringList known;
    s_ignoredImages.clear();
    unsigned index = 0;
    sscanf(configuration->hardware()->index().c_str(), s_numberFormat, &index);
    persistence->m_position = 0;
    int section;
    while ((section = persistence->findModule(CASWDLString(module))) != -1) {
        CASWDLString address = persistence->value(section, CASWDLString(s_startAddress));
        CASWDLString size = persistence->value(section, CASWDLString(s_imageSize));
        CASWDLString type = persistence->value(section, CASWDLString(s_imageType));
        if (!address.isEmpty() && !size.isEmpty() && !type.isEmpty()) {
            CSwdlImage image;
            assignText(image.m_name, persistence->sectionName(section));
            sscanf(address.c_str(), s_hexFormat, &image.m_address);
            sscanf(size.c_str(), s_numberFormat, &image.m_size);
            image.m_kind = imageKind(type);
            CASWDLString value;
            int isHidden = !persistence->hasKey(module, image.m_name, index, 0, CASWDLString(s_application))
                || (persistence->read(module, image.m_name, index, 0, CASWDLString(s_application), CASWDLString(s_dummyImage), value)
                    && value == s_true)
                || s_ignoredImages.indexOf(image.m_name.text()) != -1;
            int isRequired = image.m_kind == 1 || image.m_kind == 2 || image.m_kind == 5;
            if (isRequired)
                isHidden = 0;
            image.m_isHidden = isHidden;
            if (image.m_kind != 8 && known.indexOf(image.m_name.text()) == -1) {
                if (trace.isEnabled(64)) {
                    do {
                        trace.debug(s_imageAdded, image.m_name.c_str(), image.m_address, image.m_size, image.m_kind, isHidden);
                    } while (0);
                }
                append(image);
                known.append(image.m_name.text());
            } else {
                trace.error(s_imageRejected, image.m_kind, known.indexOf(image.m_name.text()));
            }
            if (isHidden) {
                if (s_ignoredImages.indexOf(image.m_name.text()) == -1)
                    s_ignoredImages.append(image.m_name.text());
            }
        }
    }
    saveIgnoredImages();
    return 1;
}
