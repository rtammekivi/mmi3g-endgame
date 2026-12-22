/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#include "CVCardExchangePresCtrl.h"

extern const CHBTraceInfo traceMcdRuleListUpdate __asm__("d_09d00180");
extern const char ruleListText[] __asm__("s_09690c58");
extern const char ruleText[] __asm__("s_09690c98");
extern const char usbStickText[] __asm__("s_09690cc8");
extern const char sdCardLeftText[] __asm__("s_09690cd4");
extern const char sdCardRightText[] __asm__("s_09690ce4");
extern const char vcardsFolderText[] __asm__("s_09690cf4");

extern const CHBString emptyString __asm__("d_09a6b4c0");

void checkAccess(const char *path) __asm__("FUN_088a16d8");
int storageIndex(int storage) __asm__("FUN_088a14ec");

static inline int isPresent(int index) { return index >= 0; }
static inline int isActive(int state) { return state != 0; }

void CVCardExchangePresCtrl::updateMcdRuleList(const CMcdRuleList &rules)
{
    onMcdRuleListUpdate(rules, 2);
}

void CVCardExchangePresCtrl::onMcdRuleListUpdate(const CMcdRuleList &rules, const int &validity)
{
    CHBTrace trace(&traceMcdRuleListUpdate);
    int usb = -1;
    int sdCardLeft = -1;
    int sdCardRight = -1;
    if (validity == 2) {
        if (trace.isEnabled(64))
            trace.debug(ruleListText, rules.count());
        for (int i = 0; i < rules.count(); i++) {
            if (trace.isEnabled(64)) {
                const char *name = rules[i].m_name.c_str();
                const char *mountPath = rules[i].m_mountPath.c_str();
                const char *deviceName = rules[i].m_deviceName.c_str();
                const char *state = mcdStateName(rules[i].m_state);
                trace.debug(ruleText, name, mountPath, deviceName, state);
            }
            if ((rules[i].m_name == usbStickText && rules[i].m_state == 2) != 0)
                usb = i;
            else if ((rules[i].m_name == sdCardLeftText && rules[i].m_state == 2) != 0)
                sdCardLeft = i;
            else if ((rules[i].m_name == sdCardRightText && rules[i].m_state == 2) != 0)
                sdCardRight = i;
        }
        if (__builtin_expect(isActive(usbState()) != isPresent(usb), 0)) {
            if (usb > -1) {
                CSPHVCardExchangeStub::setUSBState(2);
                const CHBString &mountPath = rules[usb].m_mountPath;
                m_usbPath = mountPath;
                int index = storageIndex(STORAGE_USB);
                m_devicePaths[index] = m_usbPath;
                m_usbPath += vcardsFolderText;
                const CHBString &deviceName = rules[usb].m_deviceName;
                m_deviceNames[index] = deviceName;
                checkAccess(m_usbPath.c_str());
                m_usbState = 2;
                updateFileNames(STORAGE_USB, m_usbPath);
            } else {
                CSPHVCardExchangeStub::setUSBState(0);
                m_usbPath = emptyString;
            }
        }
        if (__builtin_expect(isActive(sdCardLeftState()) != isPresent(sdCardLeft), 0)) {
            if (sdCardLeft > -1) {
                CSPHVCardExchangeStub::setSdCardLeftState(2);
                const CHBString &mountPath = rules[sdCardLeft].m_mountPath;
                m_sdCardLeftPath = mountPath;
                int index = storageIndex(STORAGE_SD_CARD_LEFT);
                m_devicePaths[index] = m_sdCardLeftPath;
                m_sdCardLeftPath += vcardsFolderText;
                const CHBString &deviceName = rules[sdCardLeft].m_deviceName;
                m_deviceNames[index] = deviceName;
                checkAccess(m_sdCardLeftPath.c_str());
                m_sdCardLeftState = 2;
                updateFileNames(STORAGE_SD_CARD_LEFT, m_sdCardLeftPath);
            } else {
                CSPHVCardExchangeStub::setSdCardLeftState(0);
                m_sdCardLeftPath = emptyString;
            }
        }
        if (__builtin_expect(isActive(sdCardRightState()) != isPresent(sdCardRight), 0)) {
            if (sdCardRight > -1) {
                CSPHVCardExchangeStub::setSdCardRightState(2);
                const CHBString &mountPath = rules[sdCardRight].m_mountPath;
                m_sdCardRightPath = mountPath;
                int index = storageIndex(STORAGE_SD_CARD_RIGHT);
                m_devicePaths[index] = m_sdCardRightPath;
                m_sdCardRightPath += vcardsFolderText;
                const CHBString &deviceName = rules[sdCardRight].m_deviceName;
                m_deviceNames[index] = deviceName;
                checkAccess(m_sdCardRightPath.c_str());
                m_sdCardRightState = 2;
                updateFileNames(STORAGE_SD_CARD_RIGHT, m_sdCardRightPath);
            } else {
                CSPHVCardExchangeStub::setSdCardRightState(0);
                m_sdCardRightPath = emptyString;
            }
        }
    }
}
