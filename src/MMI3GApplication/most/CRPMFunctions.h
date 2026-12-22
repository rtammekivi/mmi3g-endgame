#ifndef CRPMFUNCTIONS_H
#define CRPMFUNCTIONS_H

#pragma interface

#include "CMostField.h"
#include "CMostValueProperty.h"

class CHBRPMStreamField {
public:
    CHBRPMStreamField();
    ~CHBRPMStreamField();

private:
    int m_0[17];
};

extern const SMostWordRange rpmRequestRange __asm__("d_09d7dc0c");
extern const SMostByteRange rpmJobStateRange __asm__("d_09d7dbfc");
extern const SMostWordRange rpmJobApplicationRange __asm__("d_09d7dbec");
extern const SMostWordRange rpmReleaseAllRange __asm__("d_09d7dbdc");
extern const SMostWordRange rpmQueryAllocationRange __asm__("d_09d7dbcc");
extern const SMostLongRange fullLongRange __asm__("d_09a6b9d8");

class CRPMRequestFunction : public CMostPropertyCtl {
public:
    CRPMRequestFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostFlagField m_wait;
    CMostLongField m_jobId;
    CHBRPMStreamField m_resources;
    CMostWordField m_priority;
    CMostWordField m_application;
};

class CRPMReleaseFunction : public CMostPropertyCtl {
public:
    CRPMReleaseFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostFlagField m_wait;
    CMostLongField m_jobId;
};

class CRPMJobStateFunction : public CMostValueProperty {
public:
    CRPMJobStateFunction();
    virtual void p0();

private:
    CMostByteField m_state;
    CMostWordField m_application;
    CMostLongField m_jobId;
};

class CRPMReleaseAllFunction : public CMostPropertyCtl {
public:
    CRPMReleaseAllFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostWordField m_application;
};

class CRPMQueryAllocationFunction : public CMostPropertyCtl {
public:
    CRPMQueryAllocationFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostWordField m_application;
    CHBRPMStreamField m_resources;
};

#endif
