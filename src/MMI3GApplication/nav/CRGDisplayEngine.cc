/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#pragma interface
#include "rgTrace.h"

class CRGWidget {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual int prepare(CRGWidget *data, const void *state) = 0;
    virtual void update(const void *state) = 0;
    virtual void show() = 0;
};

class CRGDisplayData {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void update(const void *state) = 0;
};

class CRGWidgetList {
public:
    unsigned int count() const __asm__("FUN_082bf5b8");
    CRGWidget **at(int index) __asm__("FUN_082bf7be");
    int isEmpty() const __asm__("FUN_082bf7d4");
    void clear() __asm__("FUN_082bf390");

    int m_0[22];
};

class CRGWidgetCollector {
public:
    void deactivate() __asm__("FUN_082bf3a4");
    void activateAll() __asm__("FUN_082bf440");
    void activate(CRGWidget *widget) __asm__("FUN_082bf4c0");
    CRGWidgetList *registered() __asm__("FUN_082bf694");
    CRGWidgetList *active() __asm__("FUN_082bf682");

    CRGWidgetList m_registered;
    CRGWidgetList m_active;
};

class CRGDisplayEngine {
public:
    void update(const void *state) __asm__("FUN_082bf7f0");

    CRGDisplayData *m_data;
    CRGWidgetCollector m_widgets;
    int m_isChanged;
};

extern const char s_noData[] __asm__("s_094671a4");

void CRGWidgetCollector::deactivate()
{
    m_active.clear();
}

void CRGDisplayEngine::update(const void *state)
{
    m_widgets.deactivate();
    if (m_isChanged) {
        m_widgets.activateAll();
    } else if (m_data) {
        CRGWidgetList *widgets = m_widgets.registered();
        for (unsigned int i = 0; i < widgets->count(); i++) {
            if ((*widgets->at(i))->prepare((CRGWidget *)m_data, state))
                m_widgets.activate(*widgets->at(i));
        }
    } else {
        rgTrace(&traceInfo, s_noData);
    }
    if (!m_widgets.active()->isEmpty()) {
        CRGWidgetList *widgets = m_widgets.active();
        for (unsigned int i = 0; i < widgets->count(); i++) {
            (*widgets->at(i))->update(state);
            (*widgets->at(i))->show();
        }
        if (m_data)
            m_data->update(state);
    }
    m_isChanged = 0;
}
