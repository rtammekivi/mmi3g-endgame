/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN14SotLogTelegramC1EPKc=0x08e94d20 _ZN14SotLogTelegramD1Ev=0x08e94d88 */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

class SotLogTelegram {
public:
    explicit SotLogTelegram(const char *format);
    ~SotLogTelegram();
    void add(int value) __asm__("FUN_08f428a4");

private:
    int m_0[42];
};

class SotLogListener {
public:
    int send(const SotLogTelegram *telegram) __asm__("FUN_08f339e8");
};

SotLogListener *logListener(SotNavigation *navigation) __asm__("FUN_08f42890");

struct SPositionAttributes {
    int m_roadKind;
    int m_access;
    int m_lanes;
    int m_surface;
    int m_tunnel;
    int m_matching;
    int m_velocityCount;
    int m_hasVelocity;
    int m_velocity;
    int m_36[12];
};

struct SAttributesMessage {
    int m_type;
    int m_id;
    int m_size;
    SPositionAttributes m_attributes;
};

struct SSegmentLink {
    int m_id;
    int m_4[4];
    unsigned int m_20 : 27;
    unsigned int m_isTunnel : 1;
    unsigned int m_48 : 4;
    int m_24[8];
};

struct SSegmentInfo {
    int m_id;
    int m_4[3];
    unsigned int m_flags;
    unsigned int m_20 : 12;
    unsigned int m_isPaved : 1;
    unsigned int m_33 : 19;
    int m_24[8];
};

struct SSegmentLinks {
    int m_0[3];
    SSegmentInfo m_info;
    short m_count;
    SSegmentLink m_links[12];
};

struct SSegmentRecord {
    SSegmentRecord() { clear(); }
    void clear() __asm__("FUN_08edb8fc");

    int m_id;
    int m_4[60];
};

extern const char s_velocityQueueFull[] __asm__("s_09928684");
extern const char s_velocity[] __asm__("s_099286b8");

int isMostMessageEnabled(int message) __asm__("FUN_08f42864");
int readSegmentLinks(int segment, char isReverse, SSegmentLinks *links) __asm__("FUN_082700f0");
int readSegmentRecord(int segment, SSegmentRecord *record, int flags) __asm__("FUN_08edce28");
unsigned int roadFlags(int segment) __asm__("FUN_08edb928");

void CCISSotGpsMost::sendRealVelocity()
{
    if (!isMostMessageEnabled(8))
        return;
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (!queue || queue->readerCount() <= 0)
        return;
    SAttributesMessage message;
    memset(&message, 0, sizeof message);
    message.m_type = 0;
    message.m_id = SGpsMessage::Attributes;
    message.m_size = 0;
    message.m_attributes.m_hasVelocity = 1;
    message.m_attributes.m_velocity = m_velocity;
    message.m_attributes.m_velocityCount = 1;
    if (queue->put((SGpsMessage *)&message, sizeof message, 0))
        sotTrace(&sotWarning, s_velocityQueueFull);
    if (m_isLogging) {
        SotLogTelegram telegram(s_velocity);
        telegram.add(m_velocity);
        logListener(navigation())->send(&telegram);
    }
}
