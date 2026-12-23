#ifndef CPOSIXINTERFACE_H
#define CPOSIXINTERFACE_H

#pragma interface

#include "CHBString.h"

struct iofunc_mount_t;
struct pthread_mutex_t {
    int m_0[2];
};

struct iofunc_attr_t {
    const void *mount;
    int m_4[9];
    long long nbytes __attribute__((aligned(4)));
    int m_48[10];
    unsigned inode;
    int m_92[6];
};

struct CPOSIXMount;

struct CPOSIXNode {
    iofunc_attr_t m_attr;
    CPOSIXNode *m_children;
    int m_120[2];
    bool m_listed;
    pthread_mutex_t m_mutex;
    CPOSIXMount *m_mount;
    CPOSIXNode *m_next;
    CPOSIXNode *m_parent;
    char *m_name;
    char *m_path;
};

struct CPOSIXMount {
    int m_0[2];
    CPOSIXNode m_root;

    unsigned nextInode() __asm__("FUN_08518200");
};

class CPOSIXInterface {
public:
    CPOSIXMount *mount() { return &m_mount; }
    CPOSIXNode *root() { return &m_mount.m_root; }
    int lock(CPOSIXMount *mount, CPOSIXNode *node) __asm__("FUN_085186d8");
    int unlock(CPOSIXMount *mount, CPOSIXNode *node) __asm__("FUN_0851874c");
    int destroyNode(CPOSIXNode *node) __asm__("FUN_085187a0");
    int initNode(CPOSIXNode *node, CPOSIXMount *mount, int mode, const char *name, const char *path)
        __asm__("FUN_08518808");
    CPOSIXNode *createNode(CPOSIXMount *mount, CPOSIXNode *parent, const char *name, const char *path, int mode)
        __asm__("FUN_08518938");

    CPOSIXMount m_mount;

private:
    int m_168[50];
    int m_mountFunctions;
};

#endif
