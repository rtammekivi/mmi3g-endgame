/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 memset=0x0804b7cc */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d0305c");
extern const char textReadBuffer[] __asm__("s_096b47b0");
extern const char textBlockInfo[] __asm__("s_096b47dc");
extern const char textBlockInfoStart[] __asm__("s_096b4808");
extern const char textBlockInfoData[] __asm__("s_096b4860");
extern const char textFile[] __asm__("s_096b48ac");
extern const char textBlockInfoState[] __asm__("s_096b48dc");
extern const char textDataArea[] __asm__("s_096b491c");
extern const char textTransfer[] __asm__("s_096b4968");
extern const char textTransferSearch[] __asm__("s_096b499c");
extern const char textFunctionFound[] __asm__("s_096b4a00");
extern const char textNoBarrier[] __asm__("s_096b4a50");
extern const char textWrongDataArea[] __asm__("s_096b4a90");
extern const char textBarrier[] __asm__("s_096b4ae8");
extern const char textTransferState[] __asm__("s_096b4b38");
extern const char textTransferError[] __asm__("s_096b4b84");
extern const char textInvalidKey[] __asm__("s_096b4bbc");

static inline void traceFile(CHBTrace &trace, unsigned short id, const unsigned &size, unsigned short count)
{
    unsigned length = size;
    trace.info(textFile, id, length, count);
}

void CIRCPresCtrl::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    trace.info(textReadBuffer, key);
    switch (key) {
    case 3:
        trace.info(textBlockInfo);
        m_files.resize(0, SIRCLogFile());
        if (m_state == 0) {
            trace.info(textBlockInfoStart);
            m_device->result()->setCommand(1);
            m_device->result()->send(2);
            m_state = 1;
        } else if (m_state == 6) {
            trace.info(textBlockInfoData);
            CPersistenceData data;
            for (int i = 0; i < m_files.size(); i++) {
                traceFile(trace, m_files.at(i).m_id, m_files.at(i).m_size, m_files.at(i).m_blockCount);
                appendWord(data, m_files.at(i).id());
                data.append(m_files.at(i).instance());
                appendLong(data, m_files.at(i).size());
                appendWord(data, m_files.at(i).blockSize());
                appendWord(data, m_files.at(i).blockCount());
            }
            m_stub->responseReadBuffer(5, key, data, 0);
        } else {
            trace.warning(textBlockInfoState);
            CPersistenceData data;
            m_stub->responseReadBuffer(5, key, data, 9);
        }
        break;
    case 5: {
        trace.info(textTransfer);
        bool failed = true;
        if (m_state == 7) {
            trace.info(textTransferSearch);
            for (unsigned short i = 0; i < m_files.size(); i++) {
                if (m_transfer.m_function == m_files.at(i).m_id) {
                    CPersistenceData data;
                    trace.info(textFunctionFound);
                    if (m_transfer.m_received == 0) {
                        trace.info(textNoBarrier);
                        int valid = calculateBlockToSend();
                        if (valid == 1) {
                            trace.info(textDataArea);
                            m_transfer.m_received = valid;
                            m_device->notification()->selectFunction(m_transfer.m_function & 0xfff);
                            m_device->notification()->selectInstance((m_transfer.m_function & 0xf000) >> 12);
                            m_device->notification()->selectBlock(m_transfer.m_block);
                            m_device->notification()->request(1);
                            m_state = 8;
                            failed = false;
                            break;
                        }
                        trace.warning(textWrongDataArea);
                        m_status = 5;
                    } else {
                        trace.warning(textBarrier);
                        m_status = 9;
                    }
                }
            }
        } else {
            trace.warning(textTransferState);
            m_status = 9;
        }
        if (failed) {
            trace.info(textTransferError);
            CPersistenceData data;
            m_transfer.m_function = 0;
            m_transfer.m_offset = 0;
            m_transfer.m_length = 0;
            m_transfer.m_block = 0;
            m_transfer.m_firstBlock = 0;
            m_transfer.m_lastBlock = 0;
            m_transfer.m_data.clear();
            m_transfer.m_received = 0;
            m_state = 6;
            m_stub->responseReadBuffer(5, key, data, m_status);
        }
        break;
    }
    default: {
        trace.warning(textInvalidKey);
        CPersistenceData data;
        m_stub->responseReadBuffer(5, key, data, 2);
        break;
    }
    }
}
