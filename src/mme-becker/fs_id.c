#include <alloca.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include "mmeint.h"

void *xml_find_node(void *doc, const char *path);
int xml_get_node_attr_value_string(void *node, const char *attr, char *buf, int *len);
int ixmlParseBufferEx(char *buf, void **doc);
const char *ixmlResultString(int rc);
void ixmlDocument_free(void *doc);
struct MD5Context {
    unsigned buf[4];
    unsigned bits[2];
    unsigned char in[64];
};

void MD5Init(struct MD5Context *ctx);
void MD5Update(struct MD5Context *ctx, const void *buf, unsigned len);
void MD5Final(unsigned char digest[16], struct MD5Context *ctx);
int fs_volume_get(const char *path, char *name, unsigned size, char flags);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);
int convertU16LEtoASCII(const unsigned char *in, unsigned inlen, char *out, unsigned outlen);

const char *wmpinfo_file = "WMPInfo.xml";
const char *wmpinfo_element = "DeviceInfo/WMP";
const char *wmpinfo_attr = "DeviceID";

static int wmpinfo_device_id_get(const char *path, char *id, size_t size)
{
    char raw[512];
    char uuid[256];
    int rc = -1;
    void *doc = NULL;
    int len;
    int fd;
    int err;
    off64_t fsize;
    void *node;
    char *p;

    while (1) {
        fd = open64(path, O_RDONLY);
        if (fd == -1)
            return -1;
        if ((fsize = lseek64(fd, 0, SEEK_END)) == -1)
            break;
        if ((int)lseek64(fd, 0, SEEK_SET) != 0) {
            rc = -1;
            break;
        }
        if (fsize > sizeof raw) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 159, 1, "File \"%s\" is larger than expected (%u bytes). Cannot use it.", path, (unsigned)fsize);
            rc = -1;
            break;
        }
        rc = read(fd, raw, fsize);
        if (rc != fsize) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 168, 1, "Unable to read contents of file \"%s\". Cannot use it.", path);
            rc = -1;
            break;
        }
        rc = convertU16LEtoASCII(raw, fsize, uuid, sizeof uuid);
        if (rc == -1) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 178, 1, "Error converting UUID to ASCII format.");
            break;
        }
        rc = -1;
        err = ixmlParseBufferEx(uuid, &doc);
        if (err != 0) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 190, 1, "Unable to parse \"%s\" as XML: %s.", uuid, ixmlResultString(err));
            break;
        }
        node = xml_find_node(doc, wmpinfo_element);
        if (node == NULL) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 197, 1, "Unable to find \"%s\" element.", wmpinfo_element);
            break;
        }
        len = sizeof raw;
        p = raw;
        rc = xml_get_node_attr_value_string(node, wmpinfo_attr, raw, &len);
        if (rc == -1) {
            MME_VLOG(0, 3, "wmpinfo_device_id_get", 210, 1, "\"%s\" attribute of \"%s\" not found.", wmpinfo_attr, wmpinfo_element);
            break;
        }
        MME_VLOG(4, 5, "wmpinfo_device_id_get", 214, 5, "Found UUID in \"%s\": \"%s\".", path, p);
        if (id != NULL && size != 0) {
            if (*p == '{') {
                p++;
                len -= 2;
            }
            memccpy(id, p, 0, min(size - 1, len));
            id[min(size - 1, len)] = '\0';
        }
        rc = 0;
        break;
    }
    if (fd != -1)
        close(fd);
    if (doc != NULL)
        ixmlDocument_free(doc);
    return rc;
}

static int generate_volume_id(const char *path, char *id, unsigned size)
{
    struct stat64 st;
    struct statvfs64 vfs;
    struct MD5Context ctx;
    unsigned char digest[16];
    char name[128];
    int fd;
    int rc;
    unsigned n;
    unsigned i;

    fd = open64(path, O_RDONLY);
    if (fd == -1)
        return -1;
    if ((rc = fstat64(fd, &st)) == -1 || (rc = fstatvfs64(fd, &vfs)) == -1) {
        close(fd);
        return rc;
    }
    close(fd);
    if (id == NULL || size == 0)
        return 0;
    n = (size - 1) >> 1;
    if (n > 16)
        n = 16;
    MD5Init(&ctx);
    rc = fs_volume_get(path, name, sizeof name, 1);
    if (rc >= 0) {
        MME_VLOG(4, 5, "generate_volume_id", 307, 5, "Name \"%s\" used in ID.", name);
        MD5Update(&ctx, name, strlen(name));
    }
    MD5Update(&ctx, &st.st_ino, 8);
    MD5Update(&ctx, &vfs.f_bsize, 4);
    MD5Update(&ctx, &vfs.f_blocks, 8);
    MD5Update(&ctx, vfs.f_basetype, strlen(vfs.f_basetype));
    if (strncmp(path, "/fs/sd", 6) == 0)
        MD5Update(&ctx, &vfs.f_bfree, 8);
    MD5Final(digest, &ctx);
    for (i = 0; i < n; i++)
        sprintf(id + i * 2, "%02hhX", digest[i]);
    if (size < 16 && verbose > 0)
        mme_log(3, "generate_volume_id", 333, 1, "Device ID length is %d bytes, but could return only %d bytes.", 16, (size - 1) >> 1);
    return 0;
}

int fs_dev_id_get(const char *path, char *id, unsigned size)
{
    int n;
    char *fname;

    if (path == NULL) {
        errno = EINVAL;
        return -1;
    }
    n = snprintf(NULL, 0, "%s/%s", path, wmpinfo_file);
    if (n == -1) {
        MME_VLOG(0, 3, "fs_dev_id_get", 385, 1, "Error creating name of file to check for UUID: %s (%d)", strerror(n), n);
    } else if ((fname = alloca(n + 1)) == NULL) {
        MME_VLOG(0, 3, "fs_dev_id_get", 395, 1, "Unable allocate space for UUID filename: %s (%d)", strerror(errno), errno);
    } else if ((n = snprintf(fname, n + 1, "%s/%s", path, wmpinfo_file)) == -1) {
        MME_VLOG(0, 3, "fs_dev_id_get", 406, 1, "Error creating name of file to check for UUID: %s (%d)", strerror(n), n);
    } else if (eaccess(fname, R_OK) != -1 && (n = wmpinfo_device_id_get(fname, id, size)) == 0) {
        return 0;
    }
    return generate_volume_id(path, id, size);
}

int fs_volume_get(const char *path, char *name, unsigned size, char flags)
{
    char full[4000];
    struct stat64 st;
    char *fname;
    int fd;
    int n;
    DIR *dir;
    struct dirent64 *de;
    int dflags;

    fname = alloca(strlen(path) + 35);
    if (fname == NULL) {
        MME_LOG(2, "fs_volume_get", 452, 0, "Could not allocate %d bytes of memory (%s) !", strlen(path) + 35, strerror(errno));
        return -1;
    }
    sprintf(fname, "%s%s", path, "/.info./volume");
    fd = open64(fname, O_RDONLY);
    if (fd == -1) {
        sprintf(fname, "%s%s", path, "/.info./LV_LogicalVolumeIdentifier");
        fd = open64(fname, O_RDONLY);
        if (fd == -1 && flags == 0)
            return -1;
    }
    if (fd != -1) {
        n = read(fd, name, size - 1);
        if (n == -1) {
            close(fd);
            return -1;
        }
        close(fd);
        name[n] = '\0';
        return 0;
    }
    dir = opendir(path);
    if (dir == NULL) {
        MME_LOG(2, "fs_volume_get", 487, 0, "Could not open %s to find the mediastore name", path);
        return -1;
    }
    dflags = dircntl(dir, D_GETFLAG);
    if (dflags == -1) {
        MME_VLOG(0, 3, "fs_volume_get", 494, 1, "Could not request stat information in dirent %s.  %s", path, strerror(errno));
    } else if (dircntl(dir, D_SETFLAG, dflags | D_FLAG_STAT) == -1) {
        MME_VLOG(0, 3, "fs_volume_get", 498, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
    }
    while ((de = readdir64(dir)) != NULL) {
        strcpy(full, path);
        strcat(full, "/");
        strcat(full, de->d_name);
        if (sync_stat(full, de, &st) == 0) {
            if (S_ISNAM(st.st_mode)) {
                if (de->d_name[0] == '=')
                    strncpy(name, de->d_name + 1, size);
                else
                    strncpy(name, de->d_name, size);
                closedir(dir);
                return 0;
            }
        } else {
            MME_LOG(2, "fs_volume_get", 516, 0, "Could not stat %s. (%s)", full, strerror(errno));
        }
    }
    MME_VLOG(0, 3, "fs_volume_get", 519, 1, "Could not find volume name in %s", path);
    closedir(dir);
    return -1;
}
