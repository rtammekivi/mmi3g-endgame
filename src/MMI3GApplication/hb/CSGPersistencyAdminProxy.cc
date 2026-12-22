/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

struct CProfileText {
    CProfileText &operator=(const CProfileText &other) __asm__("FUN_080641d0");
    int m_0;
};

struct CProfileVersion {
    CProfileVersion &operator=(const CProfileVersion &other) __asm__("FUN_0806d09c");
    short m_0[3];
};

struct CProfileData {
    CProfileData &operator=(const CProfileData &other) __asm__("FUN_0807d6b4");
    int m_0[6];
};

void proxyTrack(CHBProxy *self, unsigned event, int sequence, void *client) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *message) __asm__("FUN_08093164");
char *newRequest(CHBProxy *self, int request) __asm__("FUN_090304ec");

static inline void put(char &destination, const char &value) { destination = value; }

int requestProfileData(CHBProxy *self, void *client, const CProfileText &name, char profile, char module)
    __asm__("FUN_090305d4");
int requestSetProfileData(CHBProxy *self, void *client, const CProfileText &name, char profile, char module,
                          const CProfileVersion &version, const CProfileData &data, const int &size,
                          const int &checksum) __asm__("FUN_09030650");

int requestProfileData(CHBProxy *self, void *client, const CProfileText &name, char profile, char module)
{
    proxyTrack(self, 0x80000004, ++self->m_16, client);
    char *message = newRequest(self, 5);
    *(CProfileText *)(message + 64) = name;
    put(message[60], profile);
    put(message[68], module);
    *(int *)(message + 52) = self->m_16;
    proxySend(self, message);
    return self->m_16;
}

int requestSetProfileData(CHBProxy *self, void *client, const CProfileText &name, char profile, char module,
                          const CProfileVersion &version, const CProfileData &data, const int &size,
                          const int &checksum)
{
    proxyTrack(self, 0x80000005, ++self->m_16, client);
    char *message = newRequest(self, 6);
    char *body = message + 56;
    *(CProfileText *)(message + 64) = name;
    put(message[60], profile);
    put(message[68], module);
    *(CProfileVersion *)(message + 70) = version;
    *(CProfileData *)(message + 76) = data;
    *(int *)(body + 44) = size;
    *(int *)(body + 48) = checksum;
    *(int *)(message + 52) = self->m_16;
    proxySend(self, message);
    return self->m_16;
}
