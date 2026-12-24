#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/stat.h>
#include "file_attr.h"
#include "mc_log.h"

typedef struct inodes {
    int version;
    int dbglvl;
    int multi;
    int st10;
    int st10_id;
    int aclines;
    int temic;
    int custom;
    int custom1;
} inodes_t;

file_attr_t *isodd_open(char *path, int sflag, file_attr_t *dir, int *err) __asm__("FUN_0804f600");

file_attr_t *isodd_open(char *path, int sflag, file_attr_t *dir, int *err)
{
    file_attr_t *attr = NULL;
    char buf[0x400];
    unsigned int mode = S_IFREG;
    char *name;
    int pos = 0;
    int depth = 0;
    int len = 0;
    int multi = 0;
    int announce = 0;
    unsigned int special = 0;
    conn_t *conn = dir->conn;
    int size;
    int ret;
    unsigned int ino;
    inodes_t *inodes;

    MC_DEBUG(0, 0x200, "isodd_open() file %s in %s (attr %08x, conn %08x)\n", path, conn->desc->name, dir, conn);
    *err = 0;
    size = strlen(path);
    if (size == 0) {
        *err = 0;
        return ((file_conn_t *)conn)->cwd;
    }
    if (size >= 0x400 - conn->desc->f10) {
        *err = ENAMETOOLONG;
    } else {
        name = path;
        *err = attr_list_lock((file_conn_t *)conn);
        while (*err == 0) {
            inodes = (inodes_t *)&conn->fbc;

            if (*path == '\0') {
                attr = attr_list_find((file_conn_t *)conn, name, &mode, err);
                if (attr == NULL) {
                    attr = io_attr_calloc();
                    if (attr == NULL) {
                        *err = ENOMEM;
                        break;
                    }
                    attr->conn = conn;
                    if (mode & S_IFDIR)
                        ret = io_attr_init(attr, name, mode | 0777);
                    else
                        ret = io_attr_init(attr, name, mode | 0222);
                    if (ret != 0) {
                        *err = ENOMEM;
                        break;
                    }
                    attr->conn = conn;
                    attr->attr.mount = dir->attr.mount;
                    if (mc_scope & 0x200)
                        len += snprintf(buf + len, sizeof(buf) - len, "\tnew file \"%s\", ino %08x, mode %08o\n", name,
                                        (int)attr->attr.inode, attr->attr.mode);
                    if (depth == 1) {
                        if (strcmp(name, "navi") == 0) {
                            multi = 1;
                            announce = 1;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "trace") == 0) {
                            special = 0x54000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "st10") == 0) {
                            special = 0x55000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "frame") == 0) {
                            special = 0x56000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "temic") == 0) {
                            special = 0x57000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "dsp") == 0) {
                            special = 0x58000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "custom") == 0) {
                            special = 0x59000000;
                            mode = S_IFDIR;
                        } else if (strcmp(name, "version") == 0) {
                            conn->fbc = attr->f60 = attr->attr.inode;
                            attr->attr.mode = S_IFREG | 0444;
                            if (mc_scope & 0x200)
                                snprintf(buf + len, sizeof(buf) - len, "\t(version file)");
                            break;
                        }
                    } else if (multi != 0) {
                        if (isalnum(*name) && name[1] == '\0') {
                            if (mc_scope & 0x200)
                                len += snprintf(buf + len, sizeof(buf) - len, "\t(Multiconsole file)");
                            if (*attr->name == 'D' || (*attr->name >= 'T' && *attr->name <= 'Z') ||
                                *attr->name == 'L' || *attr->name == 'E' || *attr->name == 'R') {
                                attr->f5c = 0x80;
                                attr->attr.mode = S_IFREG;
                                if (mc_scope & 0x200)
                                    len += snprintf(buf + len, sizeof(buf) - len, "\t(reserved file)");
                            } else {
                                attr->attr.mode = S_IFREG | 0666;
                            }
                            attr->f60 = *attr->name << 24;
                            attr->attr.inode |= (ino = *name << 24);
                        } else {
                            multi = 0;
                        }
                    } else if (special) {
                        if (name[0] == '0' && name[1] == '\0') {
                            attr->attr.mode = S_IFREG | 0666;
                            attr->f60 = special;
                            attr->attr.inode |= special;
                            if (special == 0x55000000)
                                inodes->st10 = attr->attr.inode;
                            else if (special == 0x59000000)
                                inodes->custom = attr->attr.inode;
                            if (mc_scope & 0x200)
                                len += snprintf(buf + len, sizeof(buf) - len,
                                                "\tis special dir file (0%08x), chid %08x, ino %08x\n", *attr->name,
                                                attr->f60, (int)attr->attr.inode);
                        } else {
                            if (special == 0x55000000 && strcmp(name, "id") == 0) {
                                inodes->st10_id = attr->attr.inode |= 0x55000000;
                            }
                            if (special == 0x59000000) {
                                if (name[0] == '1' && name[1] == '\0') {
                                    attr->attr.mode = S_IFREG | 0666;
                                    attr->attr.inode |= 0x5a000000;
                                    inodes->custom1 = attr->attr.inode;
                                } else {
                                    special = 0;
                                }
                            }
                            if (special == 0x57000000) {
                                if (name[0] == '1' && name[1] == '\0') {
                                    attr->attr.mode = S_IFREG | 0666;
                                    attr->attr.inode |= 0x52000000;
                                    inodes->temic = attr->attr.inode;
                                } else {
                                    attr->attr.mode = S_IFREG | 0222;
                                    special = 0;
                                }
                            }
                        }
                    }
                    if (mode & S_IFDIR) {
                        attr->attr.mode = mode | 0777;
                        attr->attr.inode |= special;
                    }
                    list_add_sub((file_conn_t *)conn, ((file_conn_t *)conn)->cwd, attr);
                    if (mode & S_IFREG) {
                        if (multi == 0) {
                            ino = attr->attr.inode;
                            if ((ino & 0xff000000) != 0)
                                attr->f60 = ino;
                            else
                                attr->f60 = attr->attr.inode = ino | 0x44000000;
                            len += snprintf(buf + len, sizeof(buf) - len, "\t\tAnnouncing new file\n");
                            if (announce == 1) {
                                if (strcmp(name, "dbglvl") == 0) {
                                    inodes->dbglvl = attr->f60;
                                    attr->attr.mode = S_IFREG | 0444;
                                    if (mc_scope & 0x200)
                                        snprintf(buf + len, sizeof(buf) - len, "\t(dbglvl file)");
                                } else if (strcmp(name, "multi") == 0) {
                                    if ((unsigned int)attr->attr.inode & 0x44000000) {
                                        attr->attr.inode ^= 0x44000000;
                                        attr->f60 = attr->attr.inode;
                                    }
                                    inodes->multi = attr->f60;
                                    if (mc_scope & 0x200)
                                        snprintf(buf + len, sizeof(buf) - len, "\t(multi file)");
                                } else if (strcmp(name, "intern_aclines") == 0) {
                                    inodes->aclines = attr->f60;
                                    if (mc_scope & 0x200)
                                        snprintf(buf + len, sizeof(buf) - len, "\t(acline file)");
                                }
                            }
                        }
                        break;
                    }
                } else {
                    len += snprintf(buf + len, sizeof(buf) - len, "\n\tfile exist\n");
                    if (depth == 1) {
                        if (mode & S_IFDIR) {
                            special = attr->attr.inode & 0xff000000;
                            if (special == 0 && (attr->attr.inode & 0x44000000) == 0) {
                                multi = 1;
                                announce = 1;
                            }
                            if (*err == EISDIR)
                                *err = 0;
                        }
                    } else {
                        multi = 0;
                    }
                    if (mode & S_IFREG)
                        break;
                }
                if (pos == size)
                    break;
                name = ++path;
                pos++;
                continue;
            }
            if (*path == '/') {
                mode = S_IFDIR;
                *path = '\0';
                depth++;
            } else {
                pos++;
                path++;
                if (*path == '\0') {
                    mode = S_IFREG;
                    depth++;
                }
            }
        }
        MC_DEBUG(3, 0x200, "%s\np_attr %08x, err %d\n", buf, attr, *err);
        if (attr == NULL || *err != 0) {
            *err = ENOENT;
            attr_list_unlock((file_conn_t *)conn);
        } else {
            if (mode & S_IFDIR)
                attr->attr.mode |= S_IFDIR | 0777;
            iofunc_attr_lock(&attr->attr);
            attr_list_unlock((file_conn_t *)conn);
            return attr;
        }
    }
    return NULL;
}
