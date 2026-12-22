/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CRGWidgetCollectorC1Ev=0x082bf634 _ZN18CRGWidgetCollectorD1Ev=0x082bf368 _ZN16CManeuverOptionsC1Ev=0x082a4ed8 */
class CRGWidget;

class CRGWidgetCollector {
public:
    CRGWidgetCollector();
    ~CRGWidgetCollector();
    void add(CRGWidget *widget) __asm__("FUN_082bf53c");

    int m_0[44];
};

class CRGWidgetScreen {
public:
    void setMain(CRGWidget *widget) __asm__("FUN_082a4638");
    void setWidgets(const CRGWidgetCollector &widgets) __asm__("FUN_082bf77c");
    void show() __asm__("FUN_082bf794");

    int m_0[31];
};

struct SWidgetFlags {
    void set(int flag) __asm__("FUN_082a4f18");

    unsigned char m_flags;
};

class CManeuverOptions {
public:
    CManeuverOptions();

    SWidgetFlags m_first;
    SWidgetFlags m_second;
    SWidgetFlags m_kinds;
    int m_4;
    int m_8;
    int m_12;
};

class CManeuverWidget {
public:
    void configure(const CManeuverOptions &options) __asm__("FUN_082beefc");
};

extern CRGWidgetScreen maneuverScreen __asm__("d_09cb3e08");

CManeuverWidget *maneuverWidget() __asm__("FUN_082bfadc");
CRGWidget *emptyWidget() __asm__("FUN_082bfc5c");
void showManeuverScreen() __asm__("FUN_082a5100");

void showManeuverScreen()
{
    CManeuverWidget *widget = maneuverWidget();
    if (widget) {
        CManeuverOptions options;
        options.m_first.set(1);
        options.m_second.set(1);
        options.m_kinds.set(1);
        options.m_kinds.set(4);
        options.m_kinds.set(2);
        options.m_kinds.set(8);
        options.m_4 = 1;
        options.m_8 = 1;
        options.m_12 = 0;
        widget->configure(options);
    }
    CRGWidgetCollector widgets;
    widgets.add((CRGWidget *)maneuverWidget());
    maneuverScreen.setMain(emptyWidget());
    maneuverScreen.setWidgets(widgets);
    maneuverScreen.show();
}
