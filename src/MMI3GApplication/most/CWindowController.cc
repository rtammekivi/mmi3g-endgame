/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN12CWindowRangeC1ERKS_=0x0923b4b4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN19CWindowRequestEventC1Ei=0x09245298 _ZN19CWindowRequestEventD1Ev=0x0924535c */
#include "CHBLogFuncBase.h"

class CHBString;

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");

struct CWindowRange {
    CWindowRange(const CWindowRange &other);
    CWindowRange &assign(const CWindowRange &other)
    {
        m_first = other.m_first;
        m_count = other.m_count;
        return *this;
    }

    unsigned short m_first;
    unsigned short m_count;
};

struct CWindowEntry {
    int m_0[2];
    CWindowRange m_range;
};

class CWindowEntryMap {
public:
    CWindowEntry *find(unsigned short key) __asm__("FUN_080972d0");

private:
    int m_0[4];
};

class CWindowRequestEvent {
public:
    CWindowRequestEvent(int type);
    ~CWindowRequestEvent();

    int m_type;
    long long m_handle;
    unsigned short m_window;
    unsigned short m_14;
    CWindowRange m_range;
    unsigned short m_sequence;
    unsigned char m_position;
    int m_24;
    CHBMessageStream m_data;
};

class CWindowController {
public:
    void request(long long handle, unsigned short window, unsigned char position, const CHBString &text)
        __asm__("FUN_0923b5c4");

private:
    void send(CWindowRequestEvent *event) __asm__("FUN_0923b590");

    char m_0[416];
    CWindowEntryMap m_windows;
};

CWindowRange::CWindowRange(const CWindowRange &other)
    : m_first(other.m_first), m_count(other.m_count)
{
}

void CWindowController::request(long long handle, unsigned short window, unsigned char position,
                                const CHBString &text)
{
    CWindowEntry *entry = m_windows.find(window);
    if (entry) {
        CHBMessageStream stream;
        stream << text;
        CWindowRequestEvent event(6);
        event.m_handle = handle;
        event.m_window = window;
        event.m_range.assign(entry->m_range);
        event.m_position = position;
        event.m_data = stream;
        send(&event);
    }
}
