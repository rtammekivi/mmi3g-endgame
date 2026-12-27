#include "dlist.h"

struct smlc_cb {
    const char *name;
    const char *uri;
    unsigned char seq;
    unsigned char mode;
    char pad0a[0x0c - 0x0a];
    void (*notify)(void *ev);
    unsigned short maxSize;
    unsigned short maxMsg;
    unsigned int maxObj;
};

struct smlc_metInf {
    char pad00[0x0c];
    void *type;
    char pad10[0x2c - 0x10];
    char *nextNonce;
    unsigned short nonceLen;
    char pad32[0x3c - 0x32];
    char *format;
};

struct smlc_sess {
    struct smlc_sess *next;
    unsigned char type;
    char pad05[0x0c - 0x05];
    char *data;
    unsigned short len : 16;
    char pad12[0x1c - 0x12];
    struct smlc_metInf *meta;
    struct smlc_uri *src;
    struct smlc_uri *tgt;
    char pad28[42 - 0x28];
    unsigned short status;
};

struct smlc_uri {
    char pad00[8];
    char *uri;
};

struct smlc_chal {
    char *type;
    char pad04[0x0c - 0x04];
    char *buf;
    char *out;
    unsigned short outlen;
    char *nonce;
    unsigned short noncelen;
};

struct smlc_node {
    struct smlc_node *next;
    unsigned char type;
    char pad05[0x08 - 0x05];
    char *src;
    char *tgt;
    void *format;
    void *mtype;
    char pad18[0x1c - 0x18];
    char *data;
    unsigned short len;
};

struct smlc_op {
    char pad00[0x08];
    char area[0x10 - 0x08];
    unsigned char kind;
    char pad11[0x18 - 0x11];
    union {
        struct smlc_chal *chal;
        struct smlc_node node;
    };
};

struct smlc_dev {
    char pad00[0x14];
    unsigned char kind;
    char pad15[0x1c - 0x15];
    char *name;
    char pad20[0x24 - 0x20];
    struct smlc_metInf *chal;
    struct smlc_sess *items;
    char pad2c[0x30 - 0x2c];
    struct smlc_sess *mapItems;
    struct smlc_metInf *meta;
};

struct smlc_cmdRef {
    char id[8];
    unsigned short status;
    int sent;
};

struct smlc_cmdList {
    unsigned short n;
    struct smlc_cmdRef *refs;
    unsigned short status;
};

struct smlc_cfg {
    struct smlc_cfg *next;
    struct smlc_cfg *prev;
    const char *verDTD;
    const char *verProto;
    const char *srcUri;
    const char *srcName;
    char pad18[0x1c - 0x18];
    unsigned char type;
    char pad1d[0x24 - 0x1d];
    const char *alertData;
    unsigned int alertNext;
    void *maxMsg;
    unsigned int maxMsgSize;
    unsigned int maxObjSize;
    int sharedMem;
    unsigned short lastCmdId;
    char pad3e[0x60 - 0x3e];
    struct smlc_cmdList copy;
    struct smlc_cmdList add;
    struct smlc_cmdList replace;
    unsigned short noMeta;
    unsigned short itemCmdId;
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
    char *user;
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
        unsigned short n;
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

struct smlc_hdrEv {
    char pad00[8];
    char *locUri;
    char *sessId;
    char *respUri;
    char *srcName;
    char *verDTD;
    char *verProto;
};

struct smlc_doneEv {
    char pad00[8];
    void *item;
    void *uri;
    void *cred;
    const char *str;
    unsigned int result;
};

struct smlc_msgEv {
    char pad00[8];
    unsigned char id;
    unsigned int max;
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
    char sessId[0x18 - 0x12];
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
    struct smlc_metInf *meta;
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
    unsigned short tgtUriLen;
    char pad1ae[0x1b0 - 0x1ae];
    union {
        struct smlc_ev ev;
        struct smlc_op op;
        struct smlc_hdrEv hdrEv;
        struct smlc_doneEv done;
        struct smlc_msgEv msgEv;
    };
    struct smlc_msg msg;
    char buf[0x60c - 0x20c];
    char nonce[0x620 - 0x60c];
    unsigned short noncelen;
    char pad622[0x624 - 0x622];
    void (*onItem)(void);
    struct smlc_auth *auth;
    struct smlc_cfg *cfg;
    char pad630[0x638 - 0x630];
    unsigned short refIdx;
    char pad63a[0x78c - 0x63a];
    void *mapItem;
    unsigned char cmd;
    unsigned char cmdDone;
    char pad792[0x794 - 0x792];
    struct smlc_cfg *stCfg;
    void *stRef;
    char *stLuid;
    const char *itemType;
    char *chalData;
    unsigned short chalLen;
    char pad7aa[2];
    unsigned int itemSize;
    void *stNonce;
    unsigned short itemStatus;
    unsigned char hasItem;
    char pad7b7;
    unsigned short opts;
    char pad7ba[0x814 - 0x7ba];
    void *devInf;
    unsigned int chunkLeft;
    char pad81c[0x820 - 0x81c];
    const char *authNonce;
    void *user;
    unsigned short userLen;
    unsigned short userSent;
    char pad82c[0x8a8 - 0x82c];
};

extern struct smlc smlc __asm__("d_083d4550");

void smlc_Notify(unsigned char type, unsigned short arg) __asm__("FUN_080c4350");
void smlc_StartTimer(unsigned short timeout) __asm__("FUN_080c4d5c");
