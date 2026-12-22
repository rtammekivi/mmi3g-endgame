/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerCommand.h"

extern const char s_0968e3f8[];
extern const char s_0968e408[];
extern const char s_0968e41c[];
extern const char s_0968e438[];
extern const char s_0968e444[];
extern const char s_0968e448[];
extern const char s_0968e458[];
extern const char s_0968e464[];
extern const char s_0968e468[];
extern const char s_0968e480[];
extern const char s_0968e490[];
extern const char s_0968e4a0[];
extern const char s_0968e4b0[];

void initializeTables(CHBDmsSqlTransaction *transaction, unsigned version)
{
    if (version == 0) {
        transaction->addStatement(s_0968e3f8, 0, 0);
        {
            CHBVariantListBuilder builder(3, 1);
            CHBVariant value;
            value = 1u;
            builder.add(value);
            value = CHBString(s_0968e408);
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            transaction->addStatement(s_0968e41c, 0, &arguments);
        }
        {
            CHBVariantListBuilder builder(3, 1);
            CHBVariant value;
            value = 2u;
            builder.add(value);
            value = CHBString(s_0968e438);
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            transaction->addStatement(s_0968e41c, 0, &arguments);
        }
        {
            CHBVariantListBuilder builder(3, 1);
            CHBVariant value;
            value = 100u;
            builder.add(value);
            value = CHBString(s_0968e444);
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            transaction->addStatement(s_0968e41c, 0, &arguments);
        }
        {
            CHBVariantListBuilder builder(6, 1);
            CHBVariant value;
            value = 1u;
            builder.add(value);
            value = CHBString(s_0968e448);
            builder.add(value);
            value = CHBString(s_0968e458);
            builder.add(value);
            value = CHBString(s_0968e464);
            builder.add(value);
            value = 0u;
            builder.add(value);
            value = 0u;
            builder.add(value);
            value = 1u;
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            transaction->addStatement(s_0968e468, 0, &arguments);
        }
        {
            CHBVariantListBuilder builder(6, 1);
            CHBVariant value;
            value = 2u;
            builder.add(value);
            value = CHBString(s_0968e448);
            builder.add(value);
            value = CHBString(s_0968e458);
            builder.add(value);
            value = CHBString(s_0968e464);
            builder.add(value);
            value = 0u;
            builder.add(value);
            value = 0u;
            builder.add(value);
            value = 1u;
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            transaction->addStatement(s_0968e468, 0, &arguments);
        }
    }
    if (version <= 1)
        transaction->addStatement(s_0968e480, 0, 0);
    if (version <= 2)
        transaction->addStatement(s_0968e490, 0, 0);
    if (version <= 3)
        transaction->addStatement(s_0968e4a0, 0, 0);
    if (version <= 4)
        transaction->addStatement(s_0968e4b0, 0, 0);
}
