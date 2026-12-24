/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#pragma interface
#include "debprot.h"

extern const SDebprot g_trace __asm__("d_09a5b6a4");
extern const char g_full[] __asm__("s_09a1db98");
extern const char g_invalid[] __asm__("s_09a1dc40");

class CConsoleClients {
public:
    virtual int isOpen() const __asm__("FUN_09388460");
    virtual int isClosed() const __asm__("FUN_0938849c");
    int add() __asm__("FUN_093884cc");
    void remove(int client) __asm__("FUN_09388520");
    void close() __asm__("FUN_093885a0");

private:
    enum { StateClosed, StateOpen, StateClosing };
    enum { ClientAmount = 32 };

    int m_4;
    int m_state;
    unsigned m_clients;
};

int CConsoleClients::isOpen() const
{
    switch (m_state) {
    case StateOpen:
        return 1;
    case StateClosed:
        return 0;
    case StateClosing:
        return 0;
    default:
        return 0;
    }
}

int CConsoleClients::isClosed() const
{
    switch (m_state) {
    case StateOpen:
        return 0;
    case StateClosing:
        return 0;
    case StateClosed:
        return 1;
    default:
        return 1;
    }
}

int CConsoleClients::add()
{
    int client = 0;
    if (m_state == StateOpen) {
        unsigned clients = m_clients;
        unsigned mask = 1;
        client = 1;
        for (;;) {
            if (clients & mask) {
                if (client >= ClientAmount)
                    break;
                client++;
                mask <<= 1;
            } else {
                m_clients = clients | mask;
                return client;
            }
        }
        client = 0;
        printDebprotLine(&g_trace, g_full, -1, 188);
    }
    return client;
}

void CConsoleClients::remove(int client)
{
    unsigned bit = client - 1;
    if (bit >= ClientAmount) {
        printDebprotLine(&g_trace, g_invalid, -1, 201, client);
    } else {
        m_clients &= ~(1 << bit);
        if (m_clients == 0 && m_state == StateClosing)
            m_state = StateClosed;
    }
}

void CConsoleClients::close()
{
    if (m_state == StateOpen) {
        m_state = StateClosing;
        if (m_clients == 0)
            m_state = StateClosed;
    }
}
