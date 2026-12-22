#ifndef CSWLOCK_H
#define CSWLOCK_H

#pragma interface

class CSWLock {
public:
    CSWLock(void *section);
    ~CSWLock();

private:
    void *m_vtable;
    void *m_section;
};

extern char g_swdlSection[] __asm__("d_09ce3c30");

#endif
