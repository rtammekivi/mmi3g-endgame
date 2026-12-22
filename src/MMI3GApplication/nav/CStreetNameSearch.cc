/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CNameFlagsC1Ev=0x08301d74 _ZN11CNameLookupC1EP19CNameDatabaseSource=0x08ccb574 _ZN11CNameLookupD1Ev=0x08ccb598 _ZN11CNameResultC1Ev=0x08301d88 _ZN13CNameProviderC1Ev=0x08301d1c _ZN13CNameProviderD1Ev=0x08301dec _ZN8CNameKeyC1Ev=0x0822c3c6 .text.FUN_08301e38=0x08301e38 .text.FUN_08301e54=0x08301e54 _ZGVZ10nameLookupP13CNameDatabaseE8provider=0x09cd8a88 _ZZ10nameLookupP13CNameDatabaseE8provider=0x09cd8a90 _ZGVZ10nameLookupP13CNameDatabaseE6lookup=0x09cd8a80 _ZZ10nameLookupP13CNameDatabaseE6lookup=0x09cd8ab8 __tcf_0=0x08301e38 __tcf_1=0x08301e54 atexit=0x0804bfac */
#include "CStreetNameSearch.h"

CNameResult::CNameResult()
{
    m_name[0] = 0;
    m_phoneme[0] = 0;
    m_376 = m_380 = m_384 = 0;
    m_416 = 0;
    m_420 = 0;
}

CNameLookup *nameLookup(CNameDatabase *database)
{
    static CNameProvider provider;
    static CNameLookup lookup(database);
    return &lookup;
}
