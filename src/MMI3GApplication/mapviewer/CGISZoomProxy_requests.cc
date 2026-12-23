/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGISZoomClient;

class CGISZoomParams {
public:
    void setManeuver(const unsigned short &maneuver) { m_maneuver = maneuver; }
    void setScale(const unsigned char &scale) { m_scale = scale; }

private:
    int m_reserved[7];
    unsigned short m_maneuver;
    int m_reservedScale;
    unsigned char m_scale;
};

struct CGISZoomRequest {
    char m_header[52];
    int m_requestId;
    CGISZoomParams m_params;
};

class CGISZoomProxy {
public:
    int showManeuver(CGISZoomClient *client, const unsigned short maneuver, const unsigned char scale) __asm__("FUN_08d26f28");

private:
    CGISZoomRequest *newRequest(int id) __asm__("FUN_08d26e70");
    void post(CGISZoomRequest *request) __asm__("FUN_08093164");
    void track(unsigned id, int requestId, CGISZoomClient *client) __asm__("FUN_08094130");

    char m_reserved[16];
    int m_requestId;
};

int CGISZoomProxy::showManeuver(CGISZoomClient *client, const unsigned short maneuver, const unsigned char scale)
{
    track(0x80000002, ++m_requestId, client);
    CGISZoomRequest *request = newRequest(7);
    CGISZoomParams &params = request->m_params;
    params.setManeuver(maneuver);
    params.setScale(scale);
    request->m_requestId = m_requestId;
    post(request);
    return m_requestId;
}
