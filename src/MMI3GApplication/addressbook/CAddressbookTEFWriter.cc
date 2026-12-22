/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBDmsSqlClient.h"

extern const CHBTraceInfo traceCAddressbookTEFWriterWriteTef __asm__("d_09cff790");
extern const char s_096846fc[];

void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CAddressbookTEFWriter : public CHBDmsSqlClientListener {
public:
    int writeTef() __asm__("FUN_088873d0");

private:
    int m_4[2];
    CHBString m_query;
    CHBDmsSqlClient *m_dms;
    CHBDmsSqlView *m_view;
    int m_requestId;
    int m_busy;
};

int CAddressbookTEFWriter::writeTef()
{
    CHBTrace trace(&traceCAddressbookTEFWriterWriteTef);
    if (m_dms == 0)
        assertFailed(58, s_096846fc);
    if (m_busy == 0 && m_dms != 0) {
        m_busy = 1;
        m_view = m_dms->createView(this, m_query, 0, -1, 0, 16, 0, -1);
        if (m_view == 0)
            assertFailed(64, s_096846fc);
        do {
            m_requestId++;
        } while (m_requestId == 0);
        return m_requestId;
    }
    return 0;
}
