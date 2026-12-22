/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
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

void showUTurn(CRGWgtSymbols *self, int angle, int hasArm) __asm__("FUN_082ea4a8");
void showLastTurn(CRGWgtSymbols *self, int angle) __asm__("FUN_082ea5ac");
void showTurns(CRGWgtSymbols *self, int angle, int count) __asm__("FUN_082ea620");

void showUTurn(CRGWgtSymbols *self, int angle, int hasArm)
{
    SWgtSymbol symbol;
    initSymbol(&symbol);
    setSymbolKind(&symbol, angle == 192 ? 15 : 16);
    setSymbolAngle(&symbol, angle);
    addSymbolFlag(&symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(&symbol, 8);
    showSymbol(self->m_sink, &symbol);
    initSymbol(&symbol);
    setSymbolKind(&symbol, 13);
    setSymbolAngle(&symbol, 0);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(&symbol, 8);
    showSymbol(self->m_sink, &symbol);
    if (hasArm)
        showArm(self, angle == 192 ? 224 : 32);
    initSymbol(&symbol);
    setSymbolKind(&symbol, angle == 192 ? 15 : 16);
    setSymbolAngle(&symbol, 0);
    addSymbolFlag(&symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(&symbol, 8);
    showSymbol(self->m_sink, &symbol);
}

void showLastTurn(CRGWgtSymbols *self, int angle)
{
    SWgtSymbol symbol;
    initSymbol(&symbol);
    setSymbolKind(&symbol, angle == 192 ? 15 : 16);
    setSymbolAngle(&symbol, angle);
    addSymbolFlag(&symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(&symbol, 8);
    showSymbol(self->m_sink, &symbol);
}

void showTurns(CRGWgtSymbols *self, int angle, int count)
{
    for (int i = count - 1; i >= 0; i--) {
        SWgtSymbol symbol;
        initSymbol(&symbol);
        setSymbolKind(&symbol, 13);
        setSymbolAngle(&symbol, 0);
        if (isSymbolNear(self->m_current))
            addSymbolFlag(&symbol, 8);
        showSymbol(self->m_sink, &symbol);
        showArm(self, angle);
    }
    showLastTurn(self, angle);
}
