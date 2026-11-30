/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PDIItem {
    int type;
    char *value;
    int x8;
    int xc;
};

struct PDIList {
    unsigned int count;
    struct PDIItem item[1];
};

struct PDIEvent {
    int x0;
    int x4;
    unsigned int id;
    void *handle;
    int x10;
    int x14;
    struct PDIList *list;
};

struct PDITel {
    char number[68];
    int ntypes;
    unsigned char types[16];
};

struct PDIEntry {
    int w0;
    int w1;
    char name0[65];
    char name1[65];
    char pad08a[0x10b - 0x08a];
    char name2[65];
    char name3[65];
    char name4[65];
    char name5[65];
    int ntel;
    struct PDITel tel[16];
};

struct DataAccess {
    void *owner;
    char pad004[0x60 - 0x04];
    int mode;
    char pad064[0xe8 - 0x64];
    int count;
    char pad0ec[0x1b0 - 0xec];
    int (*isSet)(int type, void *handle);
    char pad1b4[0x2b4 - 0x1b4];
    struct PDIEntry *pb;
};

extern const char msg_826e5f4[] __asm__("s_0826e5f4");
extern const char msg_826e658[] __asm__("s_0826e658");
extern const char msg_826e6bc[] __asm__("s_0826e6bc");
extern const char msg_826e720[] __asm__("s_0826e720");
extern const char msg_826e788[] __asm__("s_0826e788");
extern const char msg_826e7f0[] __asm__("s_0826e7f0");
extern const char msg_826e858[] __asm__("s_0826e858");
extern const char msg_826e8c0[] __asm__("s_0826e8c0");
extern const char msg_826e924[] __asm__("s_0826e924");
extern const char msg_826e988[] __asm__("s_0826e988");
extern const char msg_826e9f0[] __asm__("s_0826e9f0");
extern const char msg_826ea54[] __asm__("s_0826ea54");
extern const char msg_826eab8[] __asm__("s_0826eab8");
extern const char msg_826eb1c[] __asm__("s_0826eb1c");
extern const char msg_826eb80[] __asm__("s_0826eb80");
extern const char msg_826ebe4[] __asm__("s_0826ebe4");
extern const char msg_826ec48[] __asm__("s_0826ec48");
extern const char msg_826ecac[] __asm__("s_0826ecac");
extern const char msg_826ed10[] __asm__("s_0826ed10");
extern const char msg_826ed74[] __asm__("s_0826ed74");
extern const char msg_826eddc[] __asm__("s_0826eddc");
extern const char msg_826ee44[] __asm__("s_0826ee44");
extern const char msg_826eeb0[] __asm__("s_0826eeb0");
extern const char msg_826ef1c[] __asm__("s_0826ef1c");
extern const char msg_826ef80[] __asm__("s_0826ef80");
extern const char msg_826efe8[] __asm__("s_0826efe8");
extern const char msg_826f04c[] __asm__("s_0826f04c");
extern const char msg_826f0b4[] __asm__("s_0826f0b4");
extern const char msg_826f118[] __asm__("s_0826f118");
extern const char msg_826f17c[] __asm__("s_0826f17c");
extern const char msg_826f1e0[] __asm__("s_0826f1e0");
extern const char msg_826f244[] __asm__("s_0826f244");
extern const char msg_826f2a8[] __asm__("s_0826f2a8");
extern const char msg_826f30c[] __asm__("s_0826f30c");
extern const char msg_826f370[] __asm__("s_0826f370");
extern const char msg_826f3d4[] __asm__("s_0826f3d4");
extern const char msg_826f438[] __asm__("s_0826f438");
extern const char msg_826f4a0[] __asm__("s_0826f4a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int DataAccess_DeviceData_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc214");
int DataAccess_Phonebook_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc34c");

int DA_PDIParser_PropertyCallback(struct DataAccess *m, struct PDIEvent *ev) __asm__("FUN_0806a090");

int DA_PDIParser_PropertyCallback(struct DataAccess *m, struct PDIEvent *ev)
{
    int ret = 0;
    unsigned int i;
    int w0;
    int w1;
    struct PDITel *t;

    if (m == 0) {
        ret = 2;
    } else if (ev == 0) {
        ret = 2;
    } else if (ev->handle == 0) {
        ret = 2;
    } else {
        switch (ev->id) {
        case 0:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 0, 0) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826e5f4);
            }
            break;
        case 1:
            m->count++;
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 0, 1) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826e658);
            } else {
                if (m->pb != 0) {
                    if (DataAccess_Phonebook_PDIPropertyEvent(m, m->pb, 0, 1) != 0)
                        CDispatcher_SendError2Router(m->owner, msg_826e6bc);
                    w1 = m->pb->w1;
                    w0 = m->pb->w0;
                    StarRec_PAL_memset(m->pb, 0, sizeof(struct PDIEntry));
                    m->pb->w1 = w1;
                    m->pb->w0 = w0;
                }
            }
            break;
        case 2:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 28) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e720);
            break;
        case 3:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 29) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e788);
            break;
        case 4:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 30) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e7f0);
            break;
        case 5:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 2) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e858);
            break;
        case 6:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 3) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826e8c0);
            } else {
                i = 0;
                if (m->pb != 0) {
                    StarRec_PAL_memset(m->pb->name0, 0, sizeof(m->pb->name0));
                    StarRec_PAL_memset(m->pb->name1, 0, sizeof(m->pb->name1));
                    for (; i < ev->list->count; i++) {
                        if (ev->list->item[i].value != 0) {
                            switch (ev->list->item[i].type) {
                            case 0:
                                StarRec_PAL_strncpy(m->pb->name0, ev->list->item[i].value, 64);
                                break;
                            case 1:
                                StarRec_PAL_strncpy(m->pb->name1, ev->list->item[i].value, 64);
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 7:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 4) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e924);
            break;
        case 8:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 17) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826e988);
            break;
        case 9:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 5) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826e9f0);
            } else {
                if (m->pb != 0 && m->pb->ntel <= 15 && ev->list->item[0].value != 0) {
                    t = &m->pb->tel[m->pb->ntel];
                    StarRec_PAL_strncpy(t->number, ev->list->item[0].value, 64);
                    StarRec_PAL_memset(t->types, 0xff, sizeof(t->types));
                    if (m->isSet != 0) {
                        if (m->isSet(22, ev->handle) == 1) {
                            t->types[t->ntypes] = 31;
                            t->ntypes++;
                        }
                        if (m->isSet(23, ev->handle) == 1) {
                            t->types[t->ntypes] = 26;
                            t->ntypes++;
                        }
                        if (m->isSet(24, ev->handle) == 1) {
                            t->types[t->ntypes] = 25;
                            t->ntypes++;
                        }
                        if (m->isSet(26, ev->handle) == 1) {
                            t->types[t->ntypes] = 30;
                            t->ntypes++;
                        }
                        if (m->isSet(28, ev->handle) == 1) {
                            t->types[t->ntypes] = 27;
                            t->ntypes++;
                        }
                        if (m->isSet(29, ev->handle) == 1) {
                            t->types[t->ntypes] = 29;
                            t->ntypes++;
                        }
                        if (m->isSet(32, ev->handle) == 1) {
                            t->types[t->ntypes] = 28;
                            t->ntypes++;
                        }
                    }
                    m->pb->ntel++;
                }
            }
            break;
        case 11:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 15) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ea54);
            break;
        case 12:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 16) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826eab8);
            break;
        case 13:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 20) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826eb1c);
            break;
        case 14:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 21) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826eb80);
            break;
        case 15:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 12) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ebe4);
            break;
        case 16:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 10) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ec48);
            break;
        case 17:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 11) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ecac);
            break;
        case 18:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 9) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ed10);
            break;
        case 19:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 18) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ed74);
            break;
        case 20:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 19) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826eddc);
            break;
        case 21:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 33) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ee44);
            break;
        case 22:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 31) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826eeb0);
            break;
        case 23:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 35) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ef1c);
            break;
        case 24:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 34) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826ef80);
            break;
        case 25:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 23) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826efe8);
            break;
        case 26:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 32) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f04c);
            break;
        case 27:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 25) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f0b4);
            break;
        case 28:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 24) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f118);
            break;
        case 29:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 26) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f17c);
            break;
        case 30:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 6) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826f1e0);
            } else {
                i = 0;
                if (m->pb != 0) {
                    StarRec_PAL_memset(m->pb->name2, 0, sizeof(m->pb->name2));
                    StarRec_PAL_memset(m->pb->name3, 0, sizeof(m->pb->name3));
                    for (; i < ev->list->count; i++) {
                        if (ev->list->item[i].value != 0) {
                            switch (ev->list->item[i].type) {
                            case 0:
                                StarRec_PAL_strncpy(m->pb->name2, ev->list->item[i].value, 64);
                                break;
                            case 1:
                                StarRec_PAL_strncpy(m->pb->name3, ev->list->item[i].value, 64);
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 31:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 13) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f244);
            break;
        case 32:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 22) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f2a8);
            break;
        case 33:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 27) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f30c);
            break;
        case 10:
        case 34:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 7) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826f370);
            } else {
                if (m->pb != 0) {
                    StarRec_PAL_memset(m->pb->name4, 0, sizeof(m->pb->name4));
                    StarRec_PAL_strncpy(m->pb->name4, ev->list->item[0].value, 64);
                }
            }
            break;
        case 35:
            if (m->mode == 1) {
                if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 14) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_826f3d4);
            } else {
                if (m->pb != 0) {
                    StarRec_PAL_memset(m->pb->name5, 0, sizeof(m->pb->name5));
                    StarRec_PAL_strncpy(m->pb->name5, ev->list->item[0].value, 64);
                }
            }
            break;
        case 36:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 36) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f438);
            break;
        case 37:
            if (DataAccess_DeviceData_PDIPropertyEvent(m, ev, 1, 37) != 0)
                CDispatcher_SendError2Router(m->owner, msg_826f4a0);
            break;
        }
    }
    return ret;
}
