#ifndef A2DP_AVRCP_H
#define A2DP_AVRCP_H

struct mdev;

struct avrcp_info {
    unsigned flags;
    int speed;
    unsigned attr;
    int xc;
    int x10;
    int x14;
    long long id;
    unsigned long long pos;
    unsigned long long length;
    char rest[8];
    unsigned short changed;
    unsigned char shuffle;
    unsigned char repeat;
    int x3c;
};

struct avrcp_meta {
    char *ptr[6];
    char rest[0x48 - 0x18];
    char text[6][256];
};

struct avrcp {
    struct mdev *mdev;
    int open;
    int ctl;
    int started;
    unsigned long long limit;
    struct avrcp_info info;
    struct avrcp_meta meta;
    char device[64];
    char stream[960];
};

struct avrcp_pos {
    long long track;
    unsigned long long ptm;
    unsigned long long duration;
    unsigned long long pad;
};

struct avrcp_graph {
    void *owner;
    char pad0[0x14 - 4];
    char stop_mutex[0x18];
    char bt_mutex[8];
    char cond[0x10];
    int thread;
    char pad1[0x50 - 0x48];
    int state;
    char pad2[0x7c - 0x54];
    unsigned interval;
    char pad3[0x90 - 0x80];
    int speed;
    int next_speed;
    struct avrcp_pos pos;
    char pad5[0xc8 - 0xb8];
    unsigned long long last;
    char *a;
    char *next;
    char pad6[0xe8 - 0xd8];
    unsigned flags;
    char pad7[0x128 - 0xec];
    unsigned flags128;
    char pad8[0xef0 - 0x12c];
    unsigned ev_flags;
    char pad9[4];
};

#define AVRCP_GRAPH_SIZE 0xef8
#define AVRCP(c) ((struct avrcp *)((char *)(c) + AVRCP_GRAPH_SIZE))

typedef char avrcp_info_size[sizeof(struct avrcp_info) == 0x40 ? 1 : -1];
typedef char avrcp_graph_size[sizeof(struct avrcp_graph) == AVRCP_GRAPH_SIZE ? 1 : -1];
typedef char avrcp_alloc_size[AVRCP_GRAPH_SIZE + sizeof(struct avrcp) == 0x1998 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
struct mdev *mdev_create(void *mutex, void *cond, void *limit) __asm__("FUN_0807dbe0");
int mdev_open(struct mdev *d, const char *device, int speed) __asm__("FUN_0807de00");
void mdev_get_info(struct mdev *d, struct avrcp_info *info, int clear) __asm__("FUN_0807d800");
int mdev_command(struct mdev *d, int cmd) __asm__("FUN_0807d840");
void mdev_stop(struct mdev *d) __asm__("FUN_0807e080");
void mdev_free(struct mdev *d) __asm__("FUN_0807dc80");
int mdev_state(struct mdev *d) __asm__("FUN_0807e480");
int mdev_check_info(struct mdev *d, char **bufs) __asm__("FUN_0807e6e0");
int mdev_check_track(struct mdev *d) __asm__("FUN_0807e720");
int mdev_get_status(struct mdev *d) __asm__("FUN_0807e760");
int mdev_set_speed(struct mdev *d, int speed) __asm__("FUN_0807e840");
int mdev_stop_play(struct mdev *d) __asm__("FUN_0807eca0");
void *a2dp_avrcp_thread(void *arg);
void a2dp_avrcp_close(struct avrcp_graph *c);
void a2dp_avrcp_eof(struct avrcp_graph *c);
#ifdef __cplusplus
}
#endif

#endif
