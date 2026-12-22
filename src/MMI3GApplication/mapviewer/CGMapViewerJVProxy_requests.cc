/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGMapViewerJVParams {
public:
    void setAxis(const int &axis) { m_axis = axis; }
    void setAngle(const float &angle) { m_angle = angle; }
    void setScale(const float &scale) { m_scale = scale; }
    void setX(const float &x) { m_x = x; }
    void setY(const float &y) { m_y = y; }
    void setEnabled(const bool &isEnabled) { m_isEnabled = isEnabled; }

private:
    int m_reserved[8];
    int m_axis;
    float m_angle;
    float m_scale;
    float m_x;
    float m_y;
    int m_reservedState[7];
    bool m_isEnabled;
};

struct CGMapViewerJVRequest {
    char m_header[56];
    CGMapViewerJVParams m_params;
};

class CGMapViewerJVProxy {
public:
    void setRotation(const int &axis, const float angle) __asm__("FUN_08d24828");
    void setScale(const float scale) __asm__("FUN_08d2486c");
    void setTranslation(const float x, const float y) __asm__("FUN_08d248a4");
    void setEnabled(const bool isEnabled) __asm__("FUN_08d24960");

private:
    CGMapViewerJVRequest *newRequest(int id) __asm__("FUN_08d24660");
    void post(CGMapViewerJVRequest *request) __asm__("FUN_08093164");
};

void CGMapViewerJVProxy::setRotation(const int &axis, const float angle)
{
    CGMapViewerJVRequest *request = newRequest(7);
    CGMapViewerJVParams &params = request->m_params;
    params.setAxis(axis);
    params.setAngle(angle);
    post(request);
}

void CGMapViewerJVProxy::setScale(const float scale)
{
    CGMapViewerJVRequest *request = newRequest(8);
    CGMapViewerJVParams &params = request->m_params;
    params.setScale(scale);
    post(request);
}

void CGMapViewerJVProxy::setTranslation(const float x, const float y)
{
    CGMapViewerJVRequest *request = newRequest(9);
    CGMapViewerJVParams &params = request->m_params;
    params.setX(x);
    params.setY(y);
    post(request);
}

void CGMapViewerJVProxy::setEnabled(const bool isEnabled)
{
    CGMapViewerJVRequest *request = newRequest(14);
    CGMapViewerJVParams &params = request->m_params;
    params.setEnabled(isEnabled);
    post(request);
}
