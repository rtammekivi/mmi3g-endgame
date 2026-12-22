/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#pragma interface
class IManeuverSymbol {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual const short *id() = 0;
};

class CManeuverSymbols {
public:
    unsigned int count() __asm__("FUN_082a715c");
    IManeuverSymbol *at(unsigned int index) __asm__("FUN_082bca0c");
};

class IManeuverScreen {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void v16() = 0;
    virtual void v20() = 0;
    virtual CManeuverSymbols *symbols() = 0;
};

class CLaneWidget {
public:
    int isChanged(IManeuverScreen *first, IManeuverScreen *second) __asm__("FUN_082bce0c");
};

class CManeuverWidget {
public:
    int isChanged(IManeuverScreen *first, IManeuverScreen *second) __asm__("FUN_082bf0b0");
};

static inline int areSymbolsChanged(IManeuverScreen *first, IManeuverScreen *second)
{
    if (!first->symbols() || !second->symbols())
        return 0;
    if (first->symbols()->count() != second->symbols()->count())
        return 1;
    for (unsigned int i = 0; i < first->symbols()->count(); i++) {
        if (!first->symbols()->at(i)->id() || !second->symbols()->at(i)->id())
            return 0;
        if (*first->symbols()->at(i)->id() != *second->symbols()->at(i)->id())
            return 1;
    }
    return 0;
}

int CLaneWidget::isChanged(IManeuverScreen *first, IManeuverScreen *second)
{
    return areSymbolsChanged(first, second);
}

int CManeuverWidget::isChanged(IManeuverScreen *first, IManeuverScreen *second)
{
    return areSymbolsChanged(first, second);
}
