/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CRGJunctionCalcTurnC1EP15CRGManeuverInfo12CRGWgtConfig=0x082ec3a4 _ZN16CRGJunctionArms8C1Ev=0x082ea884 _ZN16CRGJunctionArms8D1Ev=0x082ea094 _ZN17CRGJunctionArms16C1Ev=0x082eaab4 _ZN17CRGJunctionArms16D1Ev=0x082e9fac _ZN19CRGJunctionCalcTurnD1Ev=0x082ec3c4 memcpy=0x08049910 */
#include "CRGJunctionCalcTurn.h"

struct SWgtSymbol {
    int m_0[2];
};

struct CRGWgtSymbols {
    void *m_current;
    void *m_next;
    void *m_sink;
};


void initSymbol(SWgtSymbol *symbol) __asm__("FUN_082bd950");
void setSymbolKind(SWgtSymbol *symbol, int kind) __asm__("FUN_082e9d80");
void setSymbolAngle(SWgtSymbol *symbol, unsigned char angle) __asm__("FUN_082e9d90");
void addSymbolFlag(SWgtSymbol *symbol, int flag) __asm__("FUN_082e9da4");
int isSymbolNear(void *source) __asm__("FUN_082e9e78");
void showSymbol(void *sink, const SWgtSymbol *symbol) __asm__("FUN_082e9fd8");
void showArm(CRGWgtSymbols *self, unsigned char angle) __asm__("FUN_082ea014");

void showRoundabout(CRGWgtSymbols *self, CRGManeuverInfo *info, const CRGWgtConfig &config) __asm__("FUN_082eaae4");
void showSquare(CRGWgtSymbols *self, CRGManeuverInfo *info, const CRGWgtConfig &config) __asm__("FUN_082eac1c");

void showRoundabout(CRGWgtSymbols *self, CRGManeuverInfo *info, const CRGWgtConfig &config)
{
    CRGJunctionArms16 arms;
    unsigned char exit;
    CRGJunctionCalcTurn calc(info, config);
    calc.roundaboutArms(arms, exit);
    int kind;
    if (info->isRightHandTraffic())
        kind = info->getElement()->m_type == 4 ? 26 : 21;
    else
        kind = info->getElement()->m_type == 4 ? 27 : 22;
    SWgtSymbol data;
    SWgtSymbol *const symbol = &data;
    initSymbol(symbol);
    setSymbolKind(symbol, kind);
    setSymbolAngle(symbol, exit);
    addSymbolFlag(symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(symbol, 8);
    showSymbol(self->m_sink, symbol);
    for (unsigned int i = 0; i < arms.count(); i++)
        showArm(self, arms.get(i));
}

void showSquare(CRGWgtSymbols *self, CRGManeuverInfo *info, const CRGWgtConfig &config)
{
    CRGJunctionArms16 arms;
    unsigned char exit;
    CRGJunctionCalcTurn calc(info, config);
    calc.squareArms(arms, exit);
    SWgtSymbol data;
    SWgtSymbol *const symbol = &data;
    initSymbol(symbol);
    setSymbolKind(symbol, info->isRightHandTraffic() ? 23 : 24);
    setSymbolAngle(symbol, exit);
    addSymbolFlag(symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(symbol, 8);
    showSymbol(self->m_sink, symbol);
    initSymbol(symbol);
    setSymbolKind(symbol, 129);
    setSymbolAngle(symbol, 128);
    addSymbolFlag(symbol, 128);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(symbol, 8);
    showSymbol(self->m_sink, symbol);
    for (unsigned int i = 0; i < arms.count(); i++)
        showArm(self, arms.get(i));
}
