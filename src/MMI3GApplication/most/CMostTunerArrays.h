#ifndef CMOSTTUNERARRAYS_H
#define CMOSTTUNERARRAYS_H

#include "CMostArrayProperty.h"

class CMostTunerArrayf15 : public CMostArrayProperty {
public:
    CMostTunerArrayf15();
    virtual ~CMostTunerArrayf15();
    virtual void resize(unsigned rows) __asm__("FUN_084f1154");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostNumberVector m_column6;
    CMostNumberVector m_column7;
};

class CMostTunerArrayf0b : public CMostArrayProperty {
public:
    CMostTunerArrayf0b();
    virtual ~CMostTunerArrayf0b();
    virtual void resize(unsigned rows) __asm__("FUN_084f155c");

    CMostFlagVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostNumberVector m_column6;
    CMostNumberVector m_column7;
};

class CMostTunerArraye02 : public CMostArrayProperty {
public:
    CMostTunerArraye02();
    virtual ~CMostTunerArraye02();
    virtual void resize(unsigned rows) __asm__("FUN_084f18f8");
    void clear(int maxRows) __asm__("FUN_084ee81c");

    CMostFlagVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostNumberVector m_column6;
};

class CMostTunerArraye01 : public CMostArrayProperty {
public:
    CMostTunerArraye01();
    virtual ~CMostTunerArraye01();
    virtual void resize(unsigned rows) __asm__("FUN_084f1ce8");

    CMostNumberVector m_column0;
    CMostNumberVector m_column1;
    CMostNumberVector m_column2;
    CMostStringVector m_column3;
    CMostNumberVector m_column4;
    CMostFlagVector m_column5;
    CMostNumberVector m_column6;
};

class CMostTunerArrayc10 : public CMostArrayProperty {
public:
    CMostTunerArrayc10();
    virtual ~CMostTunerArrayc10();
    virtual void resize(unsigned rows) __asm__("FUN_084f1f7c");
    void clear(int maxRows) __asm__("FUN_084ef2f8");

    CMostFlagVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
};

class CMostTunerArrayc03 : public CMostArrayProperty {
public:
    CMostTunerArrayc03();
    virtual ~CMostTunerArrayc03();
    virtual void resize(unsigned rows) __asm__("FUN_084f22ac");
    void clear(int maxRows) __asm__("FUN_084ef7c8");

    CMostNumberVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostFlagVector m_column6;
};

class CMostTunerArrayc17 : public CMostArrayProperty {
public:
    CMostTunerArrayc17();
    virtual ~CMostTunerArrayc17();
    virtual void resize(unsigned rows) __asm__("FUN_084f269c");
    void clear(int maxRows) __asm__("FUN_084efe34");

    CMostFlagVector m_column0;
    CMostStringVector m_column1;
    CMostNumberVector m_column2;
    CMostNumberVector m_column3;
    CMostNumberVector m_column4;
    CMostNumberVector m_column5;
    CMostDataVector m_column6;
    CMostNumberVector m_column7;
};

#endif
