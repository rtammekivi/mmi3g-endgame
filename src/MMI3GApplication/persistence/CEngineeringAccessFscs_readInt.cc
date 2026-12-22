/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiFscsReadInt __asm__("d_09d042e8");
extern const char sReadInt[] __asm__("s_096cfaf8");
extern const char sNotAvailable[] __asm__("s_096cfb34");
extern const char sAvailable[] __asm__("s_096cfba0");
extern const char sInvalidKey[] __asm__("s_096cfbf8");

static inline void assign(int &to, const int &from)
{
    to = from;
}

void CEngineeringAccessFscs::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiFscsReadInt);
    trace.info(sReadInt, key);
    int value = 0;
    m_result = 4;
    switch (key) {
    case 0x1c0002: {
        CFscsClient *client = m_client;
        assign(m_status, client->stateStatus());
        int state = client->state();
        if (m_status == 2) {
            switch (state) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            }
            m_result = 0;
        }
        break;
    }
    case 0x1c0004:
        m_client->requestEntry(this, m_index);
        return;
    default:
        value = -1;
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key, value);
        break;
    case 0:
        trace.info(sAvailable, key, value);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseReadInt(1, key, value, m_result);
}
