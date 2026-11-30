#include "dlist.h"

struct smlc_cb {
    const char *name;
    const char *uri;
    unsigned char seq;
    unsigned char mode;
    char pad0a[0x0c - 0x0a];
    void (*notify)(void *ev);
    char pad10[0x12 - 0x10];
    unsigned short maxMsg;
};

struct smlc_dev {
    char pad00[0x14];
    unsigned char kind;
    char pad15[0x1c - 0x15];
    char *name;
};

struct smlc_cfg {
    char pad00[8];
    const char *verDTD;
    const char *verProto;
    const char *srcUri;
    const char *srcName;
    char pad18[0x24 - 0x18];
    const char *alertData;
    unsigned int alertNext;
    void *maxMsg;
    unsigned int maxMsgSize;
    unsigned int maxObjSize;
    int sharedMem;
    unsigned short lastCmdId;
    char pad3e[0x84 - 0x3e];
    unsigned short noMeta;
};

struct smlc_cred {
    char *type;
    char *data;
    char *format;
    unsigned short len;
    char *out;
    unsigned short outlen;
    char *nonce;
    unsigned short noncelen;
};

struct smlc_ev {
    unsigned char type;
    unsigned short arg;
    struct smlc_cb *cb;
    char *str;
    void *cred;
    void *rx;
    union {
        char *data;
    } u;
    unsigned short len;
    char pad1a[72 - 0x1a];
};

struct smlc_msg {
    char pad00[8];
    unsigned short len;
    unsigned short pos;
    unsigned short size;
    char pad0e[2];
    char *data;
};

struct smlc_sess {
    char pad00[42];
    unsigned short status;
};

struct smlc_auth {
    char pad00[0x88];
    void *nonce;
};

struct smlc {
    unsigned int flags;
    unsigned char mode;
    unsigned char state;
    char pad006[0x08 - 0x06];
    unsigned int openMode;
    unsigned char hdr;
    unsigned char trace;
    char pad00e;
    unsigned char seq;
    unsigned short timeout;
    char pad012[0x18 - 0x12];
    unsigned char resp;
    char pad019;
    unsigned short msgId;
    unsigned short cmdId;
    char pad01e[0x20 - 0x1e];
    unsigned int used;
    unsigned int max;
    char pad028[0x2c - 0x28];
    unsigned short pending;
    char pad02e[0x30 - 0x2e];
    struct dl items;
    struct smlc_sess *sess;
    char pad03c[0x40 - 0x3c];
    char wbx[0x17c - 0x40];
    struct smlc_cb *cb;
    struct smlc_cred *cred;
    struct smlc_cred *rx;
    void *status;
    void *item;
    struct smlc_dev *dev;
    struct dl *next;
    void *pendingData;
    void *pendItem;
    void *locUri;
    unsigned short locUriLen;
    char pad1a6[0x1a8 - 0x1a6];
    void *tgtUri;
    char pad1ac[0x1b0 - 0x1ac];
    struct smlc_ev ev;
    struct smlc_msg msg;
    char buf[0x60c - 0x20c];
    char nonce[0x620 - 0x60c];
    unsigned short noncelen;
    char pad622[0x624 - 0x622];
    void (*onItem)(void);
    struct smlc_auth *auth;
    struct smlc_cfg *cfg;
    char pad630[0x78c - 0x630];
    void *mapItem;
    unsigned char cmd;
    unsigned char cmdDone;
    char pad792[0x794 - 0x792];
    struct smlc_cfg *stCfg;
    void *stRef;
    char pad79c[0x7a4 - 0x79c];
    char *chalData;
    unsigned short chalLen;
    char pad7aa[0x7b0 - 0x7aa];
    void *stNonce;
    unsigned short itemStatus;
    unsigned char hasItem;
    char pad7b7;
    unsigned short opts;
    char pad7ba[0x814 - 0x7ba];
    void *devInf;
    char pad818[0x820 - 0x818];
    const char *authNonce;
    void *user;
    unsigned short userLen;
    unsigned short userSent;
    char pad82c[0x8a8 - 0x82c];
};

extern struct smlc smlc __asm__("d_083d4550");

void smlc_Notify(unsigned char type, unsigned short arg) __asm__("FUN_080c4350");
void smlc_StartTimer(unsigned short timeout) __asm__("FUN_080c4d5c");
