/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
struct SSpdDistance {
    int m_0[3];
};
struct SSpdTime {
    int m_0[12];
};
struct SSpdDirection {
    int m_0;
    int m_4;
};
struct SSpdChanges {
    int m_isDistance : 1;
    int m_isBase : 1;
    int m_isDirection : 1;
    int m_isTime : 1;
    int m_isStamp : 1;
};
struct SSpdNear {
    int m_0;
    int m_kind;
    int m_8;
    union {
        SSpdDistance m_distance;
        char m_data[268];
    };
};
struct SSpdFar {
    int m_0;
    int m_kind;
    int m_8;
    union {
        SSpdDistance m_distance;
        SSpdTime m_time;
        SSpdDirection m_direction;
        char m_data[284];
    };
};
struct CSpdPort {
    int m_0[5];
    int m_isOpen;
};

extern unsigned int s_changes __asm__("d_09cc6cfc");
extern SSpdDistance s_distance __asm__("d_09cc6d50");
extern SSpdDistance s_baseDistance __asm__("d_09cc6d44");
extern SSpdTime s_time __asm__("d_09cc6d0c");
extern SSpdDirection s_direction __asm__("d_09cc6d3c");
extern SSpdDistance s_stamp __asm__("d_09cc6d00");
extern int s_infoTrace[] __asm__("d_09a32f08");
extern int s_dataTrace[] __asm__("d_09a32f18");

extern const char sLd[] __asm__("s_094672e8");
extern const char s[] __asm__("s_094672f0");
extern const char dist2nwp[] __asm__("s_094672f4");
extern const char dist2base[] __asm__("s_09467300");
extern const char time2wp[] __asm__("s_0946730c");
extern const char dir2wp[] __asm__("s_09467314");
extern const char timestamp[] __asm__("s_0946731c");

CSpdPort *nearPort() __asm__("FUN_081fcbc8");
CSpdPort *farPort() __asm__("FUN_081fca24");
int rgTraceEnabled(void *context) __asm__("FUN_08e8319c");
void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int putMessage(CSpdPort *port, const void *message, unsigned int size, int flags) __asm__("FUN_08ea1938");
int sendFar(CSpdPort *port, const SSpdFar *message, const char *name) __asm__("FUN_082c11d8");

int sendGuidance() __asm__("FUN_082c14d8");

int sendGuidance()
{
    int result = 0;
    CSpdPort *port = nearPort();
    if (port && port->m_isOpen) {
        SSpdNear message;
        message.m_0 = 0;
        message.m_8 = 0;
        if (s_changes & 1) {
            message.m_kind = 217;
            message.m_distance = s_distance;
            if (rgTraceEnabled(s_infoTrace))
                rgTrace(s_dataTrace, sLd, dist2nwp, s_distance.m_0[0]);
            else
                rgTrace(s_infoTrace, s, dist2nwp);
            result = (short)putMessage(port, &message, 280, 0);
            if (result >= 0)
                s_changes &= ~1;
        }
    }
    port = farPort();
    if (port && port->m_isOpen) {
        SSpdFar message;
        message.m_0 = 0;
        message.m_8 = 0;
        if (((s_changes >> 1) & 1) & (result >= 0)) {
            message.m_kind = 4015;
            message.m_distance = s_baseDistance;
            result = sendFar(port, &message, dist2base);
            if (result >= 0)
                s_changes &= ~2;
        }
        if (((s_changes >> 3) & 1) & (result >= 0)) {
            message.m_kind = 4025;
            message.m_time = s_time;
            result = sendFar(port, &message, time2wp);
            if (result >= 0)
                s_changes &= ~8;
        }
        if (((s_changes >> 2) & 1) & (result >= 0)) {
            message.m_kind = 4017;
            message.m_direction = s_direction;
            result = sendFar(port, &message, dir2wp);
            if (result >= 0)
                s_changes &= ~4;
        }
        if (((s_changes >> 4) & 1) & (result >= 0)) {
            message.m_kind = 4040;
            message.m_distance = s_stamp;
            if (sendFar(port, &message, timestamp) >= 0)
                s_changes &= ~16;
        }
    }
    return 0;
}
