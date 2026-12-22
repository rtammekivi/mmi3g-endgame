/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#pragma interface
#include "CHBString.h"

class CGMapSettingsListener {
public:
    virtual void listener0();
    virtual void listener1();
    virtual void listener2();
    virtual void listener3();
    virtual void listener4();
    virtual void listener5();
    virtual void listener6();
    virtual void listener7();
    virtual void listener8();
    virtual void listener9();
    virtual void listener10();
    virtual void listener11();
    virtual void listener12();
    virtual void settingsChanged(const int &view, const int &mode, const int &scale, const CHBString &name,
                                 const int &state) __asm__("FUN_080f96cc");
};

class CGMapSettingsListenerList {
public:
    int count() __asm__("FUN_080f9898");
    CGMapSettingsListener *at(int index) __asm__("FUN_080f98e8");
};

class CGMapSettingsForwarder : public CGMapSettingsListener {
public:
    virtual void settingsChanged(const int &view, const int &mode, const int &scale, const CHBString &name,
                                 const int &state) __asm__("FUN_080f96cc");

private:
    int m_4;
    CGMapSettingsListenerList *m_listeners;
    int m_12;
    int m_view;
    int m_mode;
    int m_scale;
    CHBString m_name;
    int m_state;
};

void CGMapSettingsForwarder::settingsChanged(const int &view, const int &mode, const int &scale, const CHBString &name,
                                             const int &state)
{
    if (m_listeners) {
        for (int i = 0; i < m_listeners->count(); i++)
            m_listeners->at(i)->settingsChanged(view, mode, scale, name, state);
        m_state = state;
        m_name = name;
        m_view = view;
        m_mode = mode;
        m_scale = scale;
    }
}
