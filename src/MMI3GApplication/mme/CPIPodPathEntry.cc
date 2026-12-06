/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPIPodEntryOutC1Ev=0x09077a40 _ZN14CPIPodEntryOutC1ERKS_=0x0877facc */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

struct CPIPodEntryOut {
    CPIPodEntryOut();
    CPIPodEntryOut(const CPIPodEntryOut &e);

    long long m_id;
    CHBString m_name;
    CHBString m_title;
    int m_contentType;
    int m_length;
    int m_flags;
};

struct CPIPodPathSource {
    CPIPodEntryOut lastEntry(const CPFolderPath &path) __asm__("FUN_087ba894");
    CPIPodEntryOut entryAt(const CPFolderPath &path, const int &index) __asm__("FUN_087bac60");
};

CPIPodEntryOut CPIPodPathSource::lastEntry(const CPFolderPath &path)
{
    if (path.count() > 0)
        return *(CPIPodEntryOut *)&((CPFolderPath &)path).last();
    return CPIPodEntryOut();
}

CPIPodEntryOut CPIPodPathSource::entryAt(const CPFolderPath &path, const int &index)
{
    if (path.count() > index)
        return *(CPIPodEntryOut *)&((CPFolderPath &)path)[index];
    return CPIPodEntryOut();
}
