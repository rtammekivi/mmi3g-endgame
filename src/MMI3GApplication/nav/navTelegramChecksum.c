/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __assert=0x0804cd20 memcpy=0x08049910 strlen=0x0804cc08 */
void __assert(const char *expr, const char *file, unsigned int line, const char *func);
void *memcpy(void *target, const void *source, unsigned int size);
unsigned int strlen(const char *text);

typedef struct SBitStream {
    int m_0[6];
} SBitStream;

typedef struct SChannel {
    char *m_data;
    int m_4;
    int m_length;
    int m_counter;
    int m_limit;
} SChannel;

typedef struct SMessage {
    char m_0[512];
    int m_id;
} SMessage;

extern const char s_assertExpr[] __asm__("s_09a1ca50");
extern const char s_assertFile[] __asm__("s_09a1ca74");

const char *getMessageData(SMessage *message, int *length) __asm__("FUN_08e816dc");
void beginStream(SBitStream *stream, char *buffer, int size) __asm__("FUN_08e7d544");
int encodeHeader(unsigned int *header, unsigned int id) __asm__("FUN_09387ac8");
void putStreamBits(SBitStream *stream, unsigned int value, int bits) __asm__("FUN_08e7d578");
int finishStream(SBitStream *stream) __asm__("FUN_08e7d614");
int escapeText(char *text) __asm__("FUN_08e7d760");
unsigned short getTelegramChecksum(const unsigned char *data, int size) __asm__("FUN_09387b10");
int serializeMessage(SChannel **channels, SMessage *message, char *buffer, int size, int *used) __asm__("FUN_09387b64");

unsigned short getTelegramChecksum(const unsigned char *data, int size)
{
    unsigned short checksum = 0;
    if (data) {
        int left;
        for (left = size - 1; left != -1; left--) {
            int bit;
            checksum ^= *data++ << 8;
            for (bit = 0; bit < 8; bit++) {
                if (checksum & 0x8000)
                    checksum = checksum << 1 ^ 0x1021;
                else
                    checksum <<= 1;
            }
        }
    }
    return checksum;
}

int serializeMessage(SChannel **channels, SMessage *message, char *buffer, int size, int *used)
{
    SBitStream stream;
    int length;
    unsigned int header;
    int offset = 0;
    SChannel *channel = 0;
    const char *data = getMessageData(message, &length);
    if (!buffer || size < length + 8)
        return -4097;
    unsigned int id = message->m_id;
    if (id <= 255) {
        channel = channels[id];
        if (channel) {
            channel->m_counter++;
            if (channel->m_counter > channel->m_limit)
                channel->m_counter = 0;
        }
    }
    buffer[0] = (char)-89;
    buffer[1] = 39;
    buffer[2] = 9;
    beginStream(&stream, buffer + 5, 4);
    int bits = encodeHeader(&header, id);
    if (!bits)
        return -4103;
    putStreamBits(&stream, header, bits);
    if (bits != 7 && bits != 14)
        __assert(s_assertExpr, s_assertFile, 112, 0);
    offset = (bits == 7) ? 1 : 2;
    if (channel) {
        putStreamBits(&stream, channel->m_counter, 7);
        offset++;
    }
    finishStream(&stream);
    if (channel) {
        if (channel->m_counter) {
            int i;
            for (i = channel->m_length; i < length; i++)
                channel->m_data[i] = 37;
            channel->m_data[i] = 0;
            for (int j = 0; j < length; j++)
                buffer[5 + offset + j] = (((data[j] - 37) ^ (channel->m_data[j] - 37)) & 127) + 37;
        } else {
            memcpy(buffer + 5 + offset, data, length);
        }
        memcpy(channel->m_data, data, length);
        channel->m_length = length;
    } else {
        memcpy(buffer + 5 + offset, data, length);
    }
    offset += length;
    buffer[5 + offset] = 0;
    if (channel) {
        escapeText(buffer + 5);
        offset = strlen(buffer + 5);
    }
    buffer[5 + offset] = 10;
    buffer[5 + offset + 1] = 0;
    unsigned short checksum = getTelegramChecksum((const unsigned char *)(buffer + 5), offset);
    buffer[3] = (checksum & 63) + 48;
    buffer[4] = ((checksum >> 6) & 63) + 48;
    if (used)
        *used = offset + 7;
    return 0;
}
