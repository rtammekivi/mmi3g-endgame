/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGTmcTimedBufferC1Ev=0x08d64524 */
#pragma interface

class CGTmcTimedBuffer {
public:
    CGTmcTimedBuffer();

private:
    int m_size;
    int m_used;
    char *m_data;
    long long m_time;
};

CGTmcTimedBuffer::CGTmcTimedBuffer() : m_size(0), m_used(0), m_data(0), m_time(0) {}
