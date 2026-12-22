#ifndef CATLASRECORD_H
#define CATLASRECORD_H

#pragma interface

#include "CGHydraScope.h"

extern "C" void *memset(void *target, int value, unsigned size);

inline void *operator new(unsigned, void *memory) throw()
{
    return memory;
}

class CAtlasClearTrace {
public:
    CAtlasClearTrace() {}
    ~CAtlasClearTrace() {}

private:
    int m_0[4];
};

class CAtlasCreateTrace {
public:
    CAtlasCreateTrace() {}
    ~CAtlasCreateTrace() {}

private:
    int m_0[2];
};

class CAtlasObject {
public:
    CAtlasObject();
    virtual ~CAtlasObject();

private:
    int m_4[9];
};

class CAtlasVidTable : public CAtlasObject {
public:
    CAtlasVidTable(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_data, 0, sizeof m_data);
    }
    virtual ~CAtlasVidTable();
    static int create(void *memory) __asm__("FUN_08ca7b94");

private:
    char m_data[72];
};

class CAtlasBase : public CAtlasObject {
public:
    CAtlasBase(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_data, 0, sizeof m_data);
    }
    virtual ~CAtlasBase()
    {
        CGHydraScope scope;
    }
    static int create(void *memory) __asm__("FUN_08ca7e58");

private:
    char m_data[384];
};

class CAtlasSoarTerrain : public CAtlasBase {
public:
    CAtlasSoarTerrain(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_content, 0, sizeof m_content);
    }
    virtual ~CAtlasSoarTerrain();
    static int create(void *memory) __asm__("FUN_08ca7bcc");

private:
    char m_content[208];
};

class CAtlasSurface : public CAtlasBase {
public:
    CAtlasSurface(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_content, 0, sizeof m_content);
    }
    virtual ~CAtlasSurface();
    static int create(void *memory) __asm__("FUN_08ca7c24");

private:
    char m_content[216];
};

class CAtlasImage : public CAtlasBase {
public:
    CAtlasImage(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_content, 0, sizeof m_content);
    }
    virtual ~CAtlasImage();
    static int create(void *memory) __asm__("FUN_08ca7cc4");

private:
    char m_content[76];
};

class CAtlasMap : public CAtlasBase {
public:
    CAtlasMap(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_content, 0, sizeof m_content);
    }
    virtual ~CAtlasMap();
    static int create(void *memory) __asm__("FUN_08ca7d60");

private:
    char m_content[2204];
};

class CAtlasRoot : public CAtlasBase {
public:
    CAtlasRoot(const CAtlasClearTrace &trace = CAtlasClearTrace())
    {
        memset(&m_content, 0, sizeof m_content);
    }
    virtual ~CAtlasRoot();
    static int create(void *memory) __asm__("FUN_08ca7e00");

private:
    char m_content[1308];
};

#endif
