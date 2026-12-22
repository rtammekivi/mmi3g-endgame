/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDisplayableC1E13DisplayableID=0x085ef3e8 _ZN12CDisplayableD1Ev=0x085eef68 _ZN12CDisplayableC1Ev=0x085ee400 _ZN23CDisplayableSettingsMapC1Ev=0x085ee3e8 _ZN23CDisplayableSettingsMapD1Ev=0x085ee390 _ZN20CDisplayableSettingsC1ERKi=0x085f021c _ZN20CDisplayableSettingsD1Ev=0x085f0324 _ZN17CDisplayableEntryC1ERKiRK12CDisplayable=0x085e75d0 _ZN17CDisplayableEntryD1Ev=0x085e73d8 */
#include "CHBTrace.h"

enum DisplayableID { DISPLAYABLE_INVALID = -1 };
enum { DISPLAY_COUNT = 1 };

class CDisplayableSettings {
public:
    CDisplayableSettings(const int &display);
    ~CDisplayableSettings();

private:
    int m_0[10];
};

class CDisplayableSettingsMap {
public:
    CDisplayableSettingsMap();
    ~CDisplayableSettingsMap();
    static int count() __asm__("FUN_085f0188");
    int find(const int &display) const __asm__("FUN_085ee614");
    int insert(const int &display, const CDisplayableSettings &settings) __asm__("FUN_085ef3ac");
    void removeAt(int index) __asm__("FUN_085eed48");
    void clear() __asm__("FUN_085eef2c");

private:
    int m_0[16];
};

class CDisplayable {
public:
    CDisplayable();
    CDisplayable(DisplayableID id);
    ~CDisplayable();

private:
    DisplayableID m_id;
    CDisplayableSettingsMap m_settings;
};

class CDisplayableEntry {
public:
    CDisplayableEntry(const int &id, const CDisplayable &displayable);
    ~CDisplayableEntry();

private:
    int m_id;
    CDisplayable m_displayable;
};

class CDisplayableMap {
public:
    int find(const int &id) const __asm__("FUN_085e8fe0");

private:
    int findEntry(const CDisplayableEntry &entry) const __asm__("FUN_085e8f88");
};

extern const CHBTraceInfo traceConstructor __asm__("d_09ce2664");
extern const CHBTraceInfo traceDestructor __asm__("d_09ce2658");

CDisplayable::CDisplayable(DisplayableID id) : m_id(id)
{
    CHBTrace trace(&traceConstructor);
    for (int display = 0; display < DISPLAY_COUNT; display++) {
        int settingsDisplay = display;
        m_settings.insert(display, CDisplayableSettings(settingsDisplay));
    }
}

CDisplayable::~CDisplayable()
{
    CHBTrace trace(&traceDestructor);
    for (int display = 0; display < m_settings.count(); display++) {
        int index = m_settings.find(display);
        if (index != -1)
            m_settings.removeAt(index);
    }
    m_settings.clear();
}

int CDisplayableMap::find(const int &id) const
{
    return findEntry(CDisplayableEntry(id, CDisplayable()));
}
