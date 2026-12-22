/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct STrafficEvent {
    short m_id;
    char m_event[58];
};

class CTrafficEventList {
public:
    STrafficEvent *find(int id) __asm__("FUN_08d566a4");

private:
    unsigned char m_count;
    STrafficEvent m_events[1] __attribute__((aligned(4)));
};

STrafficEvent *CTrafficEventList::find(int id)
{
    STrafficEvent *event = 0;
    short i = m_count;
    while (--i >= 0 && (unsigned char)m_events[i].m_id != (unsigned char)id)
        ;
    if (i >= 0)
        event = &m_events[i];
    return event;
}
