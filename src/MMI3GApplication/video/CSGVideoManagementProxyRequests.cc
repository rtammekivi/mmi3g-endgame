/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CVideoParams {
public:
    void setName(const CHBString &name) { m_name = name; }
    void setScreen(const unsigned char &screen) { m_screen = screen; }
    void setClient(const unsigned char &client) { m_client = client; }
    void setVisible(const int &visible) { m_visible = visible; }
    void setMode(const int &mode) { m_mode = mode; }
    void setLayer(const unsigned char &layer) { m_layer = layer; }
    void setX(const short &x) { m_x = x; }
    void setY(const short &y) { m_y = y; }
    void setWidth(const short &width) { m_width = width; }
    void setHeight(const short &height) { m_height = height; }
    void setSourceScreen(const unsigned char &screen) { m_sourceScreen = screen; }
    void setSourceClient(const unsigned char &client) { m_sourceClient = client; }
    void setSourceLayer(const unsigned char &layer) { m_sourceLayer = layer; }
    void setSourceMode(const int &mode) { m_sourceMode = mode; }

private:
    CHBString m_name;
    unsigned char m_screen;
    unsigned char m_client;
    int m_visible;
    int m_mode;
    unsigned char m_layer;
    char m_17[11];
    short m_x;
    short m_y;
    short m_width;
    short m_height;
    unsigned char m_sourceScreen;
    unsigned char m_sourceClient;
    unsigned char m_sourceLayer;
    int m_sourceMode;
};

struct CVideoRequest : public CHBRequestMessage {
    CVideoParams m_params;
};

class CSGVideoManagementProxy : public CHBRequestProxy {
public:
    int registerClient(const void *owner, const CHBString &name, const unsigned char &screen,
                       const unsigned char &client) __asm__("FUN_0847dd3c");
    void setVisible(const unsigned char &screen, const unsigned char &client, int visible) __asm__("FUN_0847ddfc");
    void setLayer(const unsigned char &screen, const unsigned char &client, const int &mode, const unsigned char layer,
                  int visible) __asm__("FUN_0847de4c");
    void setWindow(const unsigned char &screen, const unsigned char &client, const short x, const short y,
                   const short width, const short height) __asm__("FUN_0847e218");
    void setSourcePosition(const unsigned char &screen, const unsigned char &client, const unsigned char layer, int mode,
                           const short x, const short y) __asm__("FUN_0847e294");

private:
    CVideoRequest *newRequest(int code) __asm__("FUN_0847dcec");
};

int CSGVideoManagementProxy::registerClient(const void *owner, const CHBString &name, const unsigned char &screen,
                                            const unsigned char &client)
{
    attach(0x80000002, ++m_sequence, owner);
    CVideoRequest *request = newRequest(13);
    CVideoParams &params = request->m_params;
    params.setName(name);
    params.setScreen(screen);
    params.setClient(client);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CSGVideoManagementProxy::setVisible(const unsigned char &screen, const unsigned char &client, int visible)
{
    CVideoRequest *request = newRequest(0);
    CVideoParams &params = request->m_params;
    params.setScreen(screen);
    params.setClient(client);
    params.setVisible(visible);
    post(request);
}

void CSGVideoManagementProxy::setLayer(const unsigned char &screen, const unsigned char &client, const int &mode,
                                       const unsigned char layer, int visible)
{
    CVideoRequest *request = newRequest(21);
    CVideoParams &params = request->m_params;
    params.setScreen(screen);
    params.setClient(client);
    params.setMode(mode);
    params.setLayer(layer);
    params.setVisible(visible);
    post(request);
}

void CSGVideoManagementProxy::setWindow(const unsigned char &screen, const unsigned char &client, const short x,
                                        const short y, const short width, const short height)
{
    CVideoRequest *request = newRequest(18);
    CVideoParams &params = request->m_params;
    params.setScreen(screen);
    params.setClient(client);
    params.setX(x);
    params.setY(y);
    params.setWidth(width);
    params.setHeight(height);
    post(request);
}

void CSGVideoManagementProxy::setSourcePosition(const unsigned char &screen, const unsigned char &client,
                                                const unsigned char layer, int mode, const short x, const short y)
{
    CVideoRequest *request = newRequest(20);
    CVideoParams &params = request->m_params;
    params.setSourceScreen(screen);
    params.setSourceClient(client);
    params.setSourceLayer(layer);
    params.setSourceMode(mode);
    params.setX(x);
    params.setY(y);
    post(request);
}
