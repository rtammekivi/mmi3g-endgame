/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN13CPDMSDatabaseC1Ev=0x085c0d20 _ZTV13CPDMSDatabase=0x0957c714 _ZN12CDMSDatabaseC2Ev=0x08f5b468 _ZN14CPDMSCollatorsC1Ev=0x085c0d08 _ZN25CPAddressbookQueryCatalogC1Ev=0x085c2e24 _ZN21CPDMSExportStatementsC1Ev=0x085ca5ec _ZN26CPDMSAddressbookStatementsC1Ev=0x085cb704 _ZN20CPDMSUnicodeCollatorC1Ev=0x085c9ddc _ZN18CPDMSJapanCollatorC1Ev=0x085c0aac _ZN15CPDMSStatementsC1Ev=0x085c08e0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPDMSDatabase.h"

extern const char sUnicode[] __asm__("s_0957c7f8");
extern const char sJapan[] __asm__("s_0957c800");

CPDMSDatabase::CPDMSDatabase()
{
    m_collators.insert(sUnicode, &m_unicodeCollator);
    m_collators.insert(sJapan, &m_japanCollator);
}
