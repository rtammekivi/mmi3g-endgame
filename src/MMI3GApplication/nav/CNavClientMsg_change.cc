/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGrmCommunication.h"
#include "CHRISegmentId.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
int writeInt(char *buffer, int size, int *length, int value) __asm__("FUN_08e9d578");
int writeByte(char *buffer, int size, int *length, int value) __asm__("FUN_08e9d398");
int writeShort(char *buffer, int size, int *length, int value) __asm__("FUN_08e9d3fc");

struct SSegmentChange {
    enum { eBufferSize = 1024 };

    int m_orderNumber;
    int m_orderType;
    int m_result;
    SGrmSender m_sender;
    SPackedSegmentId m_id;
    int m_changes;
    int m_length;
    char m_data[eBufferSize];
};

class CNavClientMsg {
public:
    enum { SegmentChanged = 113 };

    void sendChange(const SPackedSegmentId &id, int changes, int distance, int expansion) __asm__("FUN_08208e4c");

private:
    void getSender(SGrmSender *sender) __asm__("FUN_08208704");
};

void CNavClientMsg::sendChange(const SPackedSegmentId &id, int changes, int distance, int expansion)
{
    SSegmentChange change;
    change.m_orderNumber = 0;
    change.m_orderType = SegmentChanged;
    change.m_result = 0;
    getSender(&change.m_sender);
    change.m_changes = changes;
    memcpy(&change.m_id, &id, sizeof(SPackedSegmentId));
    char *buffer = change.m_data;
    int length = 0;
    bool isCountWritten = false;
    if (writeInt(buffer, sizeof change.m_data, &length, 4))
        isCountWritten = true;
    bool isKindWritten = isCountWritten && writeByte(buffer, sizeof change.m_data, &length, 129);
    bool isIdWritten = isKindWritten;
    for (unsigned i = 0; i < 4; i++)
        isIdWritten = isIdWritten && writeInt(buffer, sizeof change.m_data, &length, id.m_part[i]);
    bool isChangesKindWritten = isIdWritten && writeByte(buffer, sizeof change.m_data, &length, 29);
    bool isChangesWritten = isChangesKindWritten && writeShort(buffer, sizeof change.m_data, &length, changes);
    bool isDistanceKindWritten = isChangesWritten && writeByte(buffer, sizeof change.m_data, &length, 144);
    bool isDistanceWritten = isDistanceKindWritten && writeInt(buffer, sizeof change.m_data, &length, distance);
    bool isExpansionKindWritten = isDistanceWritten && writeByte(buffer, sizeof change.m_data, &length, 25);
    isExpansionKindWritten = isExpansionKindWritten && writeInt(buffer, sizeof change.m_data, &length, expansion);
    change.m_length = length;
    CGrmCommunication::sendToQueue((const SGrmResult *)&change);
}
