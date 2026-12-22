/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSpdPosition {
    char m_0[24];
    short m_heading;
    char m_1a[34];
    int m_nextWay;
    char m_40[76];
    int m_way;
};
struct CSpdSender {
    int m_count;
    char m_4[520];
    int m_way;
    int m_nextWay;
    short m_heading;
};

void startWay(CSpdSender *self, short heading, int way, int nextWay, int mode) __asm__("FUN_082c182c");
void addHeading(CSpdSender *self, short heading) __asm__("FUN_082c1858");
void sendData(CSpdSender *self) __asm__("FUN_082c18ac");

void updateWay(CSpdSender *self, const SSpdPosition *position, int mode) __asm__("FUN_082c1968");

void updateWay(CSpdSender *self, const SSpdPosition *position, int mode)
{
    int way = position->m_way;
    int nextWay = position->m_nextWay;
    if (way != self->m_way || nextWay != self->m_nextWay || position->m_heading != self->m_heading) {
        self->m_way = way;
        self->m_nextWay = nextWay;
        self->m_heading = position->m_heading;
        startWay(self, position->m_heading, way & ~0x8001, nextWay & ~0x8001, mode);
    } else if (self->m_count) {
        return;
    }
    addHeading(self, position->m_heading);
    self->m_count++;
    sendData(self);
}
