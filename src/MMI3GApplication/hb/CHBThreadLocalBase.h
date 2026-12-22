#ifndef CHBTHREADLOCALBASE_H
#define CHBTHREADLOCALBASE_H

#pragma interface

inline void *operator new(unsigned, void *where) { return where; }

class CHBThreadLocalBase {
public:
    CHBThreadLocalBase();
    virtual ~CHBThreadLocalBase();

    CHBThreadLocalBase *m_previous;
    CHBThreadLocalBase *m_next;
    int m_key;
};

#endif
