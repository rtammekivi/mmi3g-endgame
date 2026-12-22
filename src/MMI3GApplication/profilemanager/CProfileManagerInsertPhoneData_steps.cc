/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerInsertPhoneData.h"

extern const char s_0968ece8[];
extern const char s_0968ed08[];
extern const char s_0968ed24[];
extern const char s_0968ed3c[];
extern const char s_0968ed50[];
extern const char s_0968ed6c[];
extern const char s_0968ed84[];
extern const char s_0968ed94[];
extern const char s_0968eda4[];
extern const char s_0968edc0[];
extern const char s_0968eddc[];
extern const char s_0968edf4[];
extern const char s_0968ee04[];
extern const char s_0968ecd4[];
extern const char s_0968eca8[];
extern const char s_0968ecbc[];

void CProfileManagerInsertPhoneData::insertPersons()
{
    m_transaction->addStatement(s_0968ece8, 0, 0);
    m_transaction->addStatement(s_0968ed08, 0, 0);
    m_transaction->addStatement(s_0968ed24, 0, 0);
    m_transaction->addStatement(s_0968ed3c, 0, 0);
    m_transaction->addStatement(s_0968ed50, 0, 0);
    m_transaction->addStatement(s_0968ed6c, 0, 0);
    m_transaction->addStatement(s_0968ed84, 0, 0);
    m_transaction->addStatement(s_0968ed94, 0, 0);
    {
        CHBVariantListBuilder builder(3, 1);
        CHBVariant value;
        value = m_meStorageId;
        builder.add(value);
        value = m_simStorageId;
        builder.add(value);
        value = m_limit;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968eda4, 0, &arguments);
    }
    m_transaction->addStatement(s_0968edc0, 0, 0);
    m_transaction->addStatement(s_0968eddc, 0, 0);
    m_transaction->addStatement(s_0968edf4, 0, 0);
    m_transaction->addStatement(s_0968ee04, 0, 0);
}

void CProfileManagerInsertPhoneData::insertPhones()
{
    CHBVariantListBuilder builder(2, 1);
    CHBVariant value;
    value = m_meStorageId;
    builder.add(value);
    value = m_simStorageId;
    builder.add(value);
    CHBVariant arguments(builder.list());
    m_transaction->addStatement(s_0968ecd4, 0, &arguments);
}

void CProfileManagerInsertPhoneData::insertAddresses()
{
    {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = m_meStorageId;
        builder.add(value);
        value = m_simStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968eca8, 0, &arguments);
    }
    {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = m_meHashcode;
        builder.add(value);
        value = m_meStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968ecbc, 0, &arguments);
    }
    {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = m_simHashcode;
        builder.add(value);
        value = m_simStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968ecbc, 0, &arguments);
    }
}
