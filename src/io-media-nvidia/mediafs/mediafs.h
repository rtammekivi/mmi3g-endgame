struct timespec {
    long tv_sec;
    long tv_nsec;
};

struct mfs_stat {
    long long id;
    long long size;
    long long time;
    char rest[8];
};

struct mfs_info {
    unsigned flags;
    int count;
    unsigned attr;
    int x44;
    int x48;
    int x4c;
    struct mfs_stat st;
    unsigned short changed;
    char x72;
    char x73;
};

struct mfs_sub {
    int count;
    unsigned flags;
    char p8[4];
    unsigned char vol;
    unsigned char bal;
    char pe;
    unsigned char xcb;
    char pc[4];
    int x14;
    char p18[0xc];
    int x24;
    char p28[4];
    long long t;
};

struct pthread_mutex {
    int count;
    unsigned owner;
};

struct pthread_cond {
    int count;
    unsigned owner;
};

struct mfs_class {
    int a;
    int b;
    struct pthread_mutex mutex;
    short prio;
};

struct mfs_group {
    int type;
    char name[32];
    char p24[0xf18 - 0xe8c];
    int min;
    int max;
    int values[38];
    int xfb8;
    char p154[0x1058 - 0xfbc];
};

struct mfs {
    int h;
    int x4;
    struct mfs_class *cls;
    char pc[4];
    long long pos;
    int id;
    int notify;
    int tid;
    struct pthread_mutex mutex;
    struct pthread_cond cond;
    int x34;
    struct mfs_info info;
    char p74[4];
    struct mfs_stat st;
    int x98;
    int x9c;
    char pa0[8];
    long long xa8;
    long long xb0;
    unsigned state;
    struct mfs_sub sub;
    unsigned short flags;
    char pf2[6];
    long long xf8;
    unsigned char x100;
    unsigned char x101;
    char p102[2];
    struct timespec ts;
    char p10c[0x130 - 0x10c];
    char *ptra[6];
    char p148[0x40];
    char x188[0x28];
    long long x1b0;
    char p1b8[0x1c8 - 0x1b8];
    char bufa[6][256];
    char *ptrb[6];
    char p7e0[0x40];
    char bufb[6][256];
    char pe20[0x40];
    int pcm;
    int mixer;
    struct mfs_group group;
};

