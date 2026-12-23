/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

extern CHBProxyRequestMap posInfoReplies __asm__("d_09d0d054");
extern CHBProxyRequestMap mapViewerJVReplies __asm__("d_09d0d0a4");
extern CHBProxyRequestMap mapViewerReplies __asm__("d_09d0d0f0");
extern CHBProxyRequestMap isZoomReplies __asm__("d_09d0d13c");

struct CGMapManeuverList {
    CGMapManeuverList &operator=(const CGMapManeuverList &other) __asm__("FUN_08125720");

    int m_data[14];
};

struct CGMapViewerCamera {
    CGMapViewerCamera &operator=(const CGMapViewerCamera &other) __asm__("FUN_08d30b2a");

    int m_data[8];
};

struct CGMapViewerAttributes {
    const int &state() const { return m_state; }
    const short &mode() const { return m_mode; }
    const CGMapManeuverList &maneuvers() const { return m_maneuvers; }

    int m_state;
    short m_mode;
    CGMapManeuverList m_maneuvers;
};

struct CGISZoomAttributes : CGMapViewerAttributes {
    const int &scale() const { return m_scale; }
    const short &maneuver() const { return m_maneuver; }

    int m_reserved;
    CGMapViewerCamera m_camera;
    int m_scale;
    short m_maneuver;
    int m_result;
};

class CGISZoomNotification : public CHBProxyMessage {
public:
    const CGISZoomAttributes &attributes() const { return m_attributes; }
    const int &result() const { return m_attributes.m_result; }

    CGISZoomAttributes m_attributes;
};

class CGMapViewerNotification : public CHBProxyMessage {
public:
    const CGMapViewerAttributes &attributes() const { return m_attributes; }

    CGMapViewerAttributes m_attributes;
};

struct CGMapViewerStates {
    const int &state() const { return m_state; }
    const int &visibility() const { return m_visibility; }

    int m_state;
    int m_visibility;
};

class CGMapViewerStateNotification : public CHBProxyMessage {
public:
    const CGMapViewerStates &attributes() const { return m_attributes; }

    CGMapViewerStates m_attributes;
};

class CGMapPosInfoMessageProxy : public CHBProxy {
public:
    void handleMessage(const CHBProxyMessage &message) __asm__("FUN_08d230a8");
};

class CGMapViewerJVMessageProxy : public CHBProxy {
public:
    void handleMessage(const CGMapViewerNotification &message) __asm__("FUN_08d24b70");

private:
    int m_state;
    short m_mode;
    CGMapManeuverList m_maneuvers;
};

class CGMapViewerMessageProxy : public CHBProxy {
public:
    void handleMessage(const CGMapViewerStateNotification &message) __asm__("FUN_08d26020");

private:
    int m_state;
    int m_visibility;
};

class CGISZoomMessageProxy : public CHBProxy {
public:
    void handleMessage(const CGISZoomNotification &message) __asm__("FUN_08d27270");

private:
    void acknowledge() {}

    int m_state;
    short m_mode;
    CGMapManeuverList m_maneuvers;
    char m_reserved[196 - 164];
    CGMapViewerCamera m_camera;
    int m_scale;
    short m_maneuver;
    int m_result;
};

void CGMapPosInfoMessageProxy::handleMessage(const CHBProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = posInfoReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CGMapViewerJVMessageProxy::handleMessage(const CGMapViewerNotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.attributes().state();
                break;
            case 0xc0000001:
                m_mode = message.attributes().mode();
                break;
            case 0xc0000002:
                m_maneuvers = message.attributes().maneuvers();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = mapViewerJVReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CGMapViewerMessageProxy::handleMessage(const CGMapViewerStateNotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.attributes().state();
                break;
            case 0xc0000001:
                m_visibility = message.attributes().visibility();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = mapViewerReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CGISZoomMessageProxy::handleMessage(const CGISZoomNotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.attributes().state();
                break;
            case 0xc0000001:
                m_mode = message.attributes().mode();
                break;
            case 0xc0000002:
                m_maneuvers = message.attributes().maneuvers();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_camera = message.m_attributes.m_camera;
                break;
            case 0x80000001:
                m_scale = message.attributes().scale();
                m_maneuver = message.attributes().maneuver();
                break;
            case 0x80000002:
                m_result = message.result();
                break;
            case 0x80000003:
                acknowledge();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = isZoomReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
