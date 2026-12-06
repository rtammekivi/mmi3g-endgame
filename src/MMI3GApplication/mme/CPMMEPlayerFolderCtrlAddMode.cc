/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d00 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"

extern const char sqlFolderAddMode[] __asm__("s_09611aa0");
extern const long long folderAddModeKey __asm__("s_09611ab8");

class CHBVariant64 {
public:
    CHBVariant64(int v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderModeOwner {
public:
    void remove(unsigned key) __asm__("FUN_087bf3f4");
    unsigned add(long long key, int a, int b, const CHBString &sql, int c, int d, int e, int f, const CHBVariant64 *v, int g)
        __asm__("FUN_087bf720");

    char m_raw[0x3c];
};

class CPMMEPlayerFolderCtrlAddMode {
public:
    void addMode() __asm__("FUN_087c01a0");

    char m_pad0[0x46c];
    int m_mode;
    char m_pad470[0x4c0 - 0x470];
    CPMMEFolderModeOwner m_owner;
    char m_pad4fc[16];
    unsigned m_current;
};

void CPMMEPlayerFolderCtrlAddMode::addMode()
{
    CHBString sql(sqlFolderAddMode);
    CHBVariant64 key(m_mode == 1 ? 2 : 1);
    m_owner.remove(m_current);
    m_current = m_owner.add(folderAddModeKey, 9, -1, sql, 0, -1, 0, 0, &key, -1);
}
