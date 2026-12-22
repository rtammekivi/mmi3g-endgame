#ifndef CHBDMSSTUB_H
#define CHBDMSSTUB_H

#pragma interface

enum { DMS_EVENT_OK = 0x200 };

struct CHBDmsResult {
    CHBDmsResult() : m_code(0) {}
    CHBDmsResult &operator=(const CHBDmsResult &other)
    {
        m_code = other.m_code;
        return *this;
    }

    int m_code;
};

class CHBDmsStubClient {
public:
    const int &address() const { return m_address; }

private:
    int m_0[2];
    int m_address;
};

class CHBDmsStubClientList {
public:
    CHBDmsStubClient &at(int index) __asm__("FUN_08060c80");

private:
    int m_0;
};

class CHBDmsStub {
public:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *event) __asm__("FUN_0806f404");

protected:
    char m_0[16];
    CHBDmsStubClientList m_clients;
};

#endif
