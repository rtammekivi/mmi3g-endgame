/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);

enum { MAXIMUM_MEDIA = 10 };
enum { DEVICE_EMPTY = 0, DEVICE_LOADED = 1, DEVICE_CHECKING = 2, DEVICE_UNKNOWN = 3 };
enum { STATUS_NO_ACTIVE_MEDIUM = 1, STATUS_ACTIVE_MEDIUM = 2 };

struct CAudioMedium {
    int m_0;
    int m_state;
    int m_contents;
    int m_12;
    int m_type;
};

class CAudioMediumList {
public:
    int count() const { return m_count; }
    CAudioMedium &operator[](int index) __asm__("FUN_085d4a44");

private:
    int m_count;
    int m_4[7];
};

struct CAudioDeviceState {
    int m_status;
    int m_count;
    int m_states[MAXIMUM_MEDIA];
    int m_contents[MAXIMUM_MEDIA];
    int m_mediaState;
    int m_errors[MAXIMUM_MEDIA];
};

class CAudioManagementResponder {
public:
    virtual void responseDeviceState(const CAudioDeviceState &state, int error);
};

class CGAudioManagementDevCtrl {
public:
    virtual ~CGAudioManagementDevCtrl();
    void requestDeviceState() __asm__("FUN_085d4f38");

private:
    int m_4;
    CAudioManagementResponder *m_responder;
    int m_12[11];
    CAudioMediumList m_media;
    unsigned char m_activeMedium;
    int m_92[5];
    int m_mediaState;
};

extern const CHBTraceInfo traceDeviceState __asm__("d_09ce1bc4");
extern const char sRequest[] __asm__("s_0958df40");

void CGAudioManagementDevCtrl::requestDeviceState()
{
    CHBTrace trace(&traceDeviceState);
    trace.info(sRequest);
    CAudioDeviceState state;
    memset(&state, 0, sizeof state);
    state.m_status = 0;
    if (m_activeMedium == 0)
        state.m_status = STATUS_NO_ACTIVE_MEDIUM;
    else
        state.m_status = STATUS_ACTIVE_MEDIUM;
    for (unsigned char i = 0; i < MAXIMUM_MEDIA; i++)
        state.m_states[i] = DEVICE_UNKNOWN;
    state.m_count = m_media.count();
    for (unsigned char i = 0; i < m_media.count(); i++) {
        switch (m_media[i].m_state) {
        case 0:
            state.m_states[i] = DEVICE_EMPTY;
            state.m_errors[i] = 0;
            break;
        case 1:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 1;
            break;
        case 2:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 6;
            break;
        case 3:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 7;
            break;
        case 4:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 3;
            break;
        case 5:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 2;
            break;
        case 7:
            state.m_states[i] = DEVICE_LOADED;
            state.m_errors[i] = 0;
            break;
        case 6:
            state.m_states[i] = DEVICE_CHECKING;
            state.m_errors[i] = 0;
            break;
        default:
            state.m_states[i] = DEVICE_UNKNOWN;
            state.m_errors[i] = 0;
            break;
        }
        state.m_contents[i] = m_media[i].m_contents;
    }
    state.m_mediaState = m_mediaState;
    m_responder->responseDeviceState(state, 0);
}
