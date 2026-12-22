/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SRouteAttribute {
    int m_id;
    unsigned char m_kind;
    unsigned char m_value[3];
};

struct SRouteAttributes {
    short m_number;
    unsigned char m_count;
    SRouteAttribute m_items[1];
};

struct SRouteState {
    int m_state;
    int m_next;
};

struct SStateFlags {
    unsigned int m_bits;
};


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char routestatetrackerSS[] __asm__("s_0946a900");
extern const char savetoflaskOk[] __asm__("s_0946a968");
extern const char savetoflaskFailed[] __asm__("s_0946a978");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int putBits(void *message, unsigned int value, int count) __asm__("FUN_082d14c4");
unsigned int attributeValue(const unsigned char *value) __asm__("FUN_0828712c");
void addStateFlag(SStateFlags *self, unsigned int flag) __asm__("FUN_082d2b84");
const char *stateName(SRouteState *self, int state) __asm__("FUN_082d19fc");
int saveData(int key, int size, const void *data) __asm__("FUN_08e8b804");

void putAttributes(void *self, void *message, const SRouteAttributes *const attributes) __asm__("FUN_082d1674");
void startRoute(SRouteState *const self) __asm__("FUN_082d1b08");
int saveRoute(const void *data) __asm__("FUN_082d1fc8");
void setStateFlags(SStateFlags *self, unsigned int flag) __asm__("FUN_082d2b98");

void putAttributes(void *self, void *message, const SRouteAttributes *const attributes)
{
    putBits(message, 0, 7);
    putBits(message, attributes->m_number, 16);
    putBits(message, attributes->m_count, 8);
    for (unsigned char i = 0; i < attributes->m_count; i++) {
        putBits(message, attributes->m_items[i].m_id, 8);
        putBits(message, attributes->m_items[i].m_kind, 8);
        putBits(message, attributeValue(attributes->m_items[i].m_value), 8);
    }
}

void startRoute(SRouteState *const self)
{
    int state = self->m_state;
    self->m_next = 0;
    if (state == 3)
        self->m_state = 4;
    else
        self->m_state = 1;
    const char *from = stateName(self, state);
    const char *to = stateName(self, self->m_state);
    rgTrace(s_infoTrace, routestatetrackerSS, from, to);
}

int saveRoute(const void *data)
{
    int result = saveData(21063, 8, data);
    if (result == 0)
        rgTrace(s_infoTrace, savetoflaskOk);
    else
        rgTrace(s_infoTrace, savetoflaskFailed);
    return result == 0;
}

void setStateFlags(SStateFlags *self, unsigned int flag)
{
    self->m_bits = 0;
    addStateFlag(self, flag);
}
