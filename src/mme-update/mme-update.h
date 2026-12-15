#ifndef MME_UPDATE_H
#define MME_UPDATE_H

#include <sys/queue.h>

typedef struct qdb_hdl qdb_hdl_t;

qdb_hdl_t *qdb_connect(const char *dbname, int flags);
int qdb_statement(qdb_hdl_t *db, const char *format, ...);

struct device {
    char pad[12];
    unsigned vendor;
    unsigned product_id;
    char pad2[16];
    char manufacturer[64];
    char product[64];
    char serialnumber[64];
    char mountpath[64];
    char devicepath[84];
};

struct link_entry {
    TAILQ_ENTRY(link_entry) link;
    char path[50];
    char target[50];
};

extern int mode;
extern int use_qdb;
extern char *exclude;
extern int exclude_set;
extern unsigned usb_links;
extern unsigned sd_links;
extern unsigned sd0_links;
extern unsigned sd1_links;
extern char *progname;
extern unsigned max_sd0_links;
extern qdb_hdl_t *db;
extern char *signature;
extern unsigned max_sd1_links;
extern unsigned max_usb_links;
extern unsigned max_sd_links;
extern int fd;

int update_device(int action, struct device *dev);
int parse_options(int argc, char *argv[]);
void init_link_map(void);
struct link_entry *add_to_link_map(const char *path, const char *target);
struct link_entry *remove_from_link_map(const char *target);
void link_created(const char *path, const char *target, unsigned *count);
void link_removed(const char *path, unsigned *count);
int not_in_link_map(const char *path);
int make_symlink(const char *path, const char *target);
int remove_symlink(const char *path);
int handle_usb(int insert, struct device *dev);
int handle_sdcard(int insert, struct device *dev);

#endif
