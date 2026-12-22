/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CVideoConnectionListC1Ev=0x08429bd8 _ZN20CVideoConnectionListD1Ev=0x0805f374 */
#include "CVideoManager.h"

extern const char msgActivityBadResult[] __asm__("s_0951240c");
extern const char msgActivitySourceInactive[] __asm__("s_0951245c");
extern const char msgActivityNoViewport[] __asm__("s_095124b0");
extern const char msgActivityFailed[] __asm__("s_09512524");
extern const char msgActivityNoConnection[] __asm__("s_0951256c");
extern const char msgActivityInvalid[] __asm__("s_095125e0");
extern const unsigned char anyVideoSource __asm__("d_09511529");
extern const int activityTestOnAnyConnection __asm__("d_095d00b0");

enum { ACTIVITY_UNKNOWN = 3, LOCK_UNKNOWN = 2, STANDARD_UNKNOWN = 3 };

enum {
    ACTIVITY_OK,
    ACTIVITY_FAILED,
    ACTIVITY_NO_CONNECTION,
    ACTIVITY_INVALID = 4,
    ACTIVITY_BAD_RESULT,
    ACTIVITY_SOURCE_INACTIVE,
    ACTIVITY_DRIVER_ERROR = 9
};

void CVideoManager::requestActivityDetection(const unsigned char &source, const unsigned char &sink)
{
    CHBTrace trace(&traceVideoManagerRequest);
    if (source && sink) {
        CVideoConnection *connection = findActivityConnection(source, sink);
        CVideoSink *channel = findSink(sink);
        int missing = !connection;
        int known = channel != 0;
        if (missing & known) {
            if (activityTestOnAnyConnection) {
                CVideoConnectionList connections;
                findConnections(anyVideoSource, sink, connections);
                if (connections.count() > 0)
                    connection = connections[0];
            }
        }
        int found = connection != 0;
        int valid = channel != 0;
        if (found & valid) {
            int activity = ACTIVITY_UNKNOWN;
            int standard = STANDARD_UNKNOWN;
            int lock = LOCK_UNKNOWN;
            int result = ACTIVITY_FAILED;
            result = channel->testActivity(connection, activity, lock, standard);
            if (result == ACTIVITY_OK) {
                m_stub->responseActivity(source, sink, activity, lock, standard, result);
            } else if (result == ACTIVITY_BAD_RESULT) {
                trace.error(msgActivityBadResult);
                m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, ACTIVITY_DRIVER_ERROR);
            } else if (result == ACTIVITY_SOURCE_INACTIVE) {
                trace.error(msgActivitySourceInactive);
                m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, result);
            } else if (result == ACTIVITY_NO_CONNECTION) {
                trace.error(msgActivityNoViewport);
                m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, result);
            } else {
                trace.error(msgActivityFailed);
                m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, ACTIVITY_FAILED);
            }
        } else {
            trace.error(msgActivityNoConnection, connection, channel);
            m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, ACTIVITY_NO_CONNECTION);
        }
    } else {
        trace.error(msgActivityInvalid);
        m_stub->responseActivity(source, sink, ACTIVITY_UNKNOWN, LOCK_UNKNOWN, STANDARD_UNKNOWN, ACTIVITY_INVALID);
    }
}
