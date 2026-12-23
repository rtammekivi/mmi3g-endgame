/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiPersistenceBuffer __asm__("d_09ce3204");

extern const char sHardwareIndex[] __asm__("s_095a9568");
extern const char sHardwareIndexInvalid[] __asm__("s_095a9580");
extern const char sVariantInvalid[] __asm__("s_095a9598");
extern const char sVariant[] __asm__("s_095a95b8");
extern const char sDeviceNamePrefix[] __asm__("s_095a95d0");
extern const char sIocBoloVersion[] __asm__("s_095a95d4");
extern const char sIocBoloVersionRetry[] __asm__("s_095a95ec");
extern const char sIocBoloVersionInvalid[] __asm__("s_095a9614");
extern const char sIocVersion[] __asm__("s_095a964c");
extern const char sIocVersionInvalid[] __asm__("s_095a9660");
extern const char sMostState[] __asm__("s_095a9698");
extern const char sFrontSize[] __asm__("s_095a96e0");
extern const char sRightSize[] __asm__("s_095a96f4");
extern const char sLeftSize[] __asm__("s_095a9704");
extern const char sDisplayUnitsComplete[] __asm__("s_095a9718");

static inline unsigned char toByte(const signed char &c) { return c; }

void CSWDLDevCtrl::onPersistenceBuffer(int instance, long long key, const CSwdlBuffer &data, const int &error)
{
    CHBTrace trace(&tiPersistenceBuffer);
    if (instance == 3 && error == 0) {
        if (key == 0x12) {
            int isValid = 1;
            CSwdlVariant *variant = dataContainer->variant();
            unsigned char index = data[0];
            index = (index >> 4) * 10 + (index & 15) - 90;
            if (index >= 1 && index <= 59) {
                CSwdlString text;
                text.append((int)index);
                variant->setHardwareIndex(text);
                if (trace.isEnabled(64))
                    trace.debug(sHardwareIndex, index, text.c_str(), data[0]);
            } else {
                trace.warning(sHardwareIndexInvalid, data[0]);
                isValid = 0;
            }
            CSwdlString text;
            int code = (data[1] << 8 & 0xff00) | (unsigned char)data[2];
            bool isKnown = false;
            if (code >= 0x2454 && code <= 0x24b8) {
                isKnown = true;
            } else {
                trace.warning(sVariantInvalid, code, data[1], data[2]);
            }
            if (isKnown) {
                text.append((unsigned)code);
                variant->setVariant(text);
                trace.info(sVariant, code, data[1], data[2]);
                if (isValid) {
                    m_received |= 1;
                    CSwdlString name;
                    name.append(sDeviceNamePrefix).append(text);
                    variant->setDeviceName(name);
                    loadClients();
                }
            }
        } else if (key == 0x11) {
            bool load = true;
            if (data[0] != -1 && data[1] != -1) {
                int version = data[0] << 8 | data[1];
                if (version != 0 || !m_startupTimer.isRunning()) {
                    trace.info(sIocBoloVersion, version);
                    dataContainer->setIocBoloVersion(version);
                    m_received |= 2;
                } else {
                    trace.warning(sIocBoloVersionRetry, version, data[0], data[1]);
                    load = false;
                }
            } else {
                trace.warning(sIocBoloVersionInvalid);
            }
            if (load)
                loadClients();
        } else if (key == 0x10) {
            if (data[0] != -1 && data[1] != -1) {
                int version = data[0] << 8 | data[1];
                trace.info(sIocVersion, version);
                dataContainer->setIocVersion(version);
            } else {
                trace.warning(sIocVersionInvalid);
            }
        } else if (key == 0x20) {
            m_mostTimer.stop();
            unsigned state = data[4] << 24 | (unsigned char)data[5] << 16 | (unsigned char)data[6] << 8 |
                             (unsigned char)data[16];
            trace.info(sMostState, toByte(data[4]), toByte(data[5]), toByte(data[6]), toByte(data[14]),
                       toByte(data[15]), toByte(data[16]), state, state);
            dataContainer->setMostState(state);
            m_received |= 16;
            CSPHMostClient::notify(0xc0000000, 0);
            loadClients();
        } else if (key == 0x10007) {
            trace.info(sFrontSize, data[0]);
            dataContainer->setDisplayUnitSize(data[0] == 1, 1);
            m_displayUnits.m_value &= ~1;
        } else if (key == 0x10009) {
            trace.info(sRightSize, data[0]);
            dataContainer->setDisplayUnitSize(data[0] == 1, 2);
            m_displayUnits.m_value &= ~8;
        } else if (key == 0x10008) {
            trace.info(sLeftSize, data[0]);
            dataContainer->setDisplayUnitSize(data[0] == 1, 4);
            m_displayUnits.m_value &= ~64;
        }
        if (dataContainer->connectedDisplayUnits() && m_displayUnits.m_value == 0) {
            trace.info(sDisplayUnitsComplete);
            m_received |= 4;
            loadClients();
        }
    }
}
