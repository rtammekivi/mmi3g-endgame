/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc _ZN7CFileIOnwEj=0x0807e738 _ZN22CDiagDVDTestExecuteJobC1Ea=0x085e1d64 _ZN10CHBJobBaseC2Ev=0x08c78038 _ZN14CFileIOPointerC1EP7CFileIO=0x085e1ae8 _ZN17CDVDTestBlockListC1Ev=0x085e1a2c _ZN9CHBBufferC1Ei=0x0807dc60 _ZTV22CDiagDVDTestExecuteJob=0x09593834 */
#include "CHBTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);

enum { READ_BUFFER_SIZE = 0x80000 };

class CFileIO {
public:
    void *operator new(unsigned size) throw();
};

class CFileIOPointer {
public:
    CFileIOPointer(CFileIO *file);

private:
    void *m_holder;
};

class CDVDTestBlockList {
public:
    CDVDTestBlockList();

private:
    int m_0[6];
};

class CHBBuffer {
public:
    CHBBuffer(int size);

private:
    int m_0[6];
};

struct CDVDTestDriveInfo {
    CDVDTestDriveInfo() { memset(this, 0, sizeof *this); }
    int m_0[15];
};

class CHBJobBase {
public:
    CHBJobBase();
    virtual ~CHBJobBase();
    virtual int execute();

private:
    int m_4[8];
};

class CDiagDVDTestExecuteJob : public CHBJobBase {
public:
    CDiagDVDTestExecuteJob(signed char mode);
    virtual ~CDiagDVDTestExecuteJob();
    virtual int execute();

private:
    signed char m_mode;
    CFileIOPointer m_file;
    CDVDTestBlockList m_blocks;
    CHBBuffer m_buffer;
    CDVDTestDriveInfo m_driveInfo;
    long long m_position;
    unsigned short m_160;
    int m_164;
    long long m_168;
    unsigned m_minRate;
    unsigned m_maxRate;
    int m_averageRate;
    int m_188;
    unsigned short m_countBlocks;
    unsigned short m_defectBlocks;
    unsigned short m_status;
};

extern const CHBTraceInfo traceExecuteJob __asm__("d_09ce1e58");
extern const char sConstructor[] __asm__("s_095939b0");

CDiagDVDTestExecuteJob::CDiagDVDTestExecuteJob(signed char mode)
    : m_mode(mode), m_file(new CFileIO), m_buffer(READ_BUFFER_SIZE), m_position(-1), m_160(0), m_164(0), m_168(0),
      m_minRate(0), m_maxRate(0), m_averageRate(0), m_188(0), m_countBlocks(0), m_defectBlocks(0), m_status(0)
{
    CHBTrace trace(&traceExecuteJob);
    trace.info(sConstructor);
}
