#ifndef CMOSTAVFBLOCK_H
#define CMOSTAVFBLOCK_H

#include "CMostFblock.h"

#pragma interface

class CMostAvFunction103 : public CMostPropertyBase {
public:
    CMostAvFunction103();
    virtual ~CMostAvFunction103();

private:
    int m_4[119];
};

class CMostAvFunction107 : public CMostPropertyBase {
public:
    CMostAvFunction107();
    virtual ~CMostAvFunction107();

private:
    int m_4[113];
};

class CMostAvFunction116 : public CMostPropertyBase {
public:
    CMostAvFunction116();
    virtual ~CMostAvFunction116();

private:
    int m_4[117];
};

class CMostAvFunction200 : public CMostPropertyBase {
public:
    CMostAvFunction200();
    virtual ~CMostAvFunction200();

private:
    int m_4[141];
};

class CMostAvFunction201 : public CMostPropertyBase {
public:
    CMostAvFunction201();
    virtual ~CMostAvFunction201();

private:
    int m_4[123];
};

class CMostAvFunction202 : public CMostPropertyBase {
public:
    CMostAvFunction202();
    virtual ~CMostAvFunction202();

private:
    int m_4[135];
};

class CMostAvFblock : public CMostStandardFblock {
public:
    CMostAvFblock(unsigned char instance);
    virtual ~CMostAvFblock();
    void registerProperties(unsigned char instance) __asm__("FUN_0904ffa0");

private:
    CMostAvFunction103 m_function103;
    CMostAvFunction107 m_function107;
    CMostAvFunction116 m_function116;
    CMostAvFunction200 m_function200;
    CMostAvFunction201 m_function201;
    CMostAvFunction202 m_function202;
};

#endif
