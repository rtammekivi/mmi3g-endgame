/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CGcfMessageD1Ev=0x08f71128 _ZN11CGcfApiBaseC2EP8CGScpApiRK9CHBStringi=0x08f72544 _ZN11CGcfApiBaseD2Ev=0x08f723e4 _ZN11CGcfApiBase12processEventERK8CSGEvent=0x08f73908 _ZN11CGcfApiBase14onApiConnectedEv=0x08f71b70 slogf=0x0804b660 */
#include "CHBString.h"
#include "CGcfApiBase.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" int slogf(int opcode, int severity, const char *fmt, ...);
void *getProxySPHSound(const char *name) __asm__("FUN_091ace38");
void sphSoundSetVolume(void *proxy, const int *conn, short level) __asm__("FUN_091acf54");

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
    void sendVolume(int volume);
};

static CSGAvrcpVolumeApi *avrcpVolumeApi;
static char *avrcpOwner;
static const short *avrcpRange;
static void *avrcpProxy;
static int avrcpPhoneLevel;
static int avrcpPhoneVolume;
static int avrcpCarVolume;

void avrcpVolumeLink(CGScpApi *link);
void avrcpVolumeOwner(char *owner, const short *range);
void avrcpVolumeCar(int conn, int level);

CSGAvrcpVolumeApi::CSGAvrcpVolumeApi(CGScpApi *link) : CGcfApiBase(link, CHBString("BSS_AVRCP_"), 0)
{
}

void CSGAvrcpVolumeApi::registerEvents(CHBList<CHBString> events)
{
}

void CSGAvrcpVolumeApi::onApiConnected()
{
    add(CHBString("BSS_AVRCP_ABSOLUTE_VOLUME"), CSGAvrcpVolumeHandler(this));
    CGcfMessage *msg = createCall("RegisterAbsoluteVolume");
    if (msg != 0) {
        if (msg->setString("destination", m_client->destination()))
            slogf(10000, 2, "avrcp register rc=%d state=%d", m_client->send(msg->gcf(), 0), m_state);
        delete msg;
    }
    if (avrcpCarVolume != 0)
        sendVolume(avrcpCarVolume - 1);
}

void CSGAvrcpVolumeApi::sendVolume(int volume)
{
    slogf(10000, 2, "avrcp send volume=%d state=%d", volume, m_state);
    if (m_state != 2)
        return;
    CGcfMessage *msg = createCall("SetAbsoluteVolume");
    slogf(10000, 2, "avrcp send msg=%p", msg);
    if (msg != 0) {
        if (msg->setInt("volume", volume))
            slogf(10000, 2, "avrcp send rc=%d", m_client->send(msg->gcf(), 0));
        delete msg;
    }
}

void CSGAvrcpVolumeApi::phoneVolume(int volume)
{
    if (avrcpOwner == 0 || avrcpRange == 0 || volume < 0 || volume > 127)
        return;
    int conn = *(int *)(avrcpOwner + 0x3b8);
    int min = avrcpRange[0];
    int range = avrcpRange[1] - min;
    if (conn == 0 || range <= 0)
        return;
    if (avrcpProxy == 0)
        avrcpProxy = getProxySPHSound("AudioManagementPresCtrl");
    if (avrcpProxy == 0)
        return;
    int level = min + (volume * range + 63) / 127;
    avrcpPhoneVolume = volume;
    avrcpPhoneLevel = level + 1;
    slogf(10000, 2, "avrcp phone volume=%d conn=%d level=%d", volume, conn, level);
    sphSoundSetVolume(avrcpProxy, &conn, level);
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

void avrcpVolumeLink(CGScpApi *link)
{
    if (avrcpVolumeApi == 0 && strcmp(link->name(), "BluetoothMOCCADevice") == 0)
        avrcpVolumeApi = new CSGAvrcpVolumeApi(link);
    slogf(10000, 2, "avrcp link %s api=%p", link->name(), avrcpVolumeApi);
}

void avrcpVolumeOwner(char *owner, const short *range)
{
    avrcpOwner = owner;
    avrcpRange = range;
}

void avrcpVolumeCar(int conn, int level)
{
    slogf(10000, 2, "avrcp car conn=%d level=%d ent=%d range=%d..%d api=%p", conn, level,
          avrcpOwner != 0 ? *(int *)(avrcpOwner + 0x3b8) : -1, avrcpRange != 0 ? avrcpRange[0] : -1,
          avrcpRange != 0 ? avrcpRange[1] : -1, avrcpVolumeApi);
    if (avrcpOwner == 0 || avrcpRange == 0 || conn != *(int *)(avrcpOwner + 0x3b8))
        return;
    int min = avrcpRange[0];
    int range = avrcpRange[1] - min;
    if (range <= 0)
        return;
    int volume;
    if (level + 1 == avrcpPhoneLevel)
        volume = avrcpPhoneVolume;
    else {
        volume = ((level - min) * 127 + range / 2) / range;
        if (volume < 0)
            volume = 0;
        else if (volume > 127)
            volume = 127;
        avrcpPhoneLevel = 0;
    }
    avrcpCarVolume = volume + 1;
    if (avrcpVolumeApi != 0)
        avrcpVolumeApi->sendVolume(volume);
}
