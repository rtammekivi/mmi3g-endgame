/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const char s_0968e924[];
extern const char s_0968e930[];
extern const char s_0968e940[];
extern const char s_0968e948[];
extern const char s_0968e95c[];
extern const char s_0968e970[];
extern const char s_0968e984[];
extern const char s_0968e998[];
extern const char s_0968e9a0[];
extern const char s_0968e9b0[];
extern const char s_0968e9b8[];
extern const char s_0968e9bc[];
extern const char s_0968e9d4[];
extern const char s_0968e9f4[];
extern const char s_0968ea08[];
extern const char s_0968ea24[];
extern const char s_0968ea34[];
extern const char s_0968ea48[];
extern const char s_0968ea5c[];
extern const char s_0968ea6c[];
extern const char s_0968ea7c[];

extern const char *emptyText __asm__("d_09489894");

const CHBString &columnText(CHBDmsSqlView *view, const CHBString &column) __asm__("FUN_08894174");
unsigned columnNumber(CHBDmsSqlView *view, const CHBString &column) __asm__("FUN_08891800");

class CProfileManagerMoveHomeProfile : public CProfileManagerTransactionCommand {
public:
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_0889bf38");

private:
    CHBDmsSqlView *m_view;
    unsigned m_oldProfileId;
    unsigned m_newProfileId;
    int m_copy;
    int m_delete;
};

void CProfileManagerMoveHomeProfile::valuesChanged(CHBDmsSqlView *view)
{
    if (view != m_view)
        return;
    CHBString name(columnText(m_view, s_0968e924));
    CHBString deviceName(columnText(m_view, s_0968e930));
    CHBString pin(columnText(m_view, s_0968e940));
    unsigned locStorageId = columnNumber(m_view, s_0968e948);
    unsigned meStorageId = columnNumber(m_view, s_0968e95c);
    unsigned simStorageId = columnNumber(m_view, s_0968e970);
    unsigned dlStorageId = columnNumber(m_view, s_0968e984);
    m_view->release();
    m_view = 0;
    {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = CHBString(s_0968e998);
        builder.add(value);
        value = 0u;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968e9a0, 2, &arguments);
    }
    {
        CHBVariantListBuilder builder(6, 1);
        CHBVariant value;
        value = m_oldProfileId;
        builder.add(value);
        value = CHBString(s_0968e9b0);
        builder.add(value);
        value = CHBString(s_0968e9b0);
        builder.add(value);
        value = CHBString(s_0968e9b8);
        builder.add(value);
        value = 0u;
        builder.add(value);
        value = 0u;
        builder.add(value);
        value = locStorageId;
        builder.add(value);
        value = 0u;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968e9bc, 0, &arguments);
    }
    {
        CHBVariantListBuilder builder(6, 1);
        CHBVariant value;
        value = m_newProfileId;
        builder.add(value);
        value = name;
        builder.add(value);
        value = deviceName;
        builder.add(value);
        value = pin;
        builder.add(value);
        value = meStorageId;
        builder.add(value);
        value = simStorageId;
        builder.add(value);
        value = CHBString(emptyText);
        builder.add(value);
        value = dlStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968e9bc, 0, &arguments);
    }
    {
        CHBVariant argument;
        argument = m_newProfileId;
        m_transaction->addStatement(s_0968e9d4, 0, &argument);
    }
    if (m_copy == 1 && m_delete == 1) {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = CHBString(emptyText);
        builder.add(value);
        value = locStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968e9f4, 0, &arguments);
    } else if (m_copy == 0 && m_delete == 1) {
        CHBVariant argument;
        argument = locStorageId;
        m_transaction->addStatement(s_0968ea08, 0, &argument);
    } else if (m_copy == 1 && m_delete == 0) {
        CHBVariantListBuilder builder(2, 1);
        CHBVariant value;
        value = CHBString(emptyText);
        builder.add(value);
        value = locStorageId;
        builder.add(value);
        CHBVariant arguments(builder.list());
        m_transaction->addStatement(s_0968ea24, 0, &arguments);
        m_transaction->addStatement(s_0968ea34, 0, 0);
        m_transaction->addStatement(s_0968ea48, 0, &arguments);
        m_transaction->addStatement(s_0968ea5c, 0, 0);
        m_transaction->addStatement(s_0968ea6c, 0, 0);
        m_transaction->addStatement(s_0968ea7c, 0, 0);
    }
    m_transaction->execute();
}
