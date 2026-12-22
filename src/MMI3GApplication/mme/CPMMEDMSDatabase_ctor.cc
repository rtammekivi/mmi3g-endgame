/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPMMEDMSDatabaseC1Ev=0x087933e4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CDMSDatabaseC2Ev=0x08f5b468 _ZTV16CPMMEDMSDatabase=0x095f9458 _ZN13CDMSTableListC1Ev=0x087c4e2c _ZN17CDMSStatementListC1Ev=0x087cb1d8 _ZN14CDMSStatementsC1Ev=0x087cb9e0 _ZN12CDMSCollatorC1ERK13SCollatorDataRK9CHBStringS5_i=0x08c796cc _ZN12CDMSCollatornwEj=0x0807e738 */
#include "CPMMEDMSDatabase.h"

extern const SCollatorData collatorData __asm__("d_09cf8e50");
extern const char sLanguage[] __asm__("s_095f9530");
extern const char sCountry[] __asm__("s_095f9534");
extern const char sUnicode[] __asm__("s_095f9538");

static inline CDMSCollator *createCollator(const CHBString &language, const CHBString &country)
{
    return new CDMSCollator(collatorData, language, country, 3);
}

CPMMEDMSDatabase::CPMMEDMSDatabase()
{
    CDMSCollator *collator = createCollator(sLanguage, sCountry);
    collator->setStrength(2);
    m_collators.insert(sUnicode, collator);
}
