/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CMediumListC1ERKS_=0x0876f624 _ZN11CMediumListD1Ev=0x0876e40c */
#include "CHBTraceMacros.h"
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceCableCode __asm__("d_09cf78d0");
extern const char sErrorInvalid[] __asm__("s_095e7324");
extern const char sInformationError[] __asm__("s_095e7354");
extern const char sNewCableCode[] __asm__("s_095e7388");
extern const char sUnknownCableCode[] __asm__("s_095e73c0");
extern const char sNewAuxCode[] __asm__("s_095e73f8");

enum { MODEL_INFORMATION = 0x80000001 };
enum { MODEL_VALID = 2 };
enum { NAMESPACE_IOC = 3 };
enum { KEY_CABLE_CODE = 36, KEY_AUX_CODE = 0x140028 };
enum { AMICABLECODE_UNKNOWN = 254 };

void CPMediaListCtrl::onHardwareModel(const SPlayerModelEvent &event)
{
    CHBTrace trace(&traceCableCode);
    if (event.id == MODEL_INFORMATION) {
        int isNameSpaceValid = m_hardware->isNameSpaceValid;
        if (m_hardware->getNameSpace() != NAMESPACE_IOC || isNameSpaceValid != MODEL_VALID)
            return;
        int isKeyValid = m_hardware->isKeyValid;
        long long key = m_hardware->getKey();
        bool isUnknown = key != KEY_CABLE_CODE && key != KEY_AUX_CODE;
        if (isUnknown || isKeyValid != MODEL_VALID)
            return;
        const int &error = m_hardware->getError();
        if (m_hardware->isErrorValid != MODEL_VALID) {
            trace.error(sErrorInvalid);
            return;
        }
        if (error) {
            TRACE_ERROR(trace, sInformationError, error, key);
            return;
        }
        bool isChanged = false;
        if (key == KEY_CABLE_CODE) {
            int isValueValid = m_hardware->isValueValid;
            int code = m_hardware->getValue();
            if (isValueValid == MODEL_VALID && m_cableCode != code) {
                if (trace.isEnabled(64)) {
                    int oldCode = m_cableCode;
                    trace.debug(sNewCableCode, cableCodeText(oldCode), oldCode);
                }
                if (code != AMICABLECODE_UNKNOWN) {
                    m_cableCode = code;
                    isChanged = true;
                } else if (trace.isEnabled(64)) {
                    trace.debug(sUnknownCableCode);
                }
            }
        } else if (key == KEY_AUX_CODE) {
            int isValueValid = m_hardware->isValueValid;
            unsigned code = m_hardware->getValue();
            if (isValueValid == MODEL_VALID) {
                trace.info(sNewAuxCode, code);
                int isUnplugged = (code >> 2) & 1;
                int isPlugged = !isUnplugged;
                if (m_isAuxPlugged != isPlugged) {
                    m_isAuxPlugged = isPlugged;
                    isChanged = true;
                }
            }
        }
        if (isChanged) {
            updateDevices(1);
            CMediumList media(m_media);
            publish(media);
        }
    }
}
