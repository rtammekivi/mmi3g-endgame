struct GRemoteCtrl_Open {
    void *arg;
    int (*func)(void *arg);
    int (*f8)(void *arg, void *buf, int len);
};

struct SwdlModule {
    int id;
    char name[32];
    int ver;
};

struct SwdlVersion {
    int protocol;
    char pad4[4];
    char sys_name[18];
    char hw_num[15];
    char hw_ver[10];
    char sw_num[15];
    char sw_ver[10];
    char ser_num[19];
    char spare_part_num[15];
    char info[90];
    struct SwdlModule mod[7];
    int ecu_origin_hw;
    int supp_id_hw;
    int diag_ver_hw;
    int reserved_hw;
    char hw_ver_hw[5];
    char sw_ver_hw[7];
    char part_no_hw[12];
    int no_modules_sw;
    int ecu_origin_sw;
    int supp_id_sw;
    int diag_ver_sw;
    int reserved_sw;
    char sw_ver_sw[7];
    char part_no_sw[13];
};

struct GRemoteCtrl_Cfg {
    int f24;
    int f28;
    int f2c;
    char timer[3][12];
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    int f94;
    int f98;
    int f9c;
    int fa0;
    int fa4;
    int fa8;
    int fac;
    int fb0;
    int fb4;
    char padb8[0xc8 - 0xb8];
    int fc8;
    unsigned int fcc;
    int fd0;
    char padd4[0x300 - 0xd4];
};

struct GRemoteCtrl_PbEntry {
    int entryId;
    int motherId;
    int index;
    int numType;
    char number[41];
    char name[403];
    int category;
};

struct GRemoteCtrl_Pb {
    int prevIdent;
    struct GRemoteCtrl_PbEntry entry[2];
};

struct GRemoteCtrl_Elem {
    unsigned int id;
    int ident;
    int editable;
    int used;
    int total;
    int nlength;
    int tlength;
    int mode;
    struct GRemoteCtrl_Pb pb;
};

struct GRemoteCtrl_PbRec {
    int book;
    int index;
    char name[81];
    char number[43];
    int numType;
    int category;
    int entryType;
    int motherId;
    int entryId;
    char timestamp[52];
};

struct GRemoteCtrl_SmsNew {
    unsigned int index : 11;
    unsigned int storage : 5;
};

struct GRemoteCtrl_Call {
    int used;
    int state;
    char pad8[4];
    char number[0xb0 - 0xc];
    int type;
    char name[0x158 - 0xb4];
    int dir;
    int mode;
    int mpty;
    int callType;
    int cause;
    char pad16c[0x170 - 0x16c];
    int prio;
};

struct GRemoteCtrl_Oper {
    int f0;
    char code[8];
    char name[27];
    char shortName[9];
};

struct GRemoteCtrl_SmsStore {
    int storage;
    int used;
    int total;
};

struct GRemoteCtrl_SmsSettings {
    int valid;
    int periode;
    int report;
    int store;
};

struct GRemoteCtrl_Data {
    unsigned char rssi;
    unsigned char ber;
    char pad302[2];
    int f304;
    int f308;
    int f30c;
    unsigned int f310;
    struct GRemoteCtrl_Call call[7];
    int fd40;
    int fd44;
    int handsFree;
    int missedCalls;
    int fd50;
    int fd54;
    struct GRemoteCtrl_Oper oper;
    int selectMode;
    int fd8c;
    int locateHandset;
    char simId[40];
    char imei[52];
    struct GRemoteCtrl_Elem elem[13];
    struct GRemoteCtrl_PbRec rec[100];
    struct GRemoteCtrl_SmsNew smsNew;
    int f8e98;
    struct GRemoteCtrl_SmsStore sms[3];
    struct GRemoteCtrl_SmsSettings smsSettings;
    int dimming[4];
    int sourceSelection;
};

struct RcSrv {
    void *owner;
};

struct GRemoteCtrl {
    struct RcSrv *owner;
    unsigned int init : 1;
    unsigned int opened : 1;
    unsigned int swdl : 1;
    struct GRemoteCtrl_Open open;
    char link[0x20 - 0x14];
    struct GRemoteCtrl *self;
    struct GRemoteCtrl_Cfg cfg;
    struct GRemoteCtrl_Data data;
    unsigned int cmd;
    char rx[0x92ec - 0x8ee8];
    unsigned int f92ec;
    char swdlState[0x94a4 - 0x92f0];
};
