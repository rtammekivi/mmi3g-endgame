/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

struct CErrorIdList {
    CErrorIdList &operator=(const CErrorIdList &other) __asm__("FUN_080d6bd4");
    int m_0[5];
};

struct CErrorFilter {
    CErrorFilter &operator=(const CErrorFilter &other) __asm__("FUN_08c7abb0");
    int m_0[5];
};

struct CErrorText {
    CErrorText &operator=(const CErrorText &other) __asm__("FUN_080641d0");
    int m_0;
};

int proxyConnected(CHBProxy *self, int request, const char *service) __asm__("FUN_08093188");
void proxyTrack(CHBProxy *self, unsigned event, int sequence, void *client) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *message) __asm__("FUN_08093164");

extern const char appService[] __asm__("s_0997c704");
extern const char ctrlService[] __asm__("s_0997c9d4");
extern const char ctrlClientService[] __asm__("s_0997cdf8");

char *newAppRequest(CHBProxy *self, int request) __asm__("FUN_0902a480");
char *newCtrlRequest(CHBProxy *self, int request) __asm__("FUN_0902c5f8");
char *newCtrlClientMessage(CHBProxy *self, int request) __asm__("FUN_0902efa8");

static inline void put(char &destination, const char &value) { destination = value; }

void requestSetStatus(CHBProxy *self, int code, const int &status, const CErrorFilter &environment)
    __asm__("FUN_0902a538");
int requestDtc(CHBProxy *self, void *client, int type, int mode, char all, const int &status,
               const CErrorFilter &filter, int count) __asm__("FUN_0902c64c");
int requestList(CHBProxy *self, void *client, int type, const int &enabled, const CErrorFilter &filter, int count)
    __asm__("FUN_0902c6f0");
int requestStatus(CHBProxy *self, void *client, const CErrorIdList &ids) __asm__("FUN_0902cb04");
void requestClear(CHBProxy *self, const CErrorIdList &ids, int type, char mode, const int &enabled,
                  const CErrorText &client, int count) __asm__("FUN_0902cb80");
void requestStatusControl(CHBProxy *self, const CErrorIdList &ids, int type, char mode, const int &enabled,
                          const CErrorText &client, int count) __asm__("FUN_0902cc10");
void notifyRecord(CHBProxy *self, int id, const CErrorFilter &environment, const int &status, int count)
    __asm__("FUN_0902eff8");

void requestSetStatus(CHBProxy *self, int code, const int &status, const CErrorFilter &environment)
{
    if (proxyConnected(self, 0, appService)) {
        char *message = newAppRequest(self, 0);
        char *body = message + 56;
        *(int *)(body + 20) = code;
        *(int *)(body + 24) = status;
        *(CErrorFilter *)(message + 84) = environment;
        proxySend(self, message);
    }
}

int requestDtc(CHBProxy *self, void *client, int type, int mode, char all, const int &status,
               const CErrorFilter &filter, int count)
{
    if (!proxyConnected(self, 1, ctrlService))
        return -1;
    proxyTrack(self, 0x80000002, ++self->m_16, client);
    char *message = newCtrlRequest(self, 1);
    char *body = message + 56;
    *(int *)(body + 40) = type;
    *(int *)(body + 16) = mode;
    put(message[76], all);
    *(int *)(body + 44) = status;
    *(CErrorFilter *)(message + 104) = filter;
    *(int *)(body + 32) = count;
    *(int *)(message + 52) = self->m_16;
    proxySend(self, message);
    return self->m_16;
}

int requestList(CHBProxy *self, void *client, int type, const int &enabled, const CErrorFilter &filter, int count)
{
    if (!proxyConnected(self, 8, ctrlService))
        return -1;
    proxyTrack(self, 0x80000006, ++self->m_16, client);
    char *message = newCtrlRequest(self, 8);
    char *body = message + 56;
    *(int *)(body + 40) = type;
    *(int *)(body + 52) = enabled;
    *(CErrorFilter *)(message + 112) = filter;
    *(int *)(body + 32) = count;
    *(int *)(message + 52) = self->m_16;
    proxySend(self, message);
    return self->m_16;
}

int requestStatus(CHBProxy *self, void *client, const CErrorIdList &ids)
{
    if (!proxyConnected(self, 7, ctrlService))
        return -1;
    proxyTrack(self, 0x80000005, ++self->m_16, client);
    char *message = newCtrlRequest(self, 7);
    *(CErrorIdList *)(message + 116) = ids;
    *(int *)(message + 52) = self->m_16;
    proxySend(self, message);
    return self->m_16;
}

void requestClear(CHBProxy *self, const CErrorIdList &ids, int type, char mode, const int &enabled,
                  const CErrorText &client, int count)
{
    if (proxyConnected(self, 2, ctrlService)) {
        char *message = newCtrlRequest(self, 2);
        char *body = message + 56;
        *(CErrorIdList *)body = ids;
        *(int *)(body + 16) = type;
        put(message[92], mode);
        *(int *)(body + 24) = enabled;
        *(CErrorText *)(message + 84) = client;
        *(int *)(body + 32) = count;
        proxySend(self, message);
    }
}

void requestStatusControl(CHBProxy *self, const CErrorIdList &ids, int type, char mode, const int &enabled,
                          const CErrorText &client, int count)
{
    if (proxyConnected(self, 0, ctrlService)) {
        char *message = newCtrlRequest(self, 0);
        char *body = message + 56;
        *(CErrorIdList *)body = ids;
        *(int *)(body + 16) = type;
        put(message[76], mode);
        *(int *)(body + 24) = enabled;
        *(CErrorText *)(message + 84) = client;
        *(int *)(body + 32) = count;
        proxySend(self, message);
    }
}

void notifyRecord(CHBProxy *self, int id, const CErrorFilter &environment, const int &status, int count)
{
    if (proxyConnected(self, 0, ctrlClientService)) {
        char *message = newCtrlClientMessage(self, 0);
        char *body = message + 56;
        *(int *)body = id;
        *(CErrorFilter *)(message + 60) = environment;
        *(int *)(body + 8) = status;
        *(int *)(body + 12) = count;
        proxySend(self, message);
    }
}
