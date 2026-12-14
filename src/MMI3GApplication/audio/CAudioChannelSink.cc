/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6ACItemC1Ev=0x08384e78 _ZN6ACConnC1Ev=0x0838614e */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioChannel __asm__("d_09cd95c0");
extern const CHBTraceInfo traceAudioChannelReq __asm__("d_09cd959c");
extern const char msgChannelRelease[] __asm__("s_094e3040");
extern const char msgChannelClamped[] __asm__("s_094e3654");
extern const char msgChannelFour[] __asm__("s_094e3874");
extern const char msgChannelFourBad[] __asm__("s_094e3894");

struct ACSink {
    char pad[0xbc];
    int connection;
};

struct ACMixer;
struct ACTable;

struct ACCtx {
    int m_0;
    int m_4;
    ACMixer *mixer;
    ACSink **sinks;
    int m_16;
    ACTable *table;
};

void acMixerSet(ACMixer *m, int conn) __asm__("FUN_08382118");
void acMixerApply(ACMixer *m) __asm__("FUN_08382208");
int acClamp(ACTable *t, int source, int feature) __asm__("FUN_08378200");
int acRequest(ACCtx *self, int kind, int id) __asm__("FUN_08385290");

int acConnection(ACCtx *self, unsigned short id) __asm__("FUN_0838533c");
int acConnection(ACCtx *self, unsigned short id)
{
    if (id == 0)
        return -1;
    if (id > 12)
        return -1;
    return self->sinks[id]->connection;
}

void acRelease(ACCtx *self, int id) __asm__("FUN_08385364");
void acRelease(ACCtx *self, int id)
{
    CHBTrace trace(&traceAudioChannel);
    trace.warning(msgChannelRelease, id);
    ACMixer *m = self->mixer;
    if (m) {
        acMixerSet(m, acConnection(self, id));
        acMixerApply(self->mixer);
    }
}

void acClampChannel(ACCtx *self, unsigned short id) __asm__("FUN_08385e64");
void acClampChannel(ACCtx *self, unsigned short id)
{
    CHBTrace trace(&traceAudioChannel);
    if (acClamp(self->table, acConnection(self, id), 0))
        trace.info(msgChannelClamped);
}

void acRequestFour(ACCtx *self, int id) __asm__("FUN_08386348");
void acRequestFour(ACCtx *self, int id)
{
    CHBTrace trace(&traceAudioChannelReq);
    if (acRequest(self, 4, id))
        trace.info(msgChannelFour, id);
    else
        trace.error(msgChannelFourBad, id);
}

struct ACSlot {
    char m_0[2];
    char m_2;
    char m_3[7];
    char m_10;
    char m_11[29];
};

struct ACSlots {
    char pad[16];
    ACSlot *slots;
};

void acSlotRestore(ACSlots *self, unsigned i) __asm__("FUN_0838577c");
void acSlotRestore(ACSlots *self, unsigned i)
{
    if (i <= 8)
        self->slots[i].m_2 = self->slots[i].m_10;
}

struct ACItem {
    ACItem();
    short m_0;
    char m_2, m_3, m_4, m_5, m_6, m_7, m_8, m_9;
    char m_10;
    int m_12;
    int m_16;
    short m_20;
    int m_24;
    int m_28;
    short m_32;
    short m_34;
    int m_36;
};

ACItem::ACItem()
{
    m_10 = 0;
    m_12 = 0;
    m_16 = 0;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_32 = 0;
    m_34 = 0;
    m_36 = 0;
    m_0 = 0;
    m_2 = 0;
    m_3 = 0;
    m_4 = 0;
    m_5 = 0;
    m_6 = 0;
    m_7 = 0;
    m_8 = 0;
    m_9 = 0;
}

struct ACConn {
    ACConn();
    char pad[12];
    int m_12;
    int m_16;
    short m_20;
    int m_24;
    int m_28;
    short m_32;
    short m_34;
};

ACConn::ACConn() : m_12(0), m_16(0), m_20(0), m_24(0), m_28(0), m_32(0), m_34(0)
{
}

struct ACKey {
    char pad[12];
    int a;
    int b;
    unsigned short c;
};

bool acKeyDiffers(ACKey *const self, int a, int b, unsigned c) __asm__("FUN_0838553a");
bool acKeyDiffers(ACKey *const self, int a, int b, unsigned c)
{
    bool r = false;
    if (self->a != a || self->b != b || self->c != c)
        r = true;
    return r;
}

struct ACOwner {
    char pad[16];
    ACItem *items;
};
ACOwner *acOwner() __asm__("FUN_08384cc8");
typedef void (*ACFn)(char *);

struct ACHandler {
    unsigned fn;
    int delta;
    int value;
};

void acRun(ACHandler *const h, unsigned short i) __asm__("FUN_08384dd8");
void acRun(ACHandler *const h, unsigned short i)
{
    ACOwner *o = acOwner();
    if (i <= 12 && h->fn) {
        ACFn fn = (ACFn)h->fn;
        if (h->fn & 1)
            fn = *(ACFn *)(*(char **)((char *)&o->items[i] + h->delta) + h->fn - 1);
        fn((char *)&o->items[i] + h->delta);
    }
}

struct ACHandlers {
    int m_0;
    ACHandler **handlers;
};

int acDispatch(ACHandlers *self, int i, unsigned short arg) __asm__("FUN_08384e38");
int acDispatch(ACHandlers *self, int i, unsigned short arg)
{
    int r = 0;
    if (i <= 25 && self->handlers && self->handlers[i]) {
        r = self->handlers[i]->value;
        if (r)
            acRun(self->handlers[i], arg);
    }
    return r;
}
