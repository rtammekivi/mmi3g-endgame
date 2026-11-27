/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */
extern "C" char *strncpy(char *dst, const char *src, unsigned n);
extern "C" unsigned strlen(const char *s);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void ircWriteEntry(char *entry, int length, int a, int b) __asm__("FUN_09027604");

void notifyBluetoothState(int a, int b) __asm__("FUN_090280c8");
void notifyHandsetConnectionLost(int a, int b) __asm__("FUN_09028100");
void notifyPhoneConnectionLost(int a, int b) __asm__("FUN_09028138");
void notifyPhoneConnection(int device, int connected, int a, int b) __asm__("FUN_09028170");
void writeBTDeviceListLog(const char **addresses, const char **names, const char **types, int a, int b)
    __asm__("FUN_09028260");
void hmiSetMediaInfo(const char *codec, int bitrate, int sampleRate, int a, const char *format, int audio, int b,
                     int c) __asm__("FUN_090283a8");

extern const char ircDeviceData[] __asm__("d_0997c0ed");
extern const char sourceFile[] __asm__("s_0997c104");

enum {
    IRC_BLUETOOTH = 0x412,
    IRC_BT_DEVICE_LIST = 0x415,
    IRC_MEDIA_INFO = 0x41b,
    IRC_ENTRY_SIZE = 2056,
};

struct IrcEntry {
    unsigned short length;
    unsigned short reserved;
    unsigned char version;
    unsigned char pad;
    unsigned short id;
    unsigned short time[2];
    union {
        char data[IRC_ENTRY_SIZE - 12];
        struct {
            int type;
            int a;
            int bitrate;
            int sampleRate;
        } media;
    };
};

void notifyBluetoothState(int a, int b)
{
    IrcEntry entry;
    entry.id = IRC_BLUETOOTH;
    entry.data[0] = 0;
    ircWriteEntry((char *)&entry, 1, a, b);
}

void notifyHandsetConnectionLost(int a, int b)
{
    IrcEntry entry;
    entry.id = IRC_BLUETOOTH;
    entry.data[0] = 1;
    ircWriteEntry((char *)&entry, 1, a, b);
}

void notifyPhoneConnectionLost(int a, int b)
{
    IrcEntry entry;
    entry.id = IRC_BLUETOOTH;
    entry.data[0] = 2;
    ircWriteEntry((char *)&entry, 1, a, b);
}

void notifyPhoneConnection(int device, int connected, int a, int b)
{
    IrcEntry entry;
    entry.id = IRC_BLUETOOTH;
    entry.data[0] = 3;
    entry.data[1] = device;
    if (connected)
        entry.data[2] = 1;
    else
        entry.data[2] = 0;
    ircWriteEntry((char *)&entry, 3, a, b);
}

void writeBTDeviceListLog(const char **addresses, const char **names, const char **types, int a, int b)
{
    IrcEntry entry;
    int length = 0;

    entry.id = IRC_BT_DEVICE_LIST;
    if (addresses == 0)
        hbAssertFailed(872, sourceFile);
    if (names == 0)
        hbAssertFailed(873, sourceFile);
    if (types == 0)
        hbAssertFailed(874, sourceFile);
    for (int i = 0; i < 20; i++) {
        {
            char *dst = &entry.data[length];
            strncpy(dst, addresses[i] ? addresses[i] : ircDeviceData + 3, 18);
            dst[17] = 0;
            length += strlen(dst) + 1;
        }
        {
            char *dst = &entry.data[length];
            strncpy(dst, names[i] ? names[i] : ircDeviceData + 3, 21);
            dst[20] = 0;
            length += strlen(dst) + 1;
        }
        {
            char *dst = &entry.data[length];
            strncpy(dst, types[i] ? types[i] : ircDeviceData + 3, 34);
            dst[33] = 0;
            length += strlen(dst) + 1;
        }
    }
    ircWriteEntry((char *)&entry, length, a, b);
}

void hmiSetMediaInfo(const char *codec, int bitrate, int sampleRate, int a, const char *format, int audio, int b,
                     int c)
{
    IrcEntry entry;
    int length;
    unsigned n;

    entry.id = IRC_MEDIA_INFO;
    entry.media.a = a;
    if (audio) {
        entry.media.type = 1;
        entry.media.bitrate = bitrate;
        entry.media.sampleRate = sampleRate;
        length = 16;
    } else {
        entry.media.type = 2;
        length = 8;
    }
    n = strlen(codec ? codec : ircDeviceData + 3) > 12 ? 13 : strlen(codec ? codec : ircDeviceData + 3);
    strncpy(&entry.data[length], codec ? codec : ircDeviceData + 3, n);
    length += n;
    entry.data[length++] = 0;
    n = strlen(format ? format : ircDeviceData + 3) > 12 ? 13 : strlen(format ? format : ircDeviceData + 3);
    strncpy(&entry.data[length], format ? format : ircDeviceData + 3, 14);
    length += n;
    entry.data[length] = 0;
    ircWriteEntry((char *)&entry, length + 1, b, c);
}
