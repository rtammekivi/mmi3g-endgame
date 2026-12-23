/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Flt=0x09a61148 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CGSoarTerrainProxyC1EP12CGSoarClient=0x09353dd8 _ZN18CGSoarTerrainProxyD1Ev=0x09353b24 _ZN18CGSoarTerrainProxyD0Ev=0x09353a98 _ZThn4_N18CGSoarTerrainProxyD1Ev=0x09353b18 _ZThn4_N18CGSoarTerrainProxyD0Ev=0x09353a8c _ZN21CGAccessorMapListenerC2Ev=0x09353b9c _ZN21CGAccessorMapListenerD2Ev=0x09353a6c _ZN13CGAccessorMapC1Ev=0x093569cc _ZN13CGAccessorMapD1Ev=0x09355f68 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZTV18CGSoarTerrainProxy=0x09a147b4 _ZTV16CGClientListener=0x0956e7e0 _ZdlPv=0x0807e414 _ZThn4_N18CGSoarTerrainProxy12processEventERK25CGAccessorMapNotification=0x093539b4 */
#include "CGSoarTerrainProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceProcessMapEvent __asm__("d_09d8addc");
struct FloatLimits
{
    char m_values[40];
    float m_minimum;
    char m_gap[12];
    float m_maximum;
};

extern "C" const FloatLimits _Flt;
extern const char s_CGSoarTerrainProxy_cpp[] __asm__("s_09a148ec");

CGSoarAccessor *CGSoarTerrainProxy::takeAccessor()
{
    if (!m_client) {
        hbAssertFailed(204, s_CGSoarTerrainProxy_cpp);
        return 0;
    }
    CGSoarResult &result = m_client->m_result;
    const int state = result.m_state;
    CGSoarHydraAccessor *accessor = result.m_accessor;
    result.m_accessor = 0;
    result.m_state = 1;
    CGSoarAccessor *soar = 0;
    if ((state == 2) & (accessor != 0))
        soar = accessor->soar();
    if (soar)
        return soar;
    return 0;
}

void CGSoarTerrainProxy::requestNext()
{
    m_mutex.lock();
    if (!m_layer || !m_client) {
        hbAssertFailed(232, s_CGSoarTerrainProxy_cpp);
    } else {
        unsigned long long container;
        if (m_accessors.getAccessorToLoad(container))
            m_client->requestContainer(this, m_layer->getId(), container);
    }
    m_mutex.unlock();
}

void CGSoarTerrainProxy::processEvent(const CGAccessorMapNotification &event)
{
    CHBTrace trace(&traceProcessMapEvent);
    const CGAccessorMapMessage &message = event.m_message;
    if (m_client && message.getMap() == &m_accessors) {
        switch (message.m_type) {
        case 0:
            requestNext();
            break;
        case 1:
            m_client->releaseContainer(message.m_accessor);
            break;
        }
    }
}

CGSoarTerrainProxy::~CGSoarTerrainProxy()
{
    disconnect();
    m_client = 0;
    m_mutex.lock();
    m_layer = 0;
    m_mutex.unlock();
}

inline CGSoarLayer *CGSoarTerrainProxy::findLayer() const
{
    if (m_client) {
        const CGLayerDescriptions &layers = m_client->m_layers;
        if (layers.size() != 0) {
            for (int i = 0; i < layers.size(); i++) {
                CGSoarLayer *layer = layers[i]->soar();
                if (layer) {
                    if (!layer->m_columns)
                        hbAssertFailed(411, s_CGSoarTerrainProxy_cpp);
                    return layer;
                }
            }
        }
    }
    return 0;
}

CGSoarTerrainProxy::CGSoarTerrainProxy(CGSoarClient *client) : m_client(client), m_mutex(1, 0)
{
    connect();
    if (!m_client)
        hbAssertFailed(49, s_CGSoarTerrainProxy_cpp);
    else
        m_client->addListener(0xc0000000, this);
    m_mutex.lock();
    m_layer = findLayer();
    m_mutex.unlock();
    m_minimum = _Flt.m_maximum;
    m_maximum = _Flt.m_minimum;
}
