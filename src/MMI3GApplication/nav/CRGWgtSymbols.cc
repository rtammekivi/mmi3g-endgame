/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SWgtSymbol {
    int m_0[2];
};

struct SSymbolSource {
    int m_0;
    int m_4;
    int m_isActive;
};

struct CRGWgtSymbols {
    SSymbolSource *m_current;
    SSymbolSource *m_next;
    void *m_sink;
};

struct SRouteEvent {
    int m_0;
    int m_isValid;
    char m_8[5];
    char m_isStart;
    char m_e[4];
    char m_isStop;
    int m_id;
};


void initSymbol(SWgtSymbol *symbol) __asm__("FUN_082bd950");
void setSymbolKind(SWgtSymbol *symbol, int kind) __asm__("FUN_082e9d80");
void setSymbolAngle(SWgtSymbol *symbol, unsigned char angle) __asm__("FUN_082e9d90");
void addSymbolFlag(SWgtSymbol *symbol, int flag) __asm__("FUN_082e9da4");
int isSymbolNear(SSymbolSource *source) __asm__("FUN_082e9e78");
void showSymbol(void *sink, const SWgtSymbol *symbol) __asm__("FUN_082e9fd8");
int readEvent(SRouteEvent *event) __asm__("FUN_082acd20");
void selectRoute(int id) __asm__("FUN_082cbeac");
void *routeState() __asm__("FUN_0829ab84");
int setRouteFlag(void *state, int kind, int value) __asm__("FUN_0829ac30");
int stopSymbol() __asm__("FUN_082f0bec");
int startSymbol() __asm__("FUN_082f0d64");
int routeSymbol() __asm__("FUN_082f0f30");
void sendSymbol(void *self, void *target, int symbol) __asm__("FUN_082e9a5c");

void handleEvent(void *self, void *target) __asm__("FUN_082e97a4");
void showDirection(CRGWgtSymbols *self, unsigned char angle) __asm__("FUN_082ea274");
void showTurn(CRGWgtSymbols *self, int isLeft, int isSharp) __asm__("FUN_082ea2f0");

void handleEvent(void *self, void *target)
{
    SRouteEvent event;
    if (readEvent(&event) >= 0 && event.m_isValid) {
        selectRoute(event.m_id);
        setRouteFlag(routeState(), 2, event.m_isStop);
        if (event.m_isStop)
            sendSymbol(self, target, stopSymbol());
        else if (event.m_isStart)
            sendSymbol(self, target, startSymbol());
        else
            sendSymbol(self, target, routeSymbol());
    }
}

void showDirection(CRGWgtSymbols *self, unsigned char angle)
{
    SWgtSymbol symbol;
    initSymbol(&symbol);
    setSymbolKind(&symbol, 11);
    setSymbolAngle(&symbol, angle);
    addSymbolFlag(&symbol, 1);
    int isNear;
    if (self->m_current->m_isActive)
        isNear = isSymbolNear(self->m_current);
    else
        isNear = isSymbolNear(self->m_next);
    if (isNear)
        addSymbolFlag(&symbol, 8);
    showSymbol(self->m_sink, &symbol);
}

void showTurn(CRGWgtSymbols *self, int isLeft, int isSharp)
{
    SWgtSymbol symbol;
    initSymbol(&symbol);
    setSymbolKind(&symbol, 25);
    setSymbolAngle(&symbol, isLeft ? 64 : 192);
    addSymbolFlag(&symbol, 1);
    if (isSymbolNear(self->m_current))
        addSymbolFlag(&symbol, 8);
    if (isSharp)
        addSymbolFlag(&symbol, 16);
    showSymbol(self->m_sink, &symbol);
}
