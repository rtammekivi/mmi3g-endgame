/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15IManeuverScreenC2Ev=0x082bc770 _ZN16CManeuverWidgetsC1Ev=0x082bcf94 _ZN14CPackedSymbolsC1Ev=0x082bc2c8 _ZN13SPackedSymbolC1Ev=0x082bc1c0 _ZN13CSpeechTargetC1Ev=0x0828a594 _ZN14CSpeechMessageC1Ev=0x082ba998 _ZN14CManeuverLanesC1Ev=0x082a4eb4 _ZTV15CManeuverScreen=0x09466a90 _ZN15CManeuverScreenC1Ev=0x082bcfd0 */
#pragma interface
#include "rgTrace.h"

struct SManeuverItem {
    short m_id;
    char m_2[14];
    int m_symbol;
    int m_first;
    int m_last;
    char m_28[344];
    int m_texts[1];
};

class IManeuverIterator {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual const SManeuverItem *current() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v32() = 0;
    virtual void v36() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual void v52() = 0;
    virtual void v56() = 0;
    virtual void v60() = 0;
    virtual int distance() = 0;
};

class CManeuverSymbolWidget {
public:
    void clear() __asm__("FUN_082bdafc");
    void fill(IManeuverIterator *iterator) __asm__("FUN_082bdb44");
    void update(IManeuverIterator *iterator) __asm__("FUN_082bde64");

    char m_0[692];
    short m_id;
    char m_694[10];
    int m_symbol;
};

class CIconCalculator {
public:
    void calculate(short id, int first, int last, const int *texts, void *target) __asm__("FUN_0828adc4");
};

class CManeuverIconWidget {
public:
    void update(IManeuverIterator *iterator) __asm__("FUN_082bd75c");

    int m_0;
    short m_id;
    CIconCalculator *m_calculator;
    int m_target[1];
};

class CWidgetMask {
public:
    int has(int widget) const __asm__("FUN_082bca26");

    int m_mask;
};

class CManeuverWidgetSet {
public:
    void update(IManeuverIterator *iterator) __asm__("FUN_082bd350");

    int m_0;
    short m_id;
    CManeuverSymbolWidget m_symbol;
    char m_716[16];
    CManeuverIconWidget m_icon;
    char m_748[1016];
    int m_distance;
    CWidgetMask m_mask;
};

class CManeuverWidget {
public:
    void show(const int *state) __asm__("FUN_082bd2cc");
    void setTarget(class CSpeechTarget *target) __asm__("FUN_082bd2b0");
};

class CManeuverWidgets {
public:
    CManeuverWidgets();

    unsigned int count() const __asm__("FUN_082bc88c");
    CManeuverWidget *at(unsigned int index) __asm__("FUN_082bc89c");

    int m_0[3545];
};

class CSpeechTarget {
public:
    CSpeechTarget();

    void setName(const char *name) __asm__("FUN_08289af4");
    void setMode(const char *name) __asm__("FUN_0828a6ec");

    int m_0[82];
};

class IManeuverScreen {
public:
    IManeuverScreen();
    virtual ~IManeuverScreen();
};

class CManeuverLanes {
public:
    CManeuverLanes();

    int m_0;
};

class CManeuverScreen : public IManeuverScreen {
public:
    CManeuverScreen();
    virtual ~CManeuverScreen();

    void setState(const int *state) __asm__("FUN_082bc940");

    CManeuverWidgets m_widgets;
    int m_state;
    CSpeechTarget m_target;
    CManeuverLanes m_lanes;
};

struct SGuidanceSettings {
    int m_0[4];
    int m_16;
};

extern SGuidanceSettings guidanceSettings __asm__("d_098749e8");
extern const char s_mlsp[] __asm__("s_09466b64");
extern const char s_exitJunction[] __asm__("s_09466b6c");

struct SSymbolKind {
    SSymbolKind &operator=(const SSymbolKind &other)
    {
        m_kind = other.m_kind;
        m_variant = other.m_variant;
        return *this;
    }

    char m_kind;
    char m_variant;
};

struct SPackedSymbol {
    SPackedSymbol();

    int m_id;
    SSymbolKind m_kind;
};

class CPackedSymbols {
public:
    void clear() __asm__("FUN_082bc2c8");
    void add(const SPackedSymbol &symbol) __asm__("FUN_082bc2dc");

    int m_0[34];
};

class CManeuverSymbolList {
public:
    void unpack(const struct SPackedList *source) __asm__("FUN_082bc314");

    int m_id;
    SSymbolKind m_kind;
    CPackedSymbols m_symbols;
    int m_isValid;
};

struct SPackedItem {
    int m_id;
    SSymbolKind m_kind;
};

struct SPackedList {
    int m_id;
    SSymbolKind m_kind;
    unsigned char m_count;
    SPackedItem m_items[1];
};

struct SLaneSymbol {
    int m_id;
    char m_kind;
    char m_direction;
};

class CLaneSymbols {
public:
    unsigned int count() const __asm__("FUN_082bd464");
    const SLaneSymbol *at(unsigned int index) const __asm__("FUN_082bd3ec");

    int m_0[2];
};

char laneArrow(const char &direction) __asm__("FUN_0828712c");

struct SLaneInfo {
    int m_0;
    CLaneSymbols m_symbols;

    void pack(char *target, char *size) const __asm__("FUN_082bdfd4");
};

class CLaneSink {
public:
    void clear() __asm__("FUN_08e9cbf0");
    int add(unsigned char lane, int kind, int arrow) __asm__("FUN_08e9cc74");
};

char laneOf(const SLaneSymbol *symbol) __asm__("FUN_082bd108");
int laneKind(const SLaneSymbol *symbol) __asm__("FUN_082bd118");
char laneDirection(const SLaneSymbol *symbol) __asm__("FUN_082bd12c");

struct SLaneMessage {
    void copyTo(CLaneSink *sink) const __asm__("FUN_082bd5e0");

    int m_0[3];
    CLaneSymbols m_symbols;
};

void CManeuverSymbolWidget::update(IManeuverIterator *iterator)
{
    clear();
    if (iterator->current()) {
        m_symbol = iterator->current()->m_symbol;
        m_id = iterator->current()->m_id;
    }
    fill(iterator);
}

void CManeuverIconWidget::update(IManeuverIterator *iterator)
{
    if (iterator->current()) {
        const SManeuverItem *item = iterator->current();
        m_id = item->m_id;
        if (m_calculator)
            m_calculator->calculate(item->m_id, item->m_first, item->m_last, item->m_texts, m_target);
    }
}

void CManeuverWidgetSet::update(IManeuverIterator *iterator)
{
    if (iterator->current()) {
        m_id = iterator->current()->m_id;
        if (m_mask.has(1))
            m_symbol.update(iterator);
        if (m_mask.has(2))
            m_icon.update(iterator);
        if (m_mask.has(4))
            m_distance = iterator->distance();
    }
}

CManeuverScreen::CManeuverScreen() : m_state(0)
{
    m_target.setName(s_mlsp);
    for (unsigned int i = 0; i < m_widgets.count(); i++)
        m_widgets.at(i)->setTarget(&m_target);
    if (guidanceSettings.m_16 == 3)
        m_target.setMode(s_exitJunction);
}

void CManeuverScreen::setState(const int *state)
{
    m_lanes.m_0 = *state;
    for (unsigned int i = 0; i < m_widgets.count(); i++)
        m_widgets.at(i)->show(state);
}

void CManeuverSymbolList::unpack(const SPackedList *source)
{
    m_isValid = 1;
    m_id = source->m_id;
    m_kind = source->m_kind;
    m_symbols.clear();
    for (int i = 0; i < source->m_count; i++) {
        SPackedSymbol symbol;
        symbol.m_id = source->m_items[i].m_id;
        symbol.m_kind = source->m_items[i].m_kind;
        m_symbols.add(symbol);
    }
}

void SLaneInfo::pack(char *target, char *size) const
{
    int length = 0;
    for (unsigned int i = 0; i < m_symbols.count(); i++) {
        target[length++] = m_symbols.at(i)->m_id;
        target[length++] = m_symbols.at(i)->m_kind;
        target[length++] = laneArrow(m_symbols.at(i)->m_direction);
    }
    *size = m_symbols.count() * 3;
}

void SLaneMessage::copyTo(CLaneSink *sink) const
{
    sink->clear();
    for (unsigned int i = 0; i < m_symbols.count(); i++) {
        int arrow = laneArrow(laneDirection(m_symbols.at(i)));
        int kind = laneKind(m_symbols.at(i));
        if (sink->add(laneOf(m_symbols.at(i)), kind, arrow) != 1)
            break;
    }
}
