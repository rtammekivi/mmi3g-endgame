#ifndef VDEV_MEDIALAUNCH_H
#define VDEV_MEDIALAUNCH_H

struct ml_client;
#define IOFUNC_OCB_T struct ml_client

#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/queue.h>
#include <time.h>
#include <sys/usbdi.h>
#include <devctl.h>

struct ml_cfg {
    TAILQ_ENTRY(ml_cfg) link;
    int pad0;
    char *line;
    unsigned vendor;
    unsigned device;
    int pad1[2];
    unsigned protocol;
    char *serial_num;
    char *blk;
    char *cam;
    char *disk;
    char *cd;
    char *umass;
    char *qnx4;
    char *dos;
    char *smask;
    char *mount;
    char *driver;
    char *args;
    char *type;
    int en_start;
    char *ip;
    char *netmask;
};

struct ml_mnt {
    TAILQ_ENTRY(ml_mnt) link;
    int flags;
    int mode;
    char type[10];
    char dev[64];
    char path[64];
};

TAILQ_HEAD(ml_mnts, ml_mnt);

struct ml_dev {
    TAILQ_ENTRY(ml_dev) link;
    unsigned flags;
    pid_t pid;
    int unit;
    int type;
    struct ml_cfg *cfg;
    struct timespec inserted;
    unsigned char busno;
    unsigned char devno;
    unsigned short generation;
    unsigned vid;
    unsigned did;
    unsigned dclass;
    unsigned subclass;
    unsigned protocol;
    unsigned config;
    int iface;
    unsigned alternate;
    unsigned char hub_port;
    unsigned char hub_devno;
    unsigned char port_speed;
    char *manufacturer;
    char *product;
    char *serial;
    struct ml_mnts mounts;
};

struct ml_card_info {
    int pad0;
    int type;
    unsigned short vendor;
    unsigned short device;
    unsigned version;
    char product[64];
    unsigned serial;
    unsigned slot;
    unsigned speed;
    char name[60];
    unsigned capacity;
};

struct ml_card {
    TAILQ_ENTRY(ml_card) link;
    unsigned flags;
    int pad0;
    int unit;
    struct timespec inserted;
    struct ml_card_info info;
    struct ml_cfg *cfg;
    int mounted;
    struct ml_mnts mounts;
};

struct ml_opt {
    char *args;
    unsigned char set;
};

struct ml_drvopts {
    struct ml_opt disk;
    struct ml_opt blk;
    struct ml_opt serial;
    struct ml_opt net;
    struct ml_opt umass;
    struct ml_opt cam;
    struct ml_opt cd;
    struct ml_opt dos;
    struct ml_opt qnx;
};

struct ml_event {
    int bus;
    int type;
    unsigned flags;
    void *dev;
    struct timespec time;
    struct ml_mnts mounts;
};

struct ml_interest {
    void *dev;
    struct ml_event *event;
    TAILQ_ENTRY(ml_interest) link;
};

struct ml_class {
    int bus;
    int type;
    TAILQ_ENTRY(ml_class) link;
};

struct ml_pending {
    TAILQ_ENTRY(ml_pending) link;
    struct ml_dev *dev;
};

struct ml_client {
    iofunc_ocb_t ocb;
    unsigned flags;
    char *buf;
    int size;
    TAILQ_HEAD(, ml_class) classes;
    TAILQ_HEAD(, ml_interest) interests;
    TAILQ_ENTRY(ml_client) link;
    int pad0;
};

struct ml_desc {
    int bus;
    int type;
    unsigned char busno;
    unsigned char devno;
    unsigned char hub_port;
    unsigned char hub_devno;
    unsigned vid;
    unsigned did;
    unsigned dclass;
    unsigned subclass;
    unsigned protocol;
    unsigned speed;
    char manufacturer[64];
    char product[64];
    char serial[64];
    char path[64];
    char dev[64];
    char part[10];
    unsigned capacity;
    int iface;
};

#define DCMD_ML_ENABLE_USB __DIOT(5, 1, int)
#define DCMD_ML_ENABLE_HISPEED __DIOT(5, 2, int)
#define DCMD_ML_GET_DESCRIPTORS __DIOTF(5, 3, struct ml_desc)
#define DCMD_ML_UNPLUG __DIOTF(5, 4, struct ml_desc)
#define DCMD_ML_CARD_INSERTED __DIOT(5, 5, struct ml_card_info)
#define DCMD_ML_CARD_REMOVED __DIOT(5, 6, struct ml_card_info)

struct ml_ctrl {
    int argc;
    char **argv;
    char *cfgfile;
    int chid;
    int nclients;
    int timestamps;
    char *str[3];
    unsigned mount_flags;
    int dev_ign_off;
    int hub_detect;
    int poll;
};

struct ml_attr {
    iofunc_attr_t attr;
    iofunc_notify_t notify[3];
    int net_ready;
    char *net_path;
    int dhcp;
    int net_pending;
    int net_free;
    unsigned char net_ignore;
    TAILQ_HEAD(ml_pendings, ml_pending) pending;
    unsigned char serial_ignore;
    int serial_free;
    unsigned char mtp_ignore;
    int pad0;
    unsigned char umass_ignore;
    int umass_free;
    int usb_ready;
    char *usb_path;
    int umass_ignored;
    int card_free;
    char *card_path;
    int pad1;
    unsigned char card_ignore;
    struct ml_ctrl ctrl;
};

struct ml_state {
    TAILQ_HEAD(ml_cfgs, ml_cfg) cfgs;
    TAILQ_HEAD(ml_devs, ml_dev) devs;
    int pad0;
    int verbosity;
    char *stack;
    char *prefix;
    unsigned flags;
    unsigned max_luns;
    struct usbd_connection *conn;
};

extern char *progname __asm__("d_08053854");
extern struct ml_drvopts *drvopts __asm__("d_08053858");
extern int terminate __asm__("d_0805385c");
extern unsigned serial_delay __asm__("d_08053860");
extern TAILQ_HEAD(ml_clients, ml_client) clients __asm__("d_08053998");
extern struct ml_state ml_state __asm__("d_08053868");
extern TAILQ_HEAD(ml_cards, ml_card) cards __asm__("d_080539a0");
extern usbd_connect_parm_t usb_parm __asm__("d_08053510");
extern char *dos_parts[] __asm__("d_0805322c");
extern char *qnx_parts[] __asm__("d_08053348");
extern char *dos_hidden_parts[] __asm__("d_0805337c");
extern char *bad_parts[] __asm__("d_08053470");
extern pthread_mutex_t massctrl_mutex __asm__("d_08053894");
extern struct ml_attr ml_attr __asm__("d_080538a0");
extern pthread_mutex_t dev_attr_mutex __asm__("d_080539a8");
extern resmgr_connect_funcs_t connect_funcs __asm__("d_080537c4");
extern resmgr_io_funcs_t io_funcs __asm__("d_080537e8");
extern unsigned char ms_os_signature[16] __asm__("d_080534dc");
extern iofunc_mount_t ml_mount __asm__("d_08053558");

int ml_log(int code, int severity, unsigned level, const char *fmt, ...) __asm__("FUN_08047308");
void cleanup(void) __asm__("FUN_080436e0");
void init_globals(void) __asm__("FUN_0804428c");
void parse_options(void) __asm__("FUN_080446b4");
void read_config(void) __asm__("FUN_08044654");
int check_prerequisites(void) __asm__("FUN_08046bd8");
int usb_connect(void) __asm__("FUN_080486dc");
int pulse_handler(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08046db8");
int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra) __asm__("FUN_080452f0");
int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080454b0");
int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080464b8");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08045060");
int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08045024");
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080465fc");

int add_mount(struct ml_dev *dev, int flags, const char *opts, const char *type, const char *path, int ro) __asm__("FUN_08049034");
int add_removal_event(struct ml_interest *n, struct ml_dev *dev) __asm__("FUN_08047004");
void report_event(int type, int sub, struct ml_dev *dev, int extra, const char *fmt, ...) __asm__("FUN_080471b8");
void stop_driver(pid_t pid) __asm__("FUN_08046aa4");
void ml_trigger_notify(int trig, int count, int index) __asm__("FUN_080487a4");
int start_device(struct ml_dev *dev) __asm__("FUN_0804af30");
int is_pfs_device(usbd_device_instance_t *inst, struct usbd_device *device) __asm__("FUN_0804d0f4");
void remove_mounts(struct ml_dev *dev) __asm__("FUN_080490ec");

struct ml_cfg *find_config(unsigned vendor, unsigned device, const char *type) __asm__("FUN_08048614");
char *spaces_to_commas(char *s) __asm__("FUN_08046a08");

int net_add_pending(struct ml_dev *dev) __asm__("FUN_0804bbb6");

int free_config(void) __asm__("FUN_08048698");
void ocb_free(struct ml_client *c) __asm__("FUN_08044e70");
void free_device(struct ml_dev *dev) __asm__("FUN_08046e7c");
void unmount_path(char *path) __asm__("FUN_08046a48");
void restart_ignored_devices(void) __asm__("FUN_0804b57c");
int remove_device_interests(struct ml_dev *dev) __asm__("FUN_0804a2fc");
struct ml_dev *find_device(usbd_device_instance_t *inst) __asm__("FUN_0804913c");
int umass_start_driver(struct ml_dev *dev) __asm__("FUN_08049a40");
int serial_start_driver(struct ml_dev *dev);
int serial_stop_driver(struct ml_dev *dev);
int pfs_start_driver(struct ml_dev *dev);
int pfs_stop_driver(struct ml_dev *dev);
int usb_net_mount(struct ml_dev *dev);
int usb_net_unmount(struct ml_dev *dev);
void get_strings(struct usbd_device *device, usbd_device_descriptor_t *ddesc, struct ml_dev *dev);
void get_topology(struct usbd_connection *conn, usbd_device_instance_t *inst, struct ml_dev *dev);

int hub_monitor(void) __asm__("FUN_08043db4");
int load_config(char *file) __asm__("FUN_08048034");
void free_interest(struct ml_interest *n) __asm__("FUN_08046f60");
int add_interest(struct ml_client *c, void *dev) __asm__("FUN_08047150");
const char *bus_name(int bus) __asm__("FUN_080473c0");
const char *type_name(int type) __asm__("FUN_08047438");
void process_data(char *buf, struct ml_client *c) __asm__("FUN_08047508");
int get_descriptors(struct ml_desc *desc) __asm__("FUN_08047be4");
int switch_usb_driver(int enable, int hcd) __asm__("FUN_08047e34");
int card_device_insertion(struct ml_card *card) __asm__("FUN_0804249c");
int card_device_removal(struct ml_card_info *info) __asm__("FUN_080426c4");
void usb_device_insertion(struct usbd_connection *conn, usbd_device_instance_t *inst);
void usb_device_removal(struct usbd_connection *conn, usbd_device_instance_t *inst);
struct ml_client *ocb_calloc(resmgr_context_t *ctp, struct ml_attr *attr) __asm__("FUN_0804531c");

#endif
