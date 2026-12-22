/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CSwdlEraseJobC1EijjPKcii=0x086eb7cc _ZN13CSwdlEraseJobD1Ev=0x086eb58c */
#include "CHBString.h"

extern const char s_noName[] __asm__("d_095cc778");

class CSwdlEraseJob {
public:
    CSwdlEraseJob(int type, unsigned address, unsigned size, const char *data, int, int);
    ~CSwdlEraseJob();
    short start(const char *name) __asm__("FUN_086dbd24");
    int m_0[10];
};

struct CSwdlUpdateClient {
    void setModule(int step, const CHBString &name) __asm__("FUN_086b1a6c");
};

struct CASWDLUpdateImages {
    void writeBlock() __asm__("FUN_086dbd4c");
    void fail(int error) __asm__("FUN_086db2a8");
    int m_0[13];
    short m_process;
    int m_38[4];
    CHBString m_name;
    CSwdlUpdateClient *m_client;
    int m_50;
    unsigned m_address;
    int m_58;
    int m_size;
    int m_60;
    unsigned m_block;
    int m_68[2];
    int m_isWriting;
    int m_isOpen;
    unsigned m_offset;
    char *m_data;
    int m_isErasing;
};

void CASWDLUpdateImages::writeBlock()
{
    if (m_isOpen && m_isWriting) {
        unsigned header = 0;
        if (!m_offset) {
            header = 4;
            if (m_block >= header) {
                m_size = m_data[3] << 24 | (unsigned char)m_data[2] << 16 | (unsigned char)m_data[1] << 8
                    | (unsigned char)m_data[0];
            } else {
                fail(149);
                return;
            }
        }
        CSwdlEraseJob job(1, m_address + m_offset + header, m_block - header, m_data + header, 0, 0);
        m_process = job.start(m_name.c_str());
        if (m_process == 32767) {
            fail(129);
            return;
        }
        m_isErasing = 1;
        m_client->setModule(2, CHBString(s_noName));
    }
}
