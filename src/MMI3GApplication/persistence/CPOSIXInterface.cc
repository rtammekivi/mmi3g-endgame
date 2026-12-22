/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc strdup=0x0804b698 iofunc_attr_init=0x08049520 pthread_mutex_init=0x0804cbb4 free=0x0805e7a0 __get_errno_ptr=0x0804acc0 */
#include "CPOSIXInterface.h"

extern "C" {
void *memset(void *, int, unsigned);
char *strdup(const char *);
void iofunc_attr_init(iofunc_attr_t *, int, iofunc_attr_t *, void *);
int pthread_mutex_init(pthread_mutex_t *, const void *);
void free(void *);
int *__get_errno_ptr();
}

#define errno (*__get_errno_ptr())

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
extern char *defaultNodeName __asm__("d_09a379ac");
extern const char sFile[] __asm__("s_0954b46c");

enum { EINVAL = 22 };

int CPOSIXInterface::initNode(CPOSIXNode *node, CPOSIXMount *mount, int mode, const char *name, const char *path)
{
    int valid = node && mount;
    if (valid) {
        memset(node, 0, sizeof(CPOSIXNode));
        iofunc_attr_init(&node->m_attr, mode, 0, 0);
        node->m_attr.mount = &m_mountFunctions;
        if (name) {
            char *copy = strdup(name);
            if (!copy) {
                hbAssertFailed(264, sFile);
                return -1;
            }
            node->m_name = copy;
        } else {
            node->m_name = defaultNodeName;
        }
        if (path) {
            char *copy = strdup(path);
            if (!copy) {
                hbAssertFailed(279, sFile);
                return -1;
            }
            node->m_path = copy;
        } else {
            node->m_path = defaultNodeName;
        }
        int error = pthread_mutex_init(&node->m_mutex, 0);
        if (error) {
            if (node->m_name) {
                free(node->m_name);
                node->m_name = 0;
            }
            errno = error;
            return -1;
        }
        node->m_mount = mount;
        node->m_listed = false;
        node->m_attr.inode = mount->nextInode();
    }
    return 0;
}

CPOSIXNode *CPOSIXInterface::createNode(CPOSIXMount *mount, CPOSIXNode *parent, const char *name, const char *path,
                                        int mode)
{
    if (!mount) {
        hbAssertFailed(207, sFile);
        errno = EINVAL;
        return 0;
    }
    if (!name) {
        hbAssertFailed(208, sFile);
        errno = EINVAL;
        return 0;
    }
    if (!parent)
        parent = &mount->m_root;
    CPOSIXNode *node = (CPOSIXNode *)hbMalloc(sizeof(CPOSIXNode));
    if (!node) {
        hbAssertFailed(216, sFile);
        return 0;
    }
    if (initNode(node, mount, mode, name, path) == -1) {
        free(node);
        return 0;
    }
    node->m_parent = parent;
    node->m_mount = mount;
    if (lock(mount, parent) == -1) {
        destroyNode(node);
        free(node);
        return 0;
    }
    node->m_next = parent->m_children;
    parent->m_children = node;
    ++parent->m_attr.nbytes;
    parent->m_listed = false;
    unlock(mount, parent);
    return node;
}
