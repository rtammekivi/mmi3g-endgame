/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CBrowserState.h"

struct CBrowserFilterList {
    CBrowserFilterList &operator=(const CBrowserFilterList &other) __asm__("FUN_08f6f780");
    int m_values[12];
};

struct CBrowserEntryState {
    CBrowserEntryState &operator=(const CBrowserEntryState &other) __asm__("FUN_08f66ad4");
    int m_values[67];
};

struct CSGBrowserPayload {
    char m_0[68];
    int m_window;
    int m_first;
    int m_count;
    CBrowserState m_state;
    CBrowserFilterList m_filters;
    CBrowserEntryState m_entry;
    int m_mode;
    int m_handle;
    int m_position;
    int m_parent;
    int m_total;
    int m_flags;
};

struct CSGBrowserMessage {
    CSGBrowserPayload &payload() { return m_payload; }

    char m_header[52];
    int m_sequence;
    CSGBrowserPayload m_payload;
};

class CSGBrowserProxy {
public:
    int requestSetState(int client, int window, int first, int count, const CBrowserState &state,
                        const CBrowserFilterList &filters, const CBrowserEntryState &entry, int mode,
                        const int &handle, int position, const int &parent, int total, int flags)
        __asm__("FUN_08f6a410");

private:
    void addPending(unsigned response, int sequence, int client) __asm__("FUN_08094130");
    CSGBrowserMessage *newMessage(int request) __asm__("FUN_08f6a238");
    void send(CSGBrowserMessage *message) __asm__("FUN_08093164");

    char m_0[16];
    int m_sequence;
};

int CSGBrowserProxy::requestSetState(int client, int window, int first, int count, const CBrowserState &state,
                                     const CBrowserFilterList &filters, const CBrowserEntryState &entry, int mode,
                                     const int &handle, int position, const int &parent, int total, int flags)
{
    addPending(0x80000001, ++m_sequence, client);
    CSGBrowserMessage *message = newMessage(13);
    CSGBrowserPayload &payload = message->payload();
    payload.m_count = count;
    payload.m_window = window;
    payload.m_first = first;
    payload.m_state = state;
    payload.m_filters = filters;
    payload.m_entry = entry;
    payload.m_mode = mode;
    payload.m_handle = handle;
    payload.m_position = position;
    payload.m_parent = parent;
    payload.m_total = total;
    payload.m_flags = flags;
    message->m_sequence = m_sequence;
    send(message);
    return m_sequence;
}
