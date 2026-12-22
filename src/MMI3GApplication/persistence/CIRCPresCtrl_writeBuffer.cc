/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d03068");
extern const char textWriteBuffer[] __asm__("s_096b38b4");
extern const char textTransfer[] __asm__("s_096b38e0");
extern const char textStateOk[] __asm__("s_096b391c");
extern const char textSizeOk[] __asm__("s_096b3970");
extern const char textFunction[] __asm__("s_096b39bc");
extern const char textOffset[] __asm__("s_096b39d0");
extern const char textLength[] __asm__("s_096b39e4");
extern const char textWrongSize[] __asm__("s_096b39f8");
extern const char textWrongState[] __asm__("s_096b3a64");
extern const char textInvalidKey[] __asm__("s_096b3ab0");

static inline unsigned short makeWord(unsigned char low, unsigned char high)
{
    return (high << 8) | low;
}

static inline unsigned makeLong(const unsigned short &low, const unsigned short &high)
{
    return low | (high << 16);
}

void CIRCPresCtrl::requestWriteBuffer(const long long &key, const CPersistenceData &data)
{
    CHBTrace trace(&traceWriteBuffer);
    trace.info(textWriteBuffer, key);
    if (key == 4) {
        trace.info(textTransfer);
        if (m_state == 6) {
            trace.info(textStateOk);
            if (data.size() == 10) {
                trace.info(textSizeOk);
                m_transfer.m_firstBlock = 0;
                m_transfer.m_lastBlock = 0;
                m_transfer.m_data.clear();
                m_transfer.m_received = 0;
                m_transfer.m_function = makeWord(data.at(1), data.at(0));
                m_transfer.m_offset = makeLong(makeWord(data.at(5), data.at(4)), makeWord(data.at(3), data.at(2)));
                m_transfer.m_length = makeLong(makeWord(data.at(9), data.at(8)), makeWord(data.at(7), data.at(6)));
                m_transfer.m_block = 0;
                m_state = 7;
                trace.info(textFunction, m_transfer.m_function);
                trace.info(textOffset, m_transfer.m_offset);
                trace.info(textLength, m_transfer.m_length);
                m_status = 0;
            } else {
                trace.warning(textWrongSize, data.size(), 10);
                m_status = 5;
            }
        } else {
            trace.warning(textWrongState);
            m_status = 9;
        }
        m_stub->responseWriteBuffer(5, key, m_status);
    } else {
        trace.warning(textInvalidKey);
        m_stub->responseWriteBuffer(5, key, 2);
    }
}
