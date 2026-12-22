/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: atomic_clr_value=0x08049e6c atomic_set_value=0x0804b36c strcmp=0x0804bcd4 strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CSecDriver.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" unsigned setFlags(void *flags, unsigned bits) __asm__("atomic_set_value");
extern "C" void clearFlags(void *flags, unsigned bits) __asm__("atomic_clr_value");

int CSecLanguage::setName(int isSpoken, const char *name)
{
    if (!name || strlen(name) > 7)
        return 0;
    unsigned flag = isSpoken ? SET : REQUESTED;
    char *target = isSpoken ? m_name : m_requestedName;
    strncpy(target, name, 7);
    setFlags(&m_flags, flag);
    return 1;
}

void CSecLanguage::acceptRequest()
{
    if (hasName() && hasRequest() && !strcmp(m_name, m_requestedName))
        clearFlags(&m_flags, CONSISTENT);
    else
        setFlags(&m_flags, CONSISTENT);
}
