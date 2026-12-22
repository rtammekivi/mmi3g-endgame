/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"

struct CVideoLayerSettings {
    CVideoLayerSettings &operator=(const CVideoLayerSettings &settings) __asm__("FUN_08430cac");
    char m_0[4];
};

class CVideoClientParams {
public:
    void setScreen(const unsigned char &screen) { m_screen = screen; }
    void setClient(const unsigned char &client) { m_client = client; }
    void setState(const int &state) { m_state = state; }
    void setX(const short &x) { m_x = x; }
    void setY(const short &y) { m_y = y; }
    void setWidth(const short &width) { m_width = width; }
    void setHeight(const short &height) { m_height = height; }
    void setLayerScreen(const unsigned char &screen) { m_layerScreen = screen; }
    void setLayerClient(const unsigned char &client) { m_layerClient = client; }
    void setLayer(const unsigned char &layer) { m_layer = layer; }
    void setLayerMode(const int &mode) { m_layerMode = mode; }
    void setLayerSettings(const CVideoLayerSettings &settings) { m_layerSettings = settings; }

private:
    unsigned char m_screen;
    unsigned char m_client;
    int m_state;
    char m_8[8];
    short m_x;
    short m_y;
    short m_width;
    short m_height;
    unsigned char m_layerScreen;
    unsigned char m_layerClient;
    unsigned char m_layer;
    int m_layerMode;
    CVideoLayerSettings m_layerSettings;
};

struct CVideoClientRequest : public CHBRequestMessage {
    CVideoClientParams m_params;
};

class CSGVideoManagementClientProxy : public CHBRequestProxy {
public:
    void setWindow(const unsigned char &screen, const unsigned char &client, const short x, const short y,
                   const short width, const short height) __asm__("FUN_0847bdcc");
    void setLayerPosition(const unsigned char &screen, const unsigned char &client, const unsigned char layer, int mode,
                          const short x, const short y) __asm__("FUN_0847be48");
    void setLayerSettings(const unsigned char &screen, const unsigned char &client, const unsigned char layer,
                          const CVideoLayerSettings &settings) __asm__("FUN_0847bec8");
    void setLayerState(const unsigned char &screen, const unsigned char &client, const unsigned char layer,
                       const int &state) __asm__("FUN_0847c0bc");

private:
    CVideoClientRequest *newRequest(int code) __asm__("FUN_0847bad0");
};

void CSGVideoManagementClientProxy::setWindow(const unsigned char &screen, const unsigned char &client, const short x,
                                              const short y, const short width, const short height)
{
    CVideoClientRequest *request = newRequest(14);
    CVideoClientParams &params = request->m_params;
    params.setScreen(screen);
    params.setClient(client);
    params.setX(x);
    params.setY(y);
    params.setWidth(width);
    params.setHeight(height);
    post(request);
}

void CSGVideoManagementClientProxy::setLayerPosition(const unsigned char &screen, const unsigned char &client,
                                                     const unsigned char layer, int mode, const short x, const short y)
{
    CVideoClientRequest *request = newRequest(16);
    CVideoClientParams &params = request->m_params;
    params.setLayerScreen(screen);
    params.setLayerClient(client);
    params.setLayer(layer);
    params.setLayerMode(mode);
    params.setX(x);
    params.setY(y);
    post(request);
}

void CSGVideoManagementClientProxy::setLayerSettings(const unsigned char &screen, const unsigned char &client,
                                                     const unsigned char layer, const CVideoLayerSettings &settings)
{
    CVideoClientRequest *request = newRequest(18);
    CVideoClientParams &params = request->m_params;
    params.setLayerScreen(screen);
    params.setLayerClient(client);
    params.setLayer(layer);
    params.setLayerSettings(settings);
    post(request);
}

void CSGVideoManagementClientProxy::setLayerState(const unsigned char &screen, const unsigned char &client,
                                                  const unsigned char layer, const int &state)
{
    CVideoClientRequest *request = newRequest(17);
    CVideoClientParams &params = request->m_params;
    params.setLayerScreen(screen);
    params.setLayerClient(client);
    params.setLayer(layer);
    params.setState(state);
    post(request);
}
