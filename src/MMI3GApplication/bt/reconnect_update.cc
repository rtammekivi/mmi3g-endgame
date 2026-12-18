/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN21CReconnectListHandlerC1Ev=0x0880f8b4 _ZN17CReconnectElementC1Ev=0x08809d7c _ZTV12CBTReconnect=0x0964bb70 _ZN12CBTReconnectC1EP18CBluetoothPresCtrl=0x0880a254 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { ST_TELEPHONY_HFP = 2, ST_TELEPHONY_SIMAP = 4, ST_AUDIO_SOURCE = 0x400, ST_ALL = 0x1fffff };
enum { SC_ERROR_RFCOMM = 3 };
enum { AUDIO_SOURCE_REFUSALS = 3 };

extern const CHBTraceInfo traceUpdateReconnectLists __asm__("d_09cfbe58");
extern const CEnumName serviceTypeNames[] __asm__("d_0964cbe4");
extern const CEnumName serviceErrorNames[] __asm__("d_0964ccac");
extern const char msgUpdate[] __asm__("s_0964c0e0");
extern const char msgUpdateRfcomm[] __asm__("s_0964c12c");

extern "C" int slogf(int opcode, int severity, const char *fmt, ...);
extern "C" int strcmp(const char *a, const char *b);
extern "C" char *strncpy(char *dst, const char *src, unsigned n);

static char refusedAddress[20];
static int refusedCount;

void CBTReconnect::updateReconnectLists(const CHBString &address, const int &service, unsigned taskID, int success,
                                        const int result)
{
    int error = result;
    CHBTrace trace(&traceUpdateReconnectLists);
    trace.info(msgUpdate, enumName(serviceTypeNames, service), address.c_str(), success, enumName(serviceErrorNames, error), taskID);
    int reason = 0;
    if (success) {
        reason = service == ST_TELEPHONY_HFP || service == ST_TELEPHONY_SIMAP;
        mLists.removeFromReconnectLists(address, service);
        if (service == ST_AUDIO_SOURCE)
            refusedCount = 0;
    }
    if (taskID && taskID == mReconnectionTaskID) {
        if (error == SC_ERROR_RFCOMM) {
            trace.error(msgUpdateRfcomm, address.c_str());
            mLists.deleteElement(address, ST_ALL);
        }
        if (service == ST_AUDIO_SOURCE && !success) {
            int present = m_presCtrl->isServiceConnected(address);
            int refused = 0;
            if (present) {
                if (strcmp(refusedAddress, address.c_str()) != 0) {
                    strncpy(refusedAddress, address.c_str(), sizeof refusedAddress - 1);
                    refusedCount = 0;
                }
                refused = ++refusedCount;
            }
            slogf(10000, 2, "bt reconnect a2dp %s error %d present %d refused %d", address.c_str(), error, present,
                  refused);
            if (refused >= AUDIO_SOURCE_REFUSALS) {
                refusedCount = 0;
                mLists.deleteElement(address, ST_AUDIO_SOURCE);
            }
        }
        mReconnectionTaskID = 0;
        startReconnectTimer(reason);
    }
}
