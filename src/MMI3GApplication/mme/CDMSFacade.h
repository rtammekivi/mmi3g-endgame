#ifndef CDMSFACADE_H
#define CDMSFACADE_H

#pragma interface

#include "CHBString.h"

struct CDmsStringList {
    int m_count;
    int m_data[3];
    CDmsStringList();
    CDmsStringList(int capacity);
    ~CDmsStringList();
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int count() const { return m_count; }
    CHBString &operator[](int i) __asm__("FUN_080643b4");
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");
    void clear() __asm__("FUN_0806e1c4");
};

class CDMSFacade {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b,
                            const CDmsStringList &deps, int c, int d, int e);
    virtual int execute(void *listener, const CHBString &query, int a, int b, int c);
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void disconnect(int a, int b);
};

class CDmsAdminService {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual int attach(void *listener, const CHBString &name, const CHBString &source);
    virtual void vf13();
    virtual void updateTables(const CDmsStringList &tables, const int &kind, const CHBString &filter, int a, int b);
    virtual void connect(void *listener, const CHBString &service, const CHBString &database,
                         const CHBString &device);
    virtual void disconnect(void *listener);
};

struct CDmsNotifier {
    void notifyTablesChanged(const CDmsStringList &tables) __asm__("FUN_08f95828");

    int m_0;
    CDmsAdminService *m_service;
};

#endif
