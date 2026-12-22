#ifndef CSWTHREADID_H
#define CSWTHREADID_H

#pragma interface

class CSWThreadId {
public:
    enum { None = 0x7fff };

    CSWThreadId() { m_id = None; }
    int operator=(int id)
    {
        m_id = id;
        return id;
    }

    short m_id;
};

int joinThread(unsigned short thread) __asm__("FUN_080836a4");

#endif
