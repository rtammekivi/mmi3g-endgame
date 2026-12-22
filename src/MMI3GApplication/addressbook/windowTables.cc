/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CAddressbookCommand.h"

extern const char s_09683558[];
extern const char s_09683574[];
extern const char s_09683588[];
extern const char s_09683598[];
extern const char s_096835ac[];
extern const char s_096835c0[];
extern const char s_096835d0[];
extern const char s_096835ec[];
extern const char s_09683600[];
extern const char s_09683618[];
extern const char s_09683630[];
extern const char s_09683648[];
extern const char s_09683658[];
extern const char s_09683678[];
extern const char s_09683688[];
extern const char s_096836a8[];
extern const char s_096836bc[];
extern const char s_096836dc[];

void rebuildOrder(CHBDmsSqlTransaction *transaction, int region)
{
    transaction->addStatement(s_09683558, 0, 0);
    transaction->addStatement(s_09683574, 0, 0);
    switch (region) {
    default:
        transaction->addStatement(s_09683588, 0, 0);
        break;
    case 4:
        transaction->addStatement(s_09683598, 0, 0);
        break;
    case 3:
        transaction->addStatement(s_096835ac, 0, 0);
        break;
    }
    transaction->addStatement(s_096835c0, 0, 0);
}

void fillWindowPerson(CHBDmsSqlTransaction *transaction, int region)
{
    transaction->addStatement(s_096835d0, 0, 0);
    switch (region) {
    default:
        transaction->addStatement(s_096835ec, 0, 0);
        break;
    case 4:
        transaction->addStatement(s_09683600, 0, 0);
        break;
    case 3:
        transaction->addStatement(s_09683618, 0, 0);
        break;
    }
    rebuildOrder(transaction, region);
}

void createWindowPerson(CHBDmsSqlTransaction *transaction, int region)
{
    transaction->addStatement(s_09683630, 0, 0);
    transaction->addStatement(s_09683648, 0, 0);
    switch (region) {
    default:
        transaction->addStatement(s_09683658, 0, 0);
        transaction->addStatement(s_09683678, 0, 0);
        break;
    case 4:
        transaction->addStatement(s_09683688, 0, 0);
        transaction->addStatement(s_096836a8, 0, 0);
        break;
    case 3:
        transaction->addStatement(s_096836bc, 0, 0);
        transaction->addStatement(s_096836dc, 0, 0);
        break;
    }
}
