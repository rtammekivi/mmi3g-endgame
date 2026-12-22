#ifndef CSWDLLOCK_H
#define CSWDLLOCK_H

#pragma interface

class CSwdlMutex;

class CSwdlLock {
public:
    CSwdlLock(CSwdlMutex *mutex);
    ~CSwdlLock();

private:
    void *m_vtable;
    CSwdlMutex *m_mutex;
};

#endif
