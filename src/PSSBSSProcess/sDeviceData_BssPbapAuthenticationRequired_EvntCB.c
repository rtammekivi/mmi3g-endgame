/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x734 - 0x04];
    int pbapHandle;
};

extern const char msg_noEvnt[] __asm__("s_082a1de8");
extern const char key_handle[] __asm__("s_0829f02c");
extern const char msg_handle[] __asm__("s_082a1e40");
extern const char key_userid[] __asm__("s_082a1ea8");
extern const char msg_userid[] __asm__("s_082a1eb8");
extern const char key_realm[] __asm__("s_082a1f2c");
extern const char msg_realm[] __asm__("s_082a1f34");
extern const char msg_badHandle[] __asm__("s_082a1f9c");
extern const char s_TRUE[] __asm__("s_082a1fe8");
extern const char msg_event[] __asm__("s_082a1ff0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int DD_AuthenticationRequired_Event(struct DeviceData *m, int service, int useridRequired, const char *realm) __asm__("FUN_08089698");

int sDeviceData_BssPbapAuthenticationRequired_EvntCB(struct DeviceData *m, void *ev) __asm__("FUN_0808db6c");

int sDeviceData_BssPbapAuthenticationRequired_EvntCB(struct DeviceData *m, void *ev)
{
    int ret = 0;
    int *handle = 0;
    const char *userid = 0;
    const char *realm = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0)
        CDispatcher_SendError2Router(m->owner, msg_handle);
    else if (GCFStruct_GetIdentifier(ev, key_userid, &userid) != 0)
        CDispatcher_SendError2Router(m->owner, msg_userid);
    else if (GCFStruct_GetString(ev, key_realm, &realm) != 0)
        CDispatcher_SendError2Router(m->owner, msg_realm);
    else if (*handle != m->pbapHandle)
        CDispatcher_SendError2Router(m->owner, msg_badHandle);
    else if (DD_AuthenticationRequired_Event(m, 6, StarRec_PAL_strcmp(userid, s_TRUE) == 0, realm) == 1)
        CDispatcher_SendError2Router(m->owner, msg_event);
    return ret;
}
