/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SMessage {
    char m_0[516];
    char m_stream[12];
    int m_isValid;
    char m_214[8];
    int m_isFull;
};

struct SLaneEntry {
    int m_kind;
    int m_flags;
    char m_arms[4];
};


extern const char platformMostdevCollectNavsubsystemSrcNavlibsNppdMessageencodeHpp[] __asm__("s_0946a814");

void assertFailed(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
void putStreamBits(void *stream, unsigned int value, int count) __asm__("FUN_08e7d578");
int startMessage(SMessage *message, int kind) __asm__("FUN_08e81570");
int endMessage(SMessage *message) __asm__("FUN_08e816a0");
unsigned int entryCount(const void *entries) __asm__("FUN_082d1830");
SLaneEntry *entryAt(const void *entries, unsigned int index) __asm__("FUN_082d17e0");
unsigned int armCount(const void *arms) __asm__("FUN_082d1854");
const unsigned char *armAt(const void *arms, unsigned int index) __asm__("FUN_082d17f8");
unsigned int flagsOf(const void *flags) __asm__("FUN_082d180c");

int putBits(SMessage *message, unsigned int value, int count) __asm__("FUN_082d14c4");
int putLanes(void *self, SMessage *message, int number, int way, int from, int to, unsigned short distance, const void *entries) __asm__("FUN_082d1868");

int putBits(SMessage *message, unsigned int value, int count)
{
    int result = -4099;
    if (!message->m_isFull) {
        if (count <= 0)
            assertFailed(0, platformMostdevCollectNavsubsystemSrcNavlibsNppdMessageencodeHpp, 125);
        putStreamBits(message->m_stream, value, count);
        result = 0;
        if (!message->m_isValid)
            result = -4096;
    }
    return result;
}

int putLanes(void *self, SMessage *message, int number, int way, int from, int to, unsigned short distance, const void *entries)
{
    startMessage(message, 44);
    putBits(message, 1, 7);
    putBits(message, number, 16);
    putBits(message, entryCount(entries), 8);
    putBits(message, way, 32);
    putBits(message, from, 32);
    putBits(message, to, 32);
    putBits(message, distance, 16);
    for (unsigned int i = 0; i < entryCount(entries); i++) {
        putBits(message, entryAt(entries, i)->m_kind, 8);
        putBits(message, armCount(entryAt(entries, i)->m_arms), 8);
        for (unsigned int j = 0; j < armCount(entryAt(entries, i)->m_arms); j++)
            putBits(message, *armAt(entryAt(entries, i)->m_arms, j), 8);
        putBits(message, flagsOf(&entryAt(entries, i)->m_flags), 8);
    }
    return endMessage(message);
}
