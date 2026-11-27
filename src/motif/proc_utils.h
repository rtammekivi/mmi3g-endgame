#ifndef PROC_UTILS_H
#define PROC_UTILS_H

#include <sys/types.h>
#include <stdint.h>

struct so_entry {
    uint64_t vaddr;
    char name[256];
};

struct bt_info {
    unsigned id;
    int fatal;
    unsigned reserved;
    unsigned code;
    void *addr;
    void *data;
};

int getFreeMem(void);
uint64_t getTotalMem(void);
char *get_name_for_pid(pid_t pid, int verbose);
int get_pid_for_name(char *name, int verbose);
unsigned crc32(const char *buf, unsigned len);
int get_so_info(pid_t pid, int *num, struct so_entry **list);
int so_string(pid_t pid, char *buf, unsigned size);
void print_so_fd(int fd, char *name, pid_t pid);
void print_so(char *name, pid_t pid);
void backtrace_fd(int fd, unsigned func, unsigned ret, int skip, struct bt_info *info, unsigned stack);
void backtrace(unsigned func, unsigned ret, int skip, struct bt_info *info, unsigned stack);
int get_num_threads(pid_t pid, int *last);
char *get_thread_name(pid_t pid, int tid);
int get_thread_names(pid_t pid, char **names, int max);

#endif
