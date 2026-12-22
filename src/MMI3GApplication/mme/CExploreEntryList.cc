/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CMetaColumnC1Ev=0x083f0764 _ZN12CExploreFileC1Ev=0x083f07f8 _Z10hbListCopyI11CMetaColumnEvPT_PKS1_i=0x083f0fd8 _Z10hbListCopyI12CExploreFileEvPT_PKS1_i=0x083f11b8 _ZN7CHBListI11CMetaColumnEC1ERKS1_=0x083f1060 _ZN7CHBListI12CExploreFileEC1ERKS1_=0x083f163c */
#include "CHBString.h"
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_sourceFile[] __asm__("s_09501f10");

struct CMetaColumn {
    CMetaColumn();
    CMetaColumn &operator=(const CMetaColumn &other)
    {
        m_id = other.m_id;
        m_type = other.m_type;
        m_value = other.m_value;
        m_number = other.m_number;
        return *this;
    }

    unsigned m_id;
    int m_type;
    CHBString m_value;
    long long m_number;
};

struct CExploreFile {
    CExploreFile();

    int m_index;
    int m_type;
    CHBString m_name;
    CHBList<CMetaColumn> m_columns;
};

template <> void hbListCopy<CMetaColumn>(CMetaColumn *dst, const CMetaColumn *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_sourceFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <> void hbListCopy<CExploreFile>(CExploreFile *dst, const CExploreFile *src, int n);

template CHBList<CMetaColumn>::CHBList(const CHBList &other);
template CHBList<CExploreFile>::CHBList(const CHBList &other);
