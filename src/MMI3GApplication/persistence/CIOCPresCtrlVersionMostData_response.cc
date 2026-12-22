/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ei=0x08386b84 */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d04138");
extern const char textVector[] __asm__("s_096cd818");
extern const char textLength[] __asm__("s_096cd834");
extern const char textBadLength[] __asm__("s_096cd84c");
extern const char textTable[] __asm__("s_096cd8a8");
extern const char textPoolVersion[] __asm__("s_096cd8c0");
extern const char textTriple[] __asm__("s_096cd8d4");
extern const char textChipId[] __asm__("s_096cd8e0");
extern const char textSingle[] __asm__("s_096cd8ec");
extern const char textFirmwareVersion[] __asm__("s_096cd8f0");
extern const char textFirmwareDate[] __asm__("s_096cd904");
extern const char textDate[] __asm__("s_096cd91c");
extern const char textNetservices[] __asm__("s_096cd930");
extern const char textQuad[] __asm__("s_096cd944");
extern const char textConfigString[] __asm__("s_096cd950");
extern const char textApiVersion[] __asm__("s_096cd968");
extern const char textRevision[] __asm__("s_096cd97c");
extern const char textDataAre[] __asm__("s_096cd994");
extern const char textInconsistent[] __asm__("s_096cd9a0");
extern const char textConfig[] __asm__("s_096cd9b0");
extern const char textConfigValue[] __asm__("s_096cd9c8");
extern const char textInconsistentData[] __asm__("s_096cd9e4");
extern const char textFirmware[] __asm__("s_096cd9f8");
extern const char textFirmwareValue[] __asm__("s_096cda0c");
extern const char textFailed[] __asm__("s_096cda20");
extern const char textAnErrorIs[] __asm__("s_096cda64");
extern const char textOccured[] __asm__("s_096cda74");
extern const char textError[] __asm__("s_096cda7c");

void CIOCPresCtrlVersionMostData::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    if (error == 0) {
        CDiagBusData &stream = m_device->access()->data().value();
        unsigned char length = stream.size();
        if (m_requests.vector()) {
            trace.info(textVector);
            int isShort = length == 20;
            int isLong = length == 24;
            if (isShort || isLong) {
                trace.info(textLength, length);
                char bytes[24];
                stream.source().read(bytes, length);
                CPersistenceData vector(24);
                vector.insert(0, length, bytes);
                if (isShort > 0) {
                    for (unsigned char i = 0; i < 4; ++i)
                        vector.append(0x99);
                }
                m_stub->responseReadBuffer(3, 32, vector, 0);
            } else {
                trace.error(textBadLength);
                CPersistenceData vector;
                m_stub->responseReadBuffer(3, 32, vector, 4);
            }
        }
        if (m_requests.table()) {
            trace.info(textTable);
            CPersistenceData table;
            int isShort = length == 20;
            int isLong = length == 24;
            if (isShort || isLong) {
                table.resize(0, 0);
                unsigned char bytes[24];
                stream.rewind();
                stream.source().read(bytes, length);
                CHBString text;
                table.appendText(textPoolVersion);
                text.format(textTriple, bytes[0], bytes[1], bytes[2]);
                table.appendString(text);
                table.appendText(textChipId);
                text.format(textSingle, bytes[3]);
                table.appendString(text);
                table.appendText(textFirmwareVersion);
                text.format(textTriple, bytes[4], bytes[5], bytes[6]);
                table.appendString(text);
                table.appendText(textFirmwareDate);
                text.format(textDate, bytes[9], bytes[8], bytes[7]);
                table.appendString(text);
                table.appendText(textNetservices);
                text.format(textQuad, bytes[10], bytes[11], bytes[12], bytes[13]);
                table.appendString(text);
                table.appendText(textConfigString);
                text.format(textTriple, bytes[14], bytes[15], bytes[16]);
                table.appendString(text);
                table.appendText(textApiVersion);
                text.format(textTriple, bytes[17], bytes[18], bytes[19]);
                table.appendString(text);
                table.appendText(textRevision);
                if (isLong > 0)
                    text.format(textQuad, bytes[20], bytes[21], bytes[22], bytes[23]);
                else
                    text.format(textQuad, 0x99, 0x99, 0x99, 0x99);
                table.appendString(text);
                table.terminate();
                m_stub->responseReadBuffer(3, 33, table, 0);
            } else {
                trace.error(textBadLength);
                table.appendText(textDataAre);
                table.appendText(textInconsistent);
                m_stub->responseReadBuffer(3, 33, table, 4);
            }
        }
        if (m_requests.configString()) {
            trace.info(textConfig);
            CHBString text;
            int isShort = length == 20;
            int isLong = length == 24;
            if (isShort || isLong) {
                unsigned char bytes[24];
                stream.rewind();
                stream.source().read(bytes, length);
                text.format(textTriple, bytes[14], bytes[15], bytes[16]);
                trace.info(textConfigValue, text.text());
                error = 0;
            } else {
                trace.error(textBadLength);
                text = textInconsistentData;
                error = 4;
            }
            m_stub->responseReadString(3, 38, text, error);
        }
        if (m_requests.firmware()) {
            trace.info(textFirmware);
            CHBString text;
            int isShort = length == 20;
            int isLong = length == 24;
            if (isShort || isLong) {
                unsigned char bytes[24];
                stream.rewind();
                stream.source().read(bytes, length);
                text.format(textTriple, bytes[4], bytes[5], bytes[6]);
                trace.info(textFirmwareValue, text.text());
                error = 0;
            } else {
                trace.error(textBadLength);
                text = textInconsistentData;
                error = 4;
            }
            m_stub->responseReadString(3, 39, text, error);
        }
    } else {
        trace.warning(textFailed);
        CPersistenceData data;
        if (m_requests.vector())
            m_stub->responseReadBuffer(3, 32, data, error);
        if (m_requests.table()) {
            data.appendText(textAnErrorIs);
            data.appendText(textOccured);
            m_stub->responseReadBuffer(3, 33, data, error);
        }
        if (m_requests.configString())
            m_stub->responseReadString(3, 38, textError, error);
        if (m_requests.firmware())
            m_stub->responseReadString(3, 39, textError, error);
    }
    m_requests.clear();
}
