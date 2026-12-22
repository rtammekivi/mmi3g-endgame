#ifndef CMOSTARRAYPROPERTIES_H
#define CMOSTARRAYPROPERTIES_H

#include "CMostArrayProperty.h"

class CMostArrayc5d : public CMostArrayProperty {
public:
    CMostArrayc5d();
    virtual ~CMostArrayc5d();
    virtual void resize(unsigned rows) __asm__("FUN_0850be8c");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
};

class CMostArray513 : public CMostArrayProperty {
public:
    CMostArray513();
    virtual ~CMostArray513();
    virtual void resize(unsigned rows) __asm__("FUN_0850c248");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
};

class CMostArray512 : public CMostArrayProperty {
public:
    CMostArray512();
    virtual ~CMostArray512();
    virtual void resize(unsigned rows) __asm__("FUN_0850c3c4");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
};

class CMostArray505 : public CMostArrayProperty {
public:
    CMostArray505();
    virtual ~CMostArray505();
    virtual void resize(unsigned rows) __asm__("FUN_0850c5e4");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
};

class CMostArray253 : public CMostArrayProperty {
public:
    CMostArray253();
    virtual ~CMostArray253();
    virtual void resize(unsigned rows) __asm__("FUN_0850c918");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
};

class CMostArray425 : public CMostArrayProperty {
public:
    CMostArray425();
    virtual ~CMostArray425();
    virtual void resize(unsigned rows) __asm__("FUN_0850d438");

    CMostFlagVector m_column0;
    CMostNumberVector m_column1;
};

class CMostArray550 : public CMostArrayProperty {
public:
    CMostArray550();
    virtual ~CMostArray550();
    virtual void resize(unsigned rows) __asm__("FUN_0850d5c8");

    CMostFlagVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
};

class CMostArray520 : public CMostArrayProperty {
public:
    CMostArray520();
    virtual ~CMostArray520();
    virtual void resize(unsigned rows) __asm__("FUN_0850d768");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostStringVector m_column2;
    CMostStringVector m_column3;
};

class CMostArray500 : public CMostArrayProperty {
public:
    CMostArray500();
    virtual ~CMostArray500();
    virtual void resize(unsigned rows) __asm__("FUN_0850d95c");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostStringVector m_column2;
    CMostStringVector m_column3;
    CMostStringVector m_column4;
};

class CMostArray421 : public CMostArrayProperty {
public:
    CMostArray421();
    virtual ~CMostArray421();
    virtual void resize(unsigned rows) __asm__("FUN_0850dbb4");

    CMostNumberVector m_column0;
    CMostStringVector m_column1;
    CMostStringVector m_column2;
    CMostNumberVector m_column3;
};

class CMostArray25a : public CMostArrayProperty {
public:
    CMostArray25a();
    virtual ~CMostArray25a();
    virtual void resize(unsigned rows) __asm__("FUN_0850de98");

    CMostStringVector m_column0;
    CMostStringVector m_column1;
};

#endif
