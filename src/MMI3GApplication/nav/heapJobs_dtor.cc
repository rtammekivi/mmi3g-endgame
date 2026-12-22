/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18COrionContainerJobD1Ev=0x08ce0b84 _ZN18COrionContainerJobD0Ev=0x08ce0bbc _ZTV18COrionContainerJob=0x09828e9c _ZN14COrionIndexJobD1Ev=0x08ce10c8 _ZN14COrionIndexJobD0Ev=0x08ce1100 _ZTV14COrionIndexJob=0x098293a0 _ZN8CHeapJobD2Ev=0x08ca7718 _ZN18CAtlasContainerJobD1Ev=0x08ca7928 _ZN18CAtlasContainerJobD0Ev=0x08ca78dc _ZTV18CAtlasContainerJob=0x098163ac _ZN17CHeapJobReferenceD1Ev=0x08cc48ec _ZdlPv=0x0807e414 */
#pragma interface
#include "CGHydraScope.h"

class CHeapJob {
public:
    virtual ~CHeapJob();

private:
    char m_job[204];
};

class CHeapJobReference {
public:
    ~CHeapJobReference();

private:
    int m_object;
};

class COrionContainerJob : public CHeapJob {
public:
    virtual ~COrionContainerJob();

private:
    int m_request;
    int m_database;
    long long m_container;
    int m_index;
    char m_loaded;
};

class COrionIndexJob : public CHeapJob {
public:
    virtual ~COrionIndexJob();

private:
    int m_request;
    int m_database;
    long long m_container;
    int m_index;
    char m_loaded;
};

class CAtlasContainerJob : public CHeapJob {
public:
    virtual ~CAtlasContainerJob();

private:
    CHeapJobReference m_level;
    long long m_container;
    int m_surface;
};

COrionContainerJob::~COrionContainerJob()
{
    CGHydraScope scope;
    m_database = 0;
    m_container = 0;
    m_index = 0;
    m_loaded = 0;
}

COrionIndexJob::~COrionIndexJob()
{
    CGHydraScope scope;
    m_database = 0;
    m_container = 0;
    m_index = 0;
    m_loaded = 0;
}

CAtlasContainerJob::~CAtlasContainerJob()
{
    CGHydraScope scope;
    m_container = 0;
    m_surface = 0;
}
