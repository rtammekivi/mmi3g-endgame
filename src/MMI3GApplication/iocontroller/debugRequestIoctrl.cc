/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _Znwj=0x0807e738 _ZN16CDebugStringListC1Ev=0x0807dd08 _ZN16CDebugStringListD1Ev=0x0807d524 _ZN33CIOControllerNotificationConsumerC1Ev=0x088d4954 */
#include "CIOControllerPresCtrl.h"

void *operator new(unsigned size) throw();

class CDebugStringList {
public:
    CDebugStringList();
    ~CDebugStringList();
    const char *data() __asm__("FUN_0807d964");

    int m_0[4];
    unsigned m_size;
    int m_14;
};

struct SDebugCommand;
struct SDebugArgument;

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");
void readArgument(const SDebugCommand *command, const SDebugArgument *argument, CDebugStringList *value)
    __asm__("FUN_0807c0dc");

extern const SDebugCommand commandRequestIoctrl __asm__("d_09d01910");
extern const SDebugArgument argumentDomain __asm__("d_09d01900");
extern const SDebugArgument argumentOpType __asm__("d_09d018f0");
extern const SDebugArgument argumentId __asm__("d_09d018e0");
extern const SDebugArgument argumentData __asm__("d_09d018d0");
extern const char brokerName[] __asm__("s_096a5c54");
extern CIOControllerNotificationConsumer *consumer __asm__("d_09a502bc");
extern CIOControllerBroker *broker __asm__("d_09a502c0");

int debugRequestIoctrl() __asm__("FUN_088d5088");

static inline CSPHIOControllerClient *consumerClient()
{
    if (!consumer)
        return 0;
    return consumer;
}

static inline int connect()
{
    if (consumer == 0)
        consumer = new CIOControllerNotificationConsumer;
    if (broker == 0)
        broker = CIOControllerBroker::attach(brokerName);
    return broker != 0 && consumer != 0;
}

int debugRequestIoctrl()
{
    int domain = 0;
    int opType = 0;
    int id = 0;
    CDebugStringList text;
    readArgument(&commandRequestIoctrl, &argumentDomain, &domain);
    readArgument(&commandRequestIoctrl, &argumentOpType, &opType);
    readArgument(&commandRequestIoctrl, &argumentId, &id);
    readArgument(&commandRequestIoctrl, &argumentData, &text);
    CPersistenceData data;
    const char *bytes = text.data();
    for (unsigned char i = 0; i < text.m_size; i++)
        data.append(char(bytes[i]));
    if (connect()) {
        CIOControllerBroker *const &current = broker;
        current->request(0x80000000, consumerClient());
        broker->requestIoctrl(domain, opType, id, data);
    }
    return 0;
}
