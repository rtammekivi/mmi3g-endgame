/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc */

void *memset(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");
void navTrace(void *trace, const char *format, ...) __asm__("FUN_08e832b0");

extern char gpsMostErrorTrace[] __asm__("d_09d6fc18");
extern char gpsMostTrace[] __asm__("d_09d6fc28");
extern const char s_099258b0[];
extern const char s_099258e4[];

struct SGpsMessage {
    enum { RearGearChanged = 811 };

    int m_type;
    int m_id;
    int m_size;
    int m_movement;
    int m_gear;
    int m_data[19];
};

class CGpsRingQueue {
public:
    static CGpsRingQueue *instance() __asm__("FUN_081fcb04");
    int readerCount() __asm__("FUN_08ea1d10");
    int put(const SGpsMessage *message, unsigned size, int flags) __asm__("FUN_08ea1938");
};

class CCISSotGpsMost {
public:
    void changeRearGear(int gear, int movement) __asm__("FUN_08f3c2bc");
};

void CCISSotGpsMost::changeRearGear(int gear, int movement)
{
    CGpsRingQueue *queue = CGpsRingQueue::instance();
    if (queue && queue->readerCount() > 0) {
        SGpsMessage message;
        memset(&message, 0, sizeof message);
        message.m_type = 0;
        message.m_id = SGpsMessage::RearGearChanged;
        message.m_size = 0;
        message.m_gear = gear;
        message.m_movement = movement;
        if (queue->put(&message, sizeof message, 0))
            navTrace(gpsMostErrorTrace, s_099258b0);
        navTrace(gpsMostTrace, s_099258e4, gear, movement);
    }
}
