#include "pss.h"

struct io_handle;

struct io_ops {
    struct io_handle *(*open)(const char *path, void *config);
    int (*close)(struct io_handle *h);
    int (*read)(struct io_handle *h, void *buf, int n);
    int (*write)(struct io_handle *h, void *msg, int flags);
};

struct io_handle {
    struct io_ops *ops;
};

struct io_node {
    const char *name;
    int type;
    struct io_node *child;
    struct io_ops *ops;
};

extern struct io_node io_root[] __asm__("d_083b69fc");

int strcmp(const char *a, const char *b) __asm__("FUN_08048508");
int printf(const char *fmt, ...) __asm__("FUN_080469cc");
struct io_node *io_findNode(struct io_node *node, const char *name) __asm__("FUN_081d7fac");
const char *io_nextComponent(char *buf, const char *path) __asm__("FUN_081d7fe4");
