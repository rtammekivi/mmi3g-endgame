/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "rgTrace.h"

struct SGraRing {
    int m_0[3];
    int m_readPosition;
    int m_writePosition;
};

struct SGraDeviceOrder {
    int m_device;
    int m_request;
    int m_size;
    int m_low;
    int m_high;
};

struct SGraCallback {
    int m_data[5];
};

struct SGraZoomOrder {
    int m_device;
    int m_request;
    int m_level;
    int m_kind;
    int m_x;
    int m_top;
    int m_left;
    int m_bottom;
    int m_right;
    int m_height;
    int m_width;
    int m_splitHeight;
    int m_splitWidth;
};

struct SGraOrderMessage {
    int m_sender;
    int m_type;
    union {
        SGraDeviceOrder m_order;
        SGraZoomOrder m_zoom;
        SGraCallback m_callback;
        char m_data[1992];
    };
};

struct SGraOrder {
    int m_twid;
    int m_size;
    short m_request;
    char m_kind;
};

struct SGraZoomReply {
    int m_device;
    short m_request;
    char m_level;
    char m_kind;
    int m_x;
    int m_y;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    int m_width;
    int m_height;
    int m_splitHeight;
    short m_isSplit;
};

enum {
    MsgCallback = 3599,
    MsgNone = 3606,
    MsgZoom = 3608,
    MsgZoomEnd = 3700,
    MsgArms = 3702,
    MsgSplitArms = 3704
};

extern STraceChannel graError __asm__("d_09d66a08");
extern STraceChannel graFatal __asm__("d_09d66a18");
extern STraceChannel graInfo __asm__("d_09d669e8");
extern const char s_callback[] __asm__("s_09924378");
extern const char s_zoomDevice[] __asm__("s_0992439c");
extern const char s_armsDevice[] __asm__("s_099243b0");
extern const char s_unknownOrder[] __asm__("s_099243c8");
extern const char s_getFailed[] __asm__("s_099243e4");
extern SGraOrderMessage lastMessage __asm__("d_09d6950c");
extern SGraCallback lastCallback __asm__("d_09d694f0");
extern int lastDevice __asm__("d_09d694ec");
extern SGraOrder lastOrder __asm__("d_09d69cdc");

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
SGraRing *orderRing() __asm__("FUN_081fcae8");
int ac_ringsp_get(SGraRing *ring, void *data, int size, int *received, int mode) __asm__("FUN_08ea1b64");
SGraOrder *readOrder(SGraZoomReply *reply, unsigned int *size, short *device) __asm__("FUN_08f32260");

SGraOrder *readOrder(SGraZoomReply *reply, unsigned int *size, short *device)
{
    int received;
    SGraRing *ring = orderRing();
    unsigned int space = *size;
    *size = 0;
    if (ring && ring->m_readPosition != ring->m_writePosition) {
        switch (ac_ringsp_get(ring, &lastMessage, 2000, &received, 0)) {
        case 0: {
            SGraOrderMessage *message = &lastMessage;
            switch (message->m_type) {
            case MsgCallback:
                memcpy(&lastCallback, &message->m_callback, sizeof(lastCallback));
                rgTrace(&graInfo, s_callback, lastCallback.m_data[1], lastCallback.m_data[2], lastCallback.m_data[0]);
                break;
            case MsgNone:
                break;
            case MsgZoom:
                *device = message->m_order.m_device;
                if (lastDevice != message->m_order.m_device) {
                    lastDevice = message->m_order.m_device;
                    rgTrace(&graInfo, s_zoomDevice, message->m_order.m_device);
                }
                lastOrder.m_kind = 121;
                lastOrder.m_request = message->m_order.m_request;
                lastOrder.m_size = message->m_order.m_size;
                lastOrder.m_twid = message->m_order.m_low | message->m_order.m_high << 16;
                return &lastOrder;
            case 3610:
                *device = message->m_order.m_device;
                if (lastDevice != message->m_order.m_device) {
                    lastDevice = message->m_order.m_device;
                    rgTrace(&graInfo, s_zoomDevice, message->m_order.m_device);
                }
                lastOrder.m_kind = 122;
                lastOrder.m_request = message->m_order.m_request;
                lastOrder.m_size = message->m_order.m_size;
                lastOrder.m_twid = message->m_order.m_low | message->m_order.m_high << 16;
                return &lastOrder;
            case MsgArms:
            case MsgSplitArms: {
                const SGraZoomOrder *zoom = &message->m_zoom;
                *device = zoom->m_device;
                if (lastDevice != zoom->m_device) {
                    lastDevice = zoom->m_device;
                    rgTrace(&graInfo, s_armsDevice, zoom->m_device);
                }
                lastOrder.m_kind = 123;
                lastOrder.m_request = message->m_zoom.m_request;
                lastOrder.m_size = space > 47 ? 48 : 0;
                lastOrder.m_twid = 0;
                if (lastOrder.m_size) {
                    reply->m_device = (unsigned short)*device;
                    reply->m_request = lastOrder.m_request;
                    reply->m_level = message->m_zoom.m_level;
                    reply->m_kind = zoom->m_kind;
                    reply->m_x = zoom->m_x;
                    reply->m_y = zoom->m_left;
                    reply->m_left = zoom->m_top;
                    reply->m_top = zoom->m_right;
                    reply->m_right = zoom->m_bottom;
                    reply->m_bottom = zoom->m_width;
                    reply->m_width = zoom->m_height;
                    reply->m_height = zoom->m_splitWidth;
                    reply->m_splitHeight = zoom->m_splitHeight;
                    reply->m_isSplit = message->m_type == MsgSplitArms;
                }
                return &lastOrder;
            }
            default:
                rgTrace(&graError, s_unknownOrder, message->m_type);
                break;
            }
            break;
        }
        default:
            rgTrace(&graFatal, s_getFailed);
            break;
        }
    }
    return 0;
}
