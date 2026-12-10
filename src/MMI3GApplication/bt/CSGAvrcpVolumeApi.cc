/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CGcfMessageD1Ev=0x08f71128 _ZN11CGcfApiBaseC2EP8CGScpApiRK9CHBStringi=0x08f72544 _ZN11CGcfApiBaseD2Ev=0x08f723e4 _ZN11CGcfApiBase12processEventERK8CSGEvent=0x08f73908 _ZN11CGcfApiBase14onApiConnectedEv=0x08f71b70 _ZN8CGScpApiC1ERK9CHBStringS2_S2_i=0x08f70834 */
#include "CHBString.h"
#include "CGcfApiBase.h"

void *getProxySPHSound(const char *name) __asm__("FUN_091ace38");
void sphSoundSetVolume(void *proxy, const int *conn, short level) __asm__("FUN_091acf54");
const char *scpConnectionType() __asm__("FUN_0897a7d8");
int scpPriority() __asm__("FUN_0897a7ec");

class CSGAvrcpVolumeApi;

class CSGAvrcpVolumeHandler : public CGcfEventHandler {
public:
    CSGAvrcpVolumeHandler(CSGAvrcpVolumeApi *api) : m_api(api) {}
    virtual void handle(CGcfMessage *msg);
    virtual CGcfEventHandler *clone() const;

    CSGAvrcpVolumeApi *m_api;
};

class CSGAvrcpVolumeApi : public CGcfApiBase {
public:
    CSGAvrcpVolumeApi(CGScpApi *link);
    virtual void registerEvents(CHBList<CHBString> events);
    virtual void onApiConnected();
    void phoneVolume(int volume);
    void carVolume(int conn, int level, int min, int max);

private:
    void sendVolume(int volume);

    void *m_proxy;
    int m_conn;
    int m_min;
    int m_max;
    int m_phoneLevel;
    int m_phoneVolume;
    int m_carVolume;
};

static CSGAvrcpVolumeApi *avrcpVolumeApi;

void avrcpVolumeCar(char *owner, int conn, int level, int min, int max);

CSGAvrcpVolumeApi::CSGAvrcpVolumeApi(CGScpApi *link)
    : CGcfApiBase(link, CHBString("BSS_AVRCP_"), 1), m_conn(0), m_min(0), m_max(0), m_phoneLevel(-1),
      m_phoneVolume(-1), m_carVolume(-1)
{
    m_proxy = getProxySPHSound("AudioManagementPresCtrl");
    add(CHBString("BSS_AVRCP_ABSOLUTE_VOLUME"), CSGAvrcpVolumeHandler(this));
}

void CSGAvrcpVolumeApi::registerEvents(CHBList<CHBString> events)
{
}

void CSGAvrcpVolumeApi::onApiConnected()
{
    CGcfMessage *msg = createCall("RegisterAbsoluteVolume");
    if (msg != 0) {
        if (msg->setString("destination", m_client->destination()))
            m_client->send(msg->gcf(), 0);
        delete msg;
    }
    if (m_carVolume >= 0)
        sendVolume(m_carVolume);
}

void CSGAvrcpVolumeApi::sendVolume(int volume)
{
    if (m_state != 2)
        return;
    CGcfMessage *msg = createCall("SetAbsoluteVolume");
    if (msg != 0) {
        if (msg->setInt("volume", volume))
            m_client->send(msg->gcf(), 0);
        delete msg;
    }
}

void CSGAvrcpVolumeApi::phoneVolume(int volume)
{
    int range = m_max - m_min;
    if (range <= 0 || m_conn == 0 || m_proxy == 0 || volume < 0 || volume > 127)
        return;
    m_phoneVolume = volume;
    m_phoneLevel = m_min + (volume * range + 63) / 127;
    sphSoundSetVolume(m_proxy, &m_conn, m_phoneLevel);
}

void CSGAvrcpVolumeApi::carVolume(int conn, int level, int min, int max)
{
    m_conn = conn;
    m_min = min;
    m_max = max;
    int range = max - min;
    if (range <= 0)
        return;
    int volume;
    if (level == m_phoneLevel)
        volume = m_phoneVolume;
    else {
        volume = ((level - min) * 127 + range / 2) / range;
        if (volume < 0)
            volume = 0;
        else if (volume > 127)
            volume = 127;
        m_phoneLevel = -1;
    }
    m_carVolume = volume;
    sendVolume(volume);
}

void CSGAvrcpVolumeHandler::handle(CGcfMessage *msg)
{
    int volume;
    if (msg->getInt("volume", &volume))
        m_api->phoneVolume(volume);
}

CGcfEventHandler *CSGAvrcpVolumeHandler::clone() const
{
    return new CSGAvrcpVolumeHandler(m_api);
}

void avrcpVolumeCar(char *owner, int conn, int level, int min, int max)
{
    if (conn != *(int *)(owner + 0x3b8))
        return;
    if (avrcpVolumeApi == 0) {
        CGScpApi *link = new CGScpApi(CHBString("ReaderThreadAvrcpVolume"), CHBString("Avrcp"),
                                      CHBString(scpConnectionType()), scpPriority());
        avrcpVolumeApi = new CSGAvrcpVolumeApi(link);
    }
    avrcpVolumeApi->carVolume(conn, level, min, max);
}
