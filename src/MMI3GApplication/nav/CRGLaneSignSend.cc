/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SMessage {
    char m_0[544];
};
struct CRGLaneSigns {
    int m_0;
    char m_lanes[200];
    int m_way;
    int m_from;
    int m_to;
    char m_wayKind[4];
    char m_signs[800];
    int m_number;
    unsigned short m_id;
};
struct SSignTelegram {
    int m_0;
    int m_kind;
    int m_8;
    char m_signs[2052];
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

void writeSigns(CRGLaneSigns *self, void *message) __asm__("FUN_082ed2fc");
int postTelegram(int *result, SSignTelegram *telegram) __asm__("FUN_082d1ed0");
void createMessage(SMessage *message) __asm__("FUN_082ba998");
void *laneEncoder() __asm__("FUN_082d1540");
unsigned short kindOf(const void *kind) __asm__("FUN_082ed292");
int putLanes(void *self, SMessage *message, int number, int way, int from, int to, unsigned short distance, const void *entries) __asm__("FUN_082d1868");
void *messagePort() __asm__("FUN_08f358f8");
int postMessage(void *port, SMessage *message, void *trace) __asm__("FUN_08f35964");

void sendSigns(CRGLaneSigns *self) __asm__("FUN_082ed40c");

void sendSigns(CRGLaneSigns *self)
{
    SSignTelegram telegram;
    telegram.m_kind = 267;
    telegram.m_0 = 0;
    telegram.m_8 = 0;
    writeSigns(self, telegram.m_signs);
    int result;
    postTelegram(&result, &telegram);
    SMessage message;
    createMessage(&message);
    if (!putLanes(laneEncoder(), &message, (short)self->m_id, self->m_way, self->m_from, self->m_to, kindOf(self->m_wayKind), self->m_signs))
        postMessage(messagePort(), &message, s_infoTrace);
}
