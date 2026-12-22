/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CGHydraScope.h"

struct SGTrailMessageHeader {
    short m_type;
    short m_first;
    short m_second;
    short m_third;
};

struct SGTrailMessage {
    int m_size;
};

void trailRespond(const SGTrailMessage *message, int size, int count, const SGTrailMessageHeader *header)
    __asm__("FUN_08c9e188");

class CGTrailController {
public:
    void handleMessage(int id, const SGTrailMessage *message) __asm__("FUN_08ca49b0");
};

void CGTrailController::handleMessage(int id, const SGTrailMessage *message)
{
    CGHydraScope scope;
    CGHydraScope headerScope;
    short unused = 0;
    if (id == 0x0d000000) {
        SGTrailMessageHeader header;
        header.m_type = 8;
        header.m_first = unused;
        header.m_second = unused;
        header.m_third = unused;
        trailRespond(message, message->m_size, 1, &header);
    }
}
