#ifndef MME_UPDATE_H
#define MME_UPDATE_H

typedef struct qdb_hdl qdb_hdl_t;

qdb_hdl_t *qdb_connect(const char *dbname, int flags);
int qdb_statement(qdb_hdl_t *db, const char *format, ...);

struct device {
    char pad[36];
    char manufacturer[64];
    char product[64];
    char serialnumber[64];
    char mountpath[64];
    char devicepath[84];
};

extern int mode;
extern int use_qdb __asm__("d_0804a458");
extern char *exclude __asm__("d_0804a45c");
extern int exclude_set __asm__("d_0804a460");
extern char *progname __asm__("d_0804a47c");
extern int g_480 __asm__("d_0804a480");
extern qdb_hdl_t *db __asm__("d_0804a48c");
extern char *signature __asm__("d_0804a494");
extern int g_498 __asm__("d_0804a498");
extern int g_49c __asm__("d_0804a49c");
extern int g_4a0 __asm__("d_0804a4a0");
extern int fd __asm__("d_0804a4a4");

int update_device(int action, struct device *dev);
int parse_options(int argc, char *argv[]);
void init_link_map(void);
int make_symlink(const char *path, const char *target);
int remove_symlink(const char *path);
int handle_usb(int insert, struct device *dev) __asm__("FUN_08043b58");
int handle_sdcard(int insert, struct device *dev) __asm__("FUN_0804362c");

#endif
