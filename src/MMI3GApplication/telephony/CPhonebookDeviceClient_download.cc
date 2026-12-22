/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9THBVectorI19TelPhonebookStorageEixEi=0x08989198 _ZN9THBVectorI19TelPhonebookStorageE6removeEii=0x0899fce4 _ZNK9THBVectorI19TelPhonebookStorageE7indexOfERKS0_=0x089889e8 _ZNK9THBVectorI25TelPhonebookStorageResultEixEi=0x089a1154 _ZNK9THBVectorI20TelPhonebookProtocolEixEi=0x089a1188 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07950 __asm__("d_09d07950");
extern const char s_0970d2d4[] __asm__("s_0970d2d4");
extern const char s_0970d2d8[] __asm__("s_0970d2d8");
extern const char s_0970d2dc[] __asm__("s_0970d2dc");
extern const char s_0970d2e0[] __asm__("s_0970d2e0");
extern const char s_0970d2e4[] __asm__("s_0970d2e4");
extern const char s_0970d2e8[] __asm__("s_0970d2e8");
extern const char s_0970d2ec[] __asm__("s_0970d2ec");
extern const char s_0970d320[] __asm__("s_0970d320");
extern const char s_0970d34c[] __asm__("s_0970d34c");
extern const char s_0970d368[] __asm__("s_0970d368");
extern const char s_0970d390[] __asm__("s_0970d390");
extern const char s_0970d3a4[] __asm__("s_0970d3a4");
extern const char s_0970d3b4[] __asm__("s_0970d3b4");
extern const char s_0970d3cc[] __asm__("s_0970d3cc");
extern const char s_0970d410[] __asm__("s_0970d410");
extern const char s_0970d450[] __asm__("s_0970d450");
extern const char s_0970d490[] __asm__("s_0970d490");
extern const char s_0970d4d0[] __asm__("s_0970d4d0");
extern const char s_0970d50c[] __asm__("s_0970d50c");

void CPhonebookDeviceClient::responseDownload(const int &result, const THBVector<TelPhonebookStorageResult> &results,
    const THBVector<TelPhonebookProtocol> &protocols)
{
    CHBTrace trace(&d_09d07950);
    int i;
    int authFailed = 0;
    CHBString address = m_ctrl->getBluetooth().getAddress();
    if (result != PBRES_OK) {
        reportPhonebookDownload(1, address.c_str(), 0, 0);
    } else if (results.count() != m_storages.count()) {
        reportPhonebookDownload(1, address.c_str(), 0, 0);
    } else {
        for (i = 0; !authFailed && i < m_storages.count(); i++) {
            int supported = m_ctrl->getSupportedStorages().indexOf(m_storages[i]);
            if (results[i] == PBSTORAGE_AUTH_FAILED) {
                authFailed = 1;
            } else if (results[i] != PBSTORAGE_OK && supported != -1) {
                CHBString text(address);
                CHBString protocol;
                switch (protocols[i]) {
                case PBPROTOCOL_4:
                case PBPROTOCOL_5:
                    protocol = CHBString(s_0970d2d4);
                    break;
                case PBPROTOCOL_3:
                    protocol = CHBString(s_0970d2d8);
                    break;
                case PBPROTOCOL_7:
                    protocol = CHBString(s_0970d2dc);
                    break;
                case PBPROTOCOL_1:
                case PBPROTOCOL_2:
                    protocol = CHBString(s_0970d2e0);
                    break;
                case PBPROTOCOL_6:
                    protocol = CHBString(s_0970d2e4);
                    break;
                default:
                    protocol = CHBString(s_0970d2e8);
                    break;
                }
                switch (m_storages[i]) {
                case STORAGE_LAST_DIALED:
                    reportPhonebookDownload(2, text.c_str(), 0, 0);
                    break;
                case STORAGE_RECEIVED:
                    reportPhonebookDownload(2, text.c_str(), 0, 0);
                    break;
                case STORAGE_MISSED:
                    reportPhonebookDownload(2, text.c_str(), 0, 0);
                    break;
                case STORAGE_ME:
                    text.append(CHBString(s_0970d2d8));
                    text.append(protocol);
                    reportPhonebookDownload(1, text.c_str(), 0, 0);
                    break;
                case STORAGE_SIM:
                    text.append(CHBString(s_0970d2d4));
                    text.append(protocol);
                    reportPhonebookDownload(1, text.c_str(), 0, 0);
                    break;
                }
            }
        }
    }
    authFailed = 0;
    switch (result) {
    case PBRES_OK:
        if (results.count() != m_storages.count()) {
            trace.error(s_0970d2ec);
        } else {
            for (i = 0; !authFailed && i < m_storages.count(); i++) {
                const TelPhonebookStorage &storage = m_storages[i];
                const TelPhonebookStorageResult &storageResult = results[i];
                const TelPhonebookProtocol &protocol = protocols[i];
                trace.info(s_0970d320, storage, storageResult, protocol);
                switch (m_storages[i]) {
                case STORAGE_SIM:
                case STORAGE_ME:
                case STORAGE_LAST_DIALED:
                case STORAGE_RECEIVED:
                case STORAGE_MISSED:
                case STORAGE_COMBINED_CALLS: {
                    CPhonebookStorageList &supported = m_ctrl->getSupportedStorages();
                    int index = supported.indexOf(m_storages[i]);
                    if (results[i] == PBSTORAGE_AUTH_FAILED) {
                        trace.info(s_0970d34c, m_storages[i]);
                        authFailed = 1;
                    } else if (results[i] != PBSTORAGE_OK && index != -1) {
                        trace.warning(s_0970d368);
                        if (m_storages[i] != STORAGE_ME && m_storages[i] != STORAGE_SIM) {
                            trace.info(s_0970d390);
                            supported.removeAt(index);
                        }
                    } else {
                        const TelPhonebookStorage &downloaded = m_storages[i];
                        const TelPhonebookProtocol &used = protocols[i];
                        m_ctrl->getProtocols().set(downloaded, used);
                    }
                    break;
                }
                default:
                    trace.info(s_0970d3a4);
                    break;
                }
            }
        }
        if (authFailed)
            m_ctrl->getFSM().authFailed();
        else
            m_ctrl->getFSM().downloadFinished();
        break;
    case PBRES_ABORTED:
        m_ctrl->getFSM().reportDownloadAborted();
        break;
    case PBRES_AUTH_FAILED:
        trace.info(s_0970d3b4);
        m_ctrl->getFSM().authFailed();
        break;
    case PBRES_PARAMETER_ERROR:
        trace.warning(s_0970d3cc, result);
        m_ctrl->getFSM().disconnect();
        break;
    case PBRES_NOT_ALLOWED:
        trace.warning(s_0970d410, result);
        m_ctrl->getFSM().disconnect();
        break;
    case PBRES_NOT_SUPPORTED:
        trace.warning(s_0970d450, result);
        m_ctrl->getFSM().disconnect();
        break;
    case PBRES_SYSTEM_ERROR:
        trace.warning(s_0970d490, result);
        m_ctrl->getFSM().disconnect();
        break;
    case PBRES_TIMEOUT:
        trace.warning(s_0970d4d0, result);
        m_ctrl->getFSM().disconnect();
        break;
    default:
        trace.error(s_0970d50c, result);
        m_ctrl->getFSM().disconnect();
        break;
    }
}
