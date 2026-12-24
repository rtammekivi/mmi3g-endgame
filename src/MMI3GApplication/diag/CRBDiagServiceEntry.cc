/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZTV13CRBDiagTarget=0x09a249f4 _ZN16SDiagServiceKeyC1Ev=0x08fd9130 _ZN17CDiagServiceEntryC1ERK15SDiagServiceIdsRK13CRBDiagTarget=0x093a7a10 */
#include "CRBDiagQueue.h"

struct SDiagServiceIds {
    SDiagServiceIds();

    int m_service;
    unsigned char m_length;
};

class CDiagServiceEntry {
public:
    CDiagServiceEntry(const SDiagServiceIds &ids, const CRBDiagTarget &target);
    CDiagServiceEntry &operator=(const CDiagServiceEntry &other) __asm__("FUN_093a8bd4");

private:
    SDiagServiceIds m_ids;
    CRBDiagTarget m_target;
};

CDiagServiceEntry::CDiagServiceEntry(const SDiagServiceIds &ids, const CRBDiagTarget &target)
    : m_ids(ids)
    , m_target(target)
{
}

CDiagServiceEntry &CDiagServiceEntry::operator=(const CDiagServiceEntry &other)
{
    if (this != &other) {
        m_ids = other.m_ids;
        m_target = other.m_target;
    }
    return *this;
}
