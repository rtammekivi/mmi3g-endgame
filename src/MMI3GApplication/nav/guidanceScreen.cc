/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CRGWidgetCollectorC1Ev=0x082bf634 _ZN18CRGWidgetCollectorD1Ev=0x082bf368 _ZN12CWidgetFlagsC1Ev=0x082a4ec6 */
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

extern int systemSettings[] __asm__("d_098749e8");

CRGWidgetScreen *widgetScreen() __asm__("FUN_082bf704");
CRGWidget *arrowWidget() __asm__("FUN_082bfa7c");
CRGWidget *distanceWidget() __asm__("FUN_082bfa1c");
CRGWidget *mapWidget() __asm__("FUN_082bfbfc");
void showGuidanceWidgets() __asm__("FUN_082b81d8");

void showGuidanceWidgets()
{
    CRGWidgetCollector widgets;
    widgets.add(arrowWidget());
    if (systemSettings[3] != 1)
        widgets.add(distanceWidget());
    widgetScreen()->setMain(mapWidget());
    widgetScreen()->setWidgets(widgets);
    widgetScreen()->show();
}
