#ifndef IRC_LOG_ENTRY_H
#define IRC_LOG_ENTRY_H

enum { IRC_ENTRY_SIZE = 2056 };

struct IrcLogEntry {
    unsigned short length;
    unsigned short reserved;
    unsigned char version;
    unsigned char pad;
    unsigned short id;
    unsigned short time[2];
    union {
        char data[IRC_ENTRY_SIZE - 12];
        int values[(IRC_ENTRY_SIZE - 12) / 4];
    };
};

struct IrcText {
    int m_refCount;
    int m_capacity;
    int m_length;
    int m_flags;
    char m_kind;
    char m_text[1];
};

struct IrcString {
    IrcText *m_rep;
};

void ircWriteEntry(IrcLogEntry *entry, int length, unsigned time, int flags) __asm__("FUN_09027604");

extern const char ircDeviceData[] __asm__("d_0997c0ed");

inline const char *ircTextOrEmpty(const char *text)
{
    return text ? text : ircDeviceData + 3;
}

#endif
