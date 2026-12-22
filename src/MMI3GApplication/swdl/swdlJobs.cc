/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 */
#include "CASWDLString.h"
#include "libcImports.h"

struct CSwdlJobKey {
    void copy(const CSwdlJobKey &key) __asm__("FUN_086ddb4c");

    char m_mode;
    short m_unit;
    short m_index;
    char m_kind;
};

void CSwdlJobKey::copy(const CSwdlJobKey &key)
{
    m_mode = key.m_mode;
    m_unit = key.m_unit;
    m_index = key.m_index;
    m_kind = key.m_kind;
}

struct CSwdlFlashStatistics {
    void reset() __asm__("FUN_086e3260");
    void count(int result) __asm__("FUN_086e32d8");

    int m_0;
    char m_ok;
    char m_failed;
    char m_retried;
    char m_skipped;
    char m_total;
};

void CSwdlFlashStatistics::reset()
{
    m_ok = 0;
    m_failed = 0;
    m_retried = 0;
    m_skipped = 0;
    m_total = 0;
}

void CSwdlFlashStatistics::count(int result)
{
    if (result == 0)
        m_ok++;
    else if (result == 1)
        m_failed++;
    else if (result == 4)
        m_retried++;
    else if (result == 3)
        m_skipped++;
    m_total++;
}

class CASWDLUpdateImages {
public:
    void showName(const CHBString &name) __asm__("FUN_086dce60");
    CHBString medium() const __asm__("FUN_086dc074");
    CHBString release() const __asm__("FUN_086dc3cc");
    CHBString variant() const __asm__("FUN_086dc544");
    void showMedium() __asm__("FUN_086dcedc");
    void showRelease() __asm__("FUN_086dcf14");
    void showVariant() __asm__("FUN_086dcfa4");
    int hasMedium() const __asm__("FUN_086dc124");
    bool isPresent() const __asm__("FUN_086dc290");
    bool isSelectable() const __asm__("FUN_086dc38c");

    int m_0[11];
    void *m_image;
    int m_error;
};

void CASWDLUpdateImages::showMedium()
{
    showName(medium());
}

void CASWDLUpdateImages::showRelease()
{
    showName(release());
}

void CASWDLUpdateImages::showVariant()
{
    showName(variant());
}

static inline int isBlank(const CHBString &text)
{
    return text.length() == 0;
}

int CASWDLUpdateImages::hasMedium() const
{
    return !isBlank(medium());
}

bool isImageValid(void *image) __asm__("FUN_086ac2b0");

bool CASWDLUpdateImages::isSelectable() const
{
    return isPresent() && m_error == 0 && isImageValid(m_image);
}

int deviceStringId(int, int device) __asm__("FUN_086daf6c");
int deviceStringId(int, int device)
{
    if (device == 0x2201)
        return 131;
    if (device == 0x2202)
        return 132;
    if (device == 0x2302)
        return 133;
    if (device == 0x2204)
        return 134;
    if (device == 0x2314)
        return 135;
    return 136;
}
