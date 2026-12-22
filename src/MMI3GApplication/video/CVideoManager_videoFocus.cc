/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CVideoChannelC1ERKhP22CVideoControlInterface=0x084366bc _ZN13CVideoChannelD1Ev=0x08436824 */
#include "CVideoManager.h"

extern const char msgRequestVideoFocus[] __asm__("s_09512838");
extern const char msgCreatingChannel[] __asm__("s_09512868");
extern const char msgVideoFocusInvalid[] __asm__("s_095128ac");
extern const char msgNoChannelToRelease[] __asm__("s_095128e8");
extern const char msgNoConnectionToRelease[] __asm__("s_09512938");
extern const int secondVideoDevice __asm__("d_095d00b4");

enum { VIDEO_FOCUS_UNKNOWN = 3 };

enum {
    VIDEO_FOCUS_INVALID = 4,
    VIDEO_FOCUS_NO_DEVICE = 10,
    VIDEO_FOCUS_NO_SECOND_DEVICE,
    VIDEO_FOCUS_NO_DECODER
};

inline int CVideoManager::prepareDevice(CVideoConnection *connection, const unsigned char &source, const unsigned char &sink)
{
    if (m_control.openDevice(0)) {
        if (secondVideoDevice) {
            if (m_control.openSecondDevice(0)) {
                if (!hasActiveChannel() && !isDecoderAvailable(0)) {
                    m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_NO_DECODER);
                    connection->errorVideoFocus(VIDEO_FOCUS_NO_DECODER);
                    return 0;
                }
            } else {
                m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_NO_SECOND_DEVICE);
                connection->errorVideoFocus(VIDEO_FOCUS_NO_SECOND_DEVICE);
                return 0;
            }
        }
    } else {
        m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_NO_DEVICE);
        connection->errorVideoFocus(VIDEO_FOCUS_NO_DEVICE);
        return 0;
    }
    return 1;
}

void CVideoManager::requestVideoFocus(const unsigned char &source, const unsigned char &sink, const int &focus)
{
    CHBTrace trace(&traceVideoManagerRequest);
    trace.info(msgRequestVideoFocus, source, sink, focus);
    if (source && sink) {
        if (focus) {
            CVideoConnection *connection = findConnection(source, sink);
            if (connection) {
                if (prepareDevice(connection, source, sink)) {
                    CVideoChannel *channel = findChannel(sink);
                    if (!channel) {
                        CVideoChannel created(sink, &m_control);
                        trace.info(msgCreatingChannel, source, sink);
                        m_channels.append(created);
                        channel = findChannel(sink);
                    }
                    if (channel)
                        channel->requestFocus(connection);
                }
            } else {
                trace.error(msgVideoFocusInvalid);
                m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_INVALID);
            }
        } else {
            CVideoConnection *connection = findConnection(source, sink);
            if (connection) {
                CVideoChannel *channel = findChannel(sink);
                if (channel) {
                    channel->releaseFocus(connection);
                } else {
                    trace.error(msgNoChannelToRelease, source, sink, focus);
                    m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_INVALID);
                }
            } else {
                trace.error(msgNoConnectionToRelease, source, sink, focus);
                m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_INVALID);
            }
        }
        printState();
        notifyFocus();
    } else {
        trace.error(msgVideoFocusInvalid);
        m_stub->responseVideoFocus(source, sink, VIDEO_FOCUS_UNKNOWN, VIDEO_FOCUS_INVALID);
    }
}
