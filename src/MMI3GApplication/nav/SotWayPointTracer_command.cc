/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14SotMostCommandC1EP17SotWayPointTracer=0x08f39438 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern "C" char *strncpy(char *target, const char *source, unsigned int size);

extern const char s_readFailed[] __asm__("s_099265f4");
extern const char s_wrongSize[] __asm__("s_0992662c");
extern const char s_unknownOrder[] __asm__("s_0992667c");
extern const char s_notServed[] __asm__("s_099266b8");
extern const char s_orderFailed[] __asm__("s_099266e4");
extern const char s_orderCount[] __asm__("s_09926724");
extern const char s_order[] __asm__("s_09926754");
extern const char s_noReader[] __asm__("s_09926778");
extern const char s_ringFull[] __asm__("s_099267bc");

struct SotOrder {
    enum {
        GetData = 4000,
        CreateWayPoint = 4002,
        CleanData = 4004,
        GetSelected = 4006,
        SetMode = 4034,
        GetUtilization = 4036,
        CleanAttributes = 4042,
        SetActive = 4100,
        Save = 4102
    };

    int m_sender;
    int m_type;
    int m_size;
    union {
        int m_values[298];
        SotGetRequest m_get;
        SotDataRequest m_getData;
        SotCleanDataRequest m_cleanData;
        SotCleanAttributesRequest m_cleanAttributes;
        SotModeRequest m_mode;
        SotUtilizationRequest m_utilization;
        SotSaveRequest m_save;
    } m_data;
};

struct SotError {
    int m_code;
    int m_type;
    char m_text[256];
};

struct SotReply {
    int m_receiver;
    int m_type;
    int m_size;
    union {
        int m_value;
        SotWayPointRecord m_record;
        SotGetReply m_get;
        SotUtilization m_utilization;
        SotError m_error;
        int m_writer[4];
    } m_data;
};

class SotOrderRing {
public:
    static SotOrderRing *orders() __asm__("FUN_081fca5c");
    static SotOrderRing *replies() __asm__("FUN_081fca40");
    int isEmpty() const { return m_readIndex == m_writeIndex; }
    int get(void *data, int size, int *received, int mode) __asm__("FUN_08ea1b64");
    int readerCount() __asm__("FUN_08ea1d10");
    int put(const void *data, int size, int mode) __asm__("FUN_08ea1938");

private:
    int m_0[3];
    int m_readIndex;
    int m_writeIndex;
};

void SotWayPointTracer::getRange(int *first, int *last)
{
    SotOrder order;
    SotReply reply;
    int result = 0;
    int count = -1;
    SotMostCommand command(this);
    SotOrderRing *ring = SotOrderRing::orders();
    if (!ring || ring->isEmpty())
        return;
    int size;
    if (ring->get(&order, sizeof(order), &size, 0)) {
        sotTrace(&sotWarning, s_readFailed);
        return;
    }
    if (size != sizeof(order)) {
        sotTrace(&sotWarning, s_wrongSize, size, sizeof(order));
        return;
    }
    memset(&reply, 0, sizeof(reply));
    reply.m_receiver = order.m_sender;
    switch (order.m_type) {
    case SotOrder::GetData:
        reply.m_type = SotOrder::GetData + 1;
        result = command.getData(&order.m_data.m_getData, &reply.m_data.m_get);
        count = reply.m_data.m_get.m_count;
        break;
    case SotOrder::GetSelected:
        reply.m_type = SotOrder::GetSelected + 1;
        result = command.get(&order.m_data.m_get, &reply.m_data.m_get);
        count = reply.m_data.m_get.m_count;
        break;
    case SotOrder::CreateWayPoint:
        reply.m_type = SotOrder::CreateWayPoint + 1;
        result = command.createWayPoint(&order.m_data, &reply.m_data.m_record);
        break;
    case SotOrder::CleanData:
        reply.m_type = SotOrder::CleanData + 1;
        result = command.cleanData(&order.m_data.m_cleanData, &reply.m_data.m_value);
        break;
    case SotOrder::GetUtilization:
        reply.m_type = SotOrder::GetUtilization + 1;
        result = command.getUtilization(&order.m_data.m_utilization, &reply.m_data.m_utilization);
        break;
    case SotOrder::SetMode:
        reply.m_type = SotOrder::SetMode + 1;
        result = command.setMode(&order.m_data.m_mode, &reply.m_data.m_value);
        break;
    case SotOrder::CleanAttributes:
        reply.m_type = SotOrder::CleanAttributes + 1;
        result = command.cleanAttributes(&order.m_data.m_cleanAttributes, &reply.m_data);
        break;
    case SotOrder::SetActive:
        reply.m_type = SotOrder::SetActive + 1;
        result = command.setActive(order.m_data.m_values, &reply.m_data.m_value);
        break;
    case SotOrder::Save:
        reply.m_type = SotOrder::Save + 1;
        result = command.save(&order.m_data.m_save, (SotFileWriter *)&reply.m_data);
        break;
    default:
        sotTrace(&sotWarning, s_unknownOrder, order.m_type);
        break;
    }
    if (!result) {
        reply.m_data.m_error.m_type = reply.m_type;
        reply.m_type = -1;
        reply.m_data.m_error.m_code = -2;
        strncpy(reply.m_data.m_error.m_text, s_notServed, sizeof(reply.m_data.m_error.m_text) - 1);
        sotTrace(&sotDebug, s_orderFailed, order.m_type);
    } else if (count != -1) {
        sotTrace(&sotDebug, s_orderCount, order.m_type, count);
    } else {
        sotTrace(&sotDebug, s_order, order.m_type);
    }
    ring = SotOrderRing::replies();
    if (!ring || ring->readerCount() <= 0) {
        sotTrace(&sotWarning, s_noReader, order.m_type, 355);
        return;
    }
    if (ring->put(&reply, sizeof(reply), 0))
        sotTrace(&sotWarning, s_ringFull, 362);
    if (result) {
        *first = command.isChanged();
        *last = command.removedCount();
    }
    if (order.m_type == SotOrder::SetActive)
        notify(3);
}
