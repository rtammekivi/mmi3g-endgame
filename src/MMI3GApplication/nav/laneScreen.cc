/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CRGWidgetCollectorC1Ev=0x082bf634 _ZN18CRGWidgetCollectorD1Ev=0x082bf368 _ZN16CManeuverOptionsC1Ev=0x082a4ed8 _ZN14CManeuverLanesC1Ev=0x082a4eb4 _ZN12CSymbolKindsC1Ev=0x08289aac */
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

class CManeuverLanes {
public:
    CManeuverLanes();
    void set(int lane) __asm__("FUN_082a4f04");

    int m_lanes;
};

class CSymbolKinds {
public:
    CSymbolKinds();
    void set(int kind) __asm__("FUN_08289abe");

    int m_kinds;
};

class CLaneWidget {
public:
    void setLanes(const CManeuverLanes &lanes) __asm__("FUN_082bc940");
    void setOptions(const CManeuverOptions &options) __asm__("FUN_082bc99c");
    void setKinds(const CSymbolKinds &kinds) __asm__("FUN_082bc9f0");
};

extern int systemSettings[] __asm__("d_098749e8");

CLaneWidget *laneWidget() __asm__("FUN_082bfb3c");
CRGWidget *emptyLaneWidget() __asm__("FUN_082bfcbc");
CRGWidgetScreen *laneScreen() __asm__("FUN_082a4664");
void showLaneScreen() __asm__("FUN_082a4f2c");

void showLaneScreen()
{
    CLaneWidget *widget = laneWidget();
    if (widget) {
        if (systemSettings[4] == 3) {
            CManeuverLanes lanes;
            CSymbolKinds kinds;
            CManeuverOptions options;
            lanes.set(1);
            lanes.set(2);
            lanes.set(4);
            kinds.set(1);
            kinds.set(2);
            kinds.set(4);
            kinds.set(8);
            kinds.set(16);
            options.m_first.set(0);
            options.m_second.set(0);
            options.m_kinds.set(0);
            options.m_4 = 0;
            options.m_8 = 0;
            options.m_12 = 0;
            widget->setLanes(lanes);
            widget->setOptions(options);
            widget->setKinds(kinds);
        } else if (systemSettings[4] == 2) {
            CManeuverLanes lanes;
            CSymbolKinds kinds;
            lanes.set(2);
            kinds.set(1);
            kinds.set(2);
            kinds.set(4);
            kinds.set(8);
            kinds.set(16);
            widget->setLanes(lanes);
            widget->setKinds(kinds);
        }
    }
    CRGWidgetCollector widgets;
    widgets.add((CRGWidget *)laneWidget());
    laneScreen()->setMain(emptyLaneWidget());
    laneScreen()->setWidgets(widgets);
    laneScreen()->show();
}
