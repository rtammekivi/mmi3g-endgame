/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10INdlLoaderC2Ev=0x08235fa4 _ZN13CVectorWriterC1Ev=0x08229b5c _ZN14CNdlLoaderBaseC1Ev=0x08235fb4 _ZN15CNdlLoadRequestC1Ev=0x082371e0 _ZN16CGrmVectorPackerC1Ev=0x082294ac _ZN7INdlJobC2Ev=0x0823716c _ZTV14CNdlLoaderBase=0x09425c58 _ZTV15CNdlLoadRequest=0x094260e4 */
#pragma interface
#include "CNavTrace.h"

extern "C" void *memset(void *data, int value, unsigned int size);

class CVectorWriter {
public:
    CVectorWriter() __asm__("FUN_08229b5c");

private:
    int m_values[5];
};

class CGrmVectorPacker {
public:
    CGrmVectorPacker();

private:
    int m_isReady;
    unsigned short m_count;
    CVectorWriter m_writer;
    int m_size;
    short m_headerSize;
    void *m_vector;
};

CGrmVectorPacker::CGrmVectorPacker() : m_isReady(0), m_count(0), m_size(0), m_headerSize(9), m_vector(0)
{
}

class INdlLoader {
public:
    INdlLoader();
    virtual int load();
};

extern const char s_loader[] __asm__("s_09425c68");

class CNdlLoaderBase : public INdlLoader {
public:
    CNdlLoaderBase();
    virtual int load();

private:
    int m_values[7];
};

CNdlLoaderBase::CNdlLoaderBase()
{
    m_values[0] = 0;
    m_values[1] = 0;
    m_values[2] = 0;
    m_values[3] = 0;
    m_values[4] = 0;
    m_values[5] = 0;
    m_values[6] = 0;
    navTrace(ndlTrace, s_loader, this);
}

class INdlJob {
public:
    INdlJob();
    virtual ~INdlJob();
};

class CNdlLoadRequest : public INdlJob {
public:
    CNdlLoadRequest();
    virtual ~CNdlLoadRequest();

private:
    int m_state;
    int m_priority;
    int m_error;
    long long m_size;
    int m_result;
};

CNdlLoadRequest::CNdlLoadRequest() : m_state(0), m_priority(5), m_error(0), m_size(0), m_result(0)
{
}
