#include "dlist.h"
#include "bttimer.h"
#include "sdp.h"

struct bt_l2ev;

struct bt_conn {
    unsigned short handle;
    unsigned char flags;
    char pad3;
    struct dl q;
    int fc;
    unsigned short f10;
    char pad12[2];
    int f14;
    char pad18[2];
    unsigned short f1a;
};

struct bt_hciCmd {
    struct dl dl;
    unsigned char op;
    char pad9[3];
};

struct bt_inq {
    unsigned char addr[6];
    unsigned char psr;
    unsigned char f7;
    unsigned short clkoff;
    unsigned char psm;
    char padb;
    int cod;
    unsigned char rssi;
    char pad11[7];
};

struct bt_scanReq {
    struct dl dl;
    int f8;
    int mode;
    unsigned char valid;
    char pad11;
    union {
        unsigned char data[8];
        unsigned short iv[4];
    };
    char pad1a[2];
};

struct bt_lnkSub {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
};

struct bt_lnk {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnkSub s0c;
    struct bt_lnkSub s18;
    struct bt_lnkSub s24;
    struct bt_lnkSub s30;
    unsigned char addr[6];
    unsigned char role;
    unsigned char mode;
    unsigned int cod;
    int f48;
    struct dl regs;
    char pad54[8];
    struct dl q5c;
    void *reg;
    void *authReg;
    void *encReg;
    unsigned short handle;
    unsigned char used;
    unsigned char f73;
    unsigned char f74;
    char pad75;
    unsigned short pktType;
    unsigned char f78;
    unsigned char f79;
    unsigned char f7a;
    unsigned char f7b;
    unsigned char f7c;
    char pad7d;
    union {
        struct {
            unsigned short maxIntv;
            unsigned short minIntv;
            unsigned short attempt;
            unsigned short timeout;
        };
        struct {
            unsigned char psr;
            unsigned char psm;
            unsigned short clkoff;
            unsigned char roleSw;
        };
        unsigned char acceptRole;
    };
    char pad86[2];
    int f88;
    struct dl q8c;
    unsigned char nch;
    unsigned char f95;
    unsigned short f96;
    void *tbl;
    char pad9c[4];
    struct dl qa0;
    char pada8[0xf0 - 0xa8];
};

struct bt_l2pkt {
    struct dl dl;
    unsigned char *data;
    unsigned short len;
    unsigned char flags;
    unsigned char ff[0x18 - 0xf];
    unsigned short hlen;
    unsigned short cid;
    unsigned short n;
    unsigned char f1e;
    unsigned char extra;
    unsigned char f20[0x2f - 0x20];
    unsigned char rsp[2];
    unsigned char sig[8];
    unsigned char f39[0x40 - 0x39];
};

struct bt_lnkTbl {
    char pad[0x2a6];
};

struct bt_reg {
    struct dl dl;
    void (*cb)(void *ev);
    unsigned short mask;
};

struct bt_ldev {
    struct dl dl;
    unsigned short flags;
    unsigned char addr[6];
    unsigned char page[4];
    unsigned int cod;
    unsigned short svc[4];
    int f20;
    char pad24[4];
    struct dl rank;
};

struct bt_l2Psm {
    void (*cb)(void);
    unsigned short f4;
    unsigned short mtu;
    unsigned short f8;
};

struct bt_sdpAttr {
    unsigned short id;
    unsigned short len;
    unsigned char *val;
    unsigned short mask;
    char pada[2];
};

struct bt_sdpDb {
    struct dl recs;
    unsigned int nextHandle;
    unsigned char nconn;
    unsigned char seq;
    char pade[2];
    struct bt_l2Psm psm;
    struct bt_sdpAttr attrs[3];
    struct dl self;
    unsigned char selfNattr;
    char pad49[3];
    struct bt_sdpAttr *selfAttrs;
    unsigned int selfCod;
    unsigned int selfHandle;
    char pad58[0x64 - 0x58];
    unsigned char stateHdr;
    unsigned char state[4];
};

struct bt_glob {
    struct dl hq[6];
    unsigned char f30;
    unsigned char f31;
    char pad32[2];
    void *f34;
    union {
        struct bt_inq inq;
        struct {
            void *req;
            unsigned char reqSt;
            char pad3d;
            unsigned short intv;
        };
        struct {
            void *scoLnk;
            unsigned short scoHandle;
            char pad3e[2];
            struct bt_sco *scoP;
            unsigned char scoF44;
            char pad45[3];
            struct bt_scoParm *scoParmP;
            unsigned char *scoParm;
        };
        struct {
            unsigned char evSt;
            char pad39[3];
            int evVal;
        };
        struct {
            unsigned char lkAddr[6];
            unsigned char lkKey[16];
        };
        struct {
            void *dLnk;
            void *dSco;
            void *dBuf;
        };
    };
    unsigned short f50;
    char pad52[2];
    void *cur;
    struct dl f58;
    char pad60[3];
    unsigned char f63;
    unsigned char f64;
    unsigned char f65;
    unsigned char f66;
    unsigned char f67;
    unsigned char f68;
    unsigned char f69;
    char pad6a[0x15c - 0x6a];
    void (*tmrCb)(unsigned char ev, unsigned char st, unsigned char *p);
    unsigned char tmrEv;
    char pad161[3];
    void (*f164)(int ev);
    void *f168;
    void *f16c;
    void *f170;
    void *f174;
    unsigned char f178;
    unsigned char hciState;
    unsigned char f17a;
    unsigned char f17b;
    struct bt_sco {
        struct dl dl;
        unsigned char busy;
        char pad9[11];
        unsigned char st;
        char pad15;
        unsigned short handle;
        struct dl rxq;
        struct bt_lnk *lnk;
        unsigned char custom;
        char pad25;
        unsigned short f26;
        unsigned char f28;
        char pad29[3];
        struct bt_scoParm {
            unsigned int txBw;
            unsigned int rxBw;
            unsigned short maxLat;
            unsigned short voice;
            unsigned char retrans;
            char pad9;
            unsigned short pktType;
        } parm;
        unsigned char txIntv;
        unsigned char retransWin;
        unsigned short rxLen;
        unsigned short txLen;
        char pad42[2];
    } sco1;
    unsigned short scoVoice;
    char pad1c2[2];
    struct bt_lnk lnk[7];
    char pad854[0x9a4 - 0x854];
    struct bt_lnkTbl lnkTbl[7];
    char pad1c2e[0x2018 - 0x1c2e];
    unsigned char f2018[3];
    char pad201b;
    int f201c;
    struct {
        unsigned char valid;
        char pad;
        union {
            unsigned char data[8];
            unsigned short iv[4];
        };
    } key[3];
    char pad203e[2];
    struct dl inqReq;
    unsigned char inqOp;
    char pad2049[3];
    unsigned int lap;
    unsigned char inqLen;
    unsigned char inqNum;
    char pad2052[2];
    struct bt_scanReq scanNew;
    struct bt_scanReq scanA;
    struct bt_scanReq scanB;
    struct bt_hciCmd cmd[3];
    char pad20cc[0x20d4 - 0x20cc];
    unsigned char f20d4;
    char pad20d5[3];
    unsigned char f20d8;
    char pad20d9[3];
    int f20dc;
    unsigned int codService;
    unsigned int codDevice;
    unsigned int codCur;
    unsigned short f20ec;
    unsigned short f20ee;
    unsigned short f20f0;
    char pad20f2[2];
    char f20f4[8];
    unsigned char *name;
    unsigned char nameLen;
    unsigned char lmpVer;
    unsigned char feat[8];
    char pad210a[2];
    struct bt_retryTimer {
        struct dl dl;
        unsigned int left;
        void (*cb)(struct bt_retryTimer *t);
    } hwTmr;
    char pad211c[8];
    unsigned short hwErr;
    unsigned char f2126[10];
    unsigned char f2130;
    char pad2131[0x21ee - 0x2131];
    struct bt_hciBufInfo {
        unsigned short aclMtu;
        unsigned short acl;
        unsigned char scoMtu;
        char pad5;
        unsigned short sco;
    } buf;
    char pad21f6[2];
    struct bt_hciBufCmd {
        struct dl dl;
        unsigned char op[2];
        unsigned char len;
        unsigned char data[7];
        char pad12[2];
    } bufCmd;
    char pad220c[0x22fc - 0x220c];
    unsigned char coreUp;
    char pad22fd[3];
    struct bt_conn conn[10];
    unsigned short nconn;
    char pad241a[2];
    unsigned char f241c;
    char pad241d;
    unsigned char f241e;
    char pad241f;
    unsigned short cfgA;
    unsigned short cfgB;
    char pad2424[0x2444 - 0x2424];
    struct bt_timer coreTmr;
    char pad2444e[0x2468 - 0x2444 - sizeof(struct bt_timer)];
    void (*coreCb)(unsigned char ev, void *arg);
    struct dl bufq[3];
    struct bt_pbuf {
        struct dl dl;
        unsigned short len;
        char pada[2];
        unsigned char *data;
        unsigned char flags;
        char pad11[3];
    } buf1[8], buf2[8], buf3[127];
    unsigned char mem1[8][0x103];
    unsigned char mem2[8][0x324];
    unsigned char mem3[127][0x101];
    char padd067;
    unsigned char retries;
    unsigned char state;
    char padd06a[2];
    struct bt_l2reg {
        void (*cb)(unsigned short cid, struct bt_l2ev *ev);
        unsigned short psm;
        unsigned short mtu;
    } *l2reg[6];
    struct bt_l2ch {
        unsigned short flags;
        unsigned char st;
        char id;
        struct bt_lnk *lnk;
        struct bt_timer tmr;
        unsigned short mtu;
        unsigned short cnt;
        unsigned short psm;
        unsigned char f26[2];
        struct bt_l2reg *reg;
        unsigned short cid;
        unsigned short rcid;
        unsigned char rid;
        unsigned char opt[4];
        unsigned char optLen;
        unsigned short result;
        struct bt_sec {
            struct dl dl;
            void (*cb)(void *ev);
            void *addr;
            unsigned int psm;
            int f14;
        } sec;
        unsigned char f50[0x74 - 0x50];
        unsigned short f74;
        unsigned char f76[2];
    } l2ch[43];
    struct bt_lnk bcLnk;
    struct dl sigq;
    unsigned char sigFlags;
    unsigned char sigId;
    unsigned short sigLen;
    unsigned char *sigPkt;
    struct bt_l2ev {
        unsigned char code;
        char pad1;
        unsigned short n;
        void *lnk;
        struct bt_l2reg *reg;
        int fc;
        struct bt_l2pkt *pkt;
    } ev;
    struct bt_l2pkt pkts[16];
    struct bt_sdpDb sdp;
    struct bt_sdpConn sdpConn[7];
    int sdpF068;
    struct bt_l2Psm rfcPsm;
    char padf078[4];
    struct bt_sdpEv {
        unsigned char type;
        unsigned char status;
        char pad2[6];
        struct bt_sdpReq *req;
    } sdpEv;
    char padf088[0xf09c - 0xf088];
    struct bt_l2Psm chPsm;
    union {
        struct bt_mux {
            struct dl dlcList;
            char pad8[0x100];
            unsigned char f100;
            char pad101[3];
            struct dl *f104;
            unsigned short txCnt;
            unsigned char f10a;
            unsigned char f10b;
            unsigned short cid;
            char pad10e[2];
            struct bt_muxL2 { char pad0[0x43]; unsigned char st; } *f110;
            struct bt_muxPeer {
                char pad0[0x10];
                void *f10;
                char pad14[0x35 - 0x14];
                unsigned char f35;
                unsigned char f36;
                unsigned char ctl;
            } *peer;
            void *f118;
            unsigned char *f11c;
            unsigned short f120;
            unsigned char flags;
            unsigned char f123;
            struct bt_timer tmr[1];
            unsigned char f13c;
            char pad13d[3];
            struct dl txFree;
            struct bt_muxBuf {
                struct dl dl;
                unsigned char *buf;
                char padc[60 - 12];
            } bufs[19];
            unsigned char bufData[19][11];
            char pad68d[3];
            struct dl rxPend;
            struct bt_muxTx {
                struct dl dl;
                unsigned char *buf;
                unsigned short len;
                char pade[2];
                void *f10;
            } tx;
            char pad6ac[0x6d4 - 0x6ac];
            unsigned char txData[0x758 - 0x6d4];
        } mux[7];
        struct {
            char pad0[8];
            struct bt_dlc {
                struct dl dl;
                unsigned char flags;
                char pad9[3];
                struct bt_dlcCh {
                    char pad0[0xc];
                    unsigned short mtu;
                    char pade[0x60 - 0xe];
                    char tmr[0x10];
                } *ch;
            } dlc[6][118];
        };
    };
    void (*chHandler[6])(void *c, unsigned char ctl);
    struct {
        void *owner;
        unsigned char nconn;
        unsigned char flags;
        char pad6[10];
    } srv[];
};

extern struct bt_glob bt_glob __asm__("d_083d6d6c");

struct bt_sdpRec {
    struct dl dl;
    unsigned char nattr;
    char pad9[3];
    struct bt_sdpAttr *attrs;
    unsigned int cod;
    unsigned int handle;
    int time;
    unsigned short mask;
    unsigned short mask1e;
    unsigned short mask20;
};


extern struct bt_srvChan {
    struct dl list;
    char pad8[4];
    unsigned char nconn;
    char padd[3];
} bt_srvChans[8] __asm__("d_083e91d4");
extern struct dl bt_ldevs __asm__("d_083d899c");
extern struct dl bt_ldevFree __asm__("d_083d89a4");
extern struct {
    int f0;
    struct bt_reg *reg;
} bt_ldevReg __asm__("d_083d8d68");

struct bt_hciPkt {
    int f0;
    unsigned char *data;
};

struct bt_evArg {
    int status;
    int f4;
    struct bt_hciPkt *pkt;
};

void bt_setEventCb(void (*cb)(unsigned char ev, struct bt_evArg *arg)) __asm__("FUN_081ea6e8");
void bt_stackEvent(unsigned char ev, struct bt_evArg *arg) __asm__("FUN_081e9e18");
void bt_hciEvent(unsigned char ev, int status) __asm__("FUN_081e9ea4");
void bt_l2Event(unsigned char ev, int status) __asm__("FUN_081e9fa4");
int bt_coreInit(void) __asm__("FUN_081ea1c0");
void bt_coreDeinit(void) __asm__("FUN_081ea2b8");
int bt_hciRegister(void (*cb)(unsigned char ev, int status)) __asm__("FUN_08213b40");
int bt_l2Register(void (*cb)(unsigned char ev, int status)) __asm__("FUN_08212c58");
int bt_hciClose(void) __asm__("FUN_08213b78");
int bt_stackReady(void) __asm__("FUN_081ea560");
void bt_stackFail(int reason) __asm__("FUN_081ea700");
void bt_stackStopped(void) __asm__("FUN_081ea76c");
