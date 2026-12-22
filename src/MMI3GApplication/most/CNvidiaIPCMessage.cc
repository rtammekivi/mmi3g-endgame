/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

extern const char sourceFile[] __asm__("d_095da820");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memcpy(void *dst, const void *src, unsigned size);

class CNvidiaIPCMessage {
public:
    void setPayload(const void *data, unsigned char size) __asm__("FUN_0873a02c");
    void addChecksum() __asm__("FUN_0873a0ee");

private:
    union {
        unsigned char m_words;
        int m_0;
    };
    int m_4[2];
    short m_12;
    unsigned short m_size;
    unsigned char m_payload[240];
};

void CNvidiaIPCMessage::setPayload(const void *data, unsigned char size)
{
    if (size > 238) {
        hbAssertFailed(53, sourceFile);
        return;
    }
    if (!data) {
        hbAssertFailed(54, sourceFile);
        return;
    }
    memcpy(m_payload, data, size);
    m_size = size;
    m_words = (size + 3) / 4 + 3;
    for (unsigned char i = size; i < m_words * 4 - 12; i++)
        m_payload[i] = 0;
}

void CNvidiaIPCMessage::addChecksum()
{
    int *const words = m_4;
    int sum = 0;
    signed char i = 0;
    while (i < m_words)
        sum += words[i++];
    words[i] = sum;
    m_words++;
}
