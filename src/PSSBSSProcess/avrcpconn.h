#include "avct.h"

struct avrcp_chan {
    char pad0[0xa28];
};

struct avrcp_item {
    unsigned int id;
    unsigned short charset;
    unsigned short len;
    char *text;
};

struct avrcp_pair {
    int id;
    int value;
};

struct avrcp_msg {
    unsigned char status;
    unsigned char err;
    unsigned char code;
    char pad3;
    int f4;
    union {
        char *text;
        void *p;
        int v[3];
        int flags[8];
        struct {
            unsigned int n;
            int *ids;
        } ids;
        struct {
            int n;
            struct avrcp_pair *list;
        } pairs;
        struct {
            unsigned char n;
            struct avrcp_item *list;
        } texts;
        struct {
            unsigned char n;
            struct avrcp_item elem[7];
        } elems;
        char raw[0x78];
    };
};

struct avrcp_ev;

struct avrcp_evreg {
    int pending;
    int registered;
    int enabled;
};

struct avrcp_conn {
    unsigned short uuid;
    char pad2[6];
    struct avrcp_chan chan;
    int (*cb)(struct avrcp_msg *msg, void *ctx);
    struct avrcp_msg msg;
    struct avct_pkt pkt;
    char padad0[4];
    int registered;
    void *ctx;
    char addr[0x14];
    int active;
    int evPlayStatus;
    int evPlayStatusReg;
    int evPlayStatusOn;
    int evTrack;
    int evTrackReg;
    int evTrackOn;
    int evTrackEnd;
    int evTrackEndReg;
    int evTrackEndOn;
    int evTrackStart;
    int evTrackStartReg;
    int evTrackStartOn;
    int evPos;
    int evPosReg;
    int evPosOn;
    int fb30;
    int evBattery;
    int evBatteryReg;
    int evBatteryOn;
    int evSystem;
    int evSystemReg;
    int evSystemOn;
    int evAppSetting;
    int evAppSettingReg;
    int evAppSettingOn;
    unsigned char event;
    char padb59[3];
    int nsent;
    int nconnect;
    int nchanOpen;
    int nchanClose;
    int ndisconnect;
    int nkey;
    int ncompanyIds;
    int nevents;
    int nlistAttrs;
    int nlistValues;
    int ngetAttrText;
    int nsetValues;
    int ngetElementAttrs;
    int ngetPlayStatus;
    int ninformBattery;
    int nregisterEvent;
};

extern void *avrcp_ctx __asm__("d_083c15b4");

struct avrcp_values {
    unsigned int n;
    int *attrs;
    int *values;
};

struct avrcp_attrSel {
    int title;
    int artist;
    int album;
    int number;
    int total;
    int genre;
    int time;
};

void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int bt_parseAddr(const char *s, void *addr) __asm__("FUN_082022e4");
int avctp_init(void) __asm__("FUN_0821f498");
int avctp_register(struct avrcp_conn *c, void (*cb)(struct avrcp_conn *c, struct avrcp_ev *e), int uuid) __asm__("FUN_0821f4bc");
int avctp_unregister(struct avrcp_conn *c) __asm__("FUN_0821f728");
unsigned int avctp_connect(struct avrcp_conn *c, void *addr) __asm__("FUN_0821f764");
unsigned int avrcp_chanOpen(struct avrcp_chan *ch, int a) __asm__("FUN_0821b214");
unsigned int avctp_sendKey(struct avrcp_conn *c, unsigned short key) __asm__("FUN_0821fc10");
unsigned int avrcp_getCapabilities(struct avrcp_conn *c, int id) __asm__("FUN_082222b8");
unsigned int avrcp_listAttrs(struct avrcp_conn *c) __asm__("FUN_082222f4");
unsigned int avrcp_listValues(struct avrcp_conn *c, unsigned char attr) __asm__("FUN_082224a4");
unsigned int avrcp_setValues(struct avrcp_conn *c, unsigned char n, unsigned char *pairs) __asm__("FUN_0822239c");
unsigned int avrcp_getElementAttrs(struct avrcp_conn *c, int mask) __asm__("FUN_082225e4");
unsigned int avrcp_getPlayStatus(struct avrcp_conn *c) __asm__("FUN_08222690");
unsigned int avrcp_informBattery(struct avrcp_conn *c, int status) __asm__("FUN_082225a8");
unsigned int avrcp_informCharset(struct avrcp_conn *c, unsigned char n, unsigned short *sets) __asm__("FUN_0822251c");
unsigned int avctp_disconnect(struct avrcp_conn *c) __asm__("FUN_0821f7c0");
unsigned int avrcp_registerEvent1(struct avrcp_conn *c, unsigned char event, int interval) __asm__("FUN_082226c4");
unsigned int avrcp_connSetEvent(struct avrcp_conn *c, unsigned char event, int interval) __asm__("FUN_0820a26c");
unsigned int avrcp_getAttrText(struct avrcp_conn *c, int mask) __asm__("FUN_08222328");
void avrcp_connMsgNotify(struct avrcp_conn *c) __asm__("FUN_0820a0a0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void avrcp_connAvctpEvent(struct avrcp_conn *c, struct avrcp_ev *e) __asm__("FUN_0820a3f4");
