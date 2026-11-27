#include <alloca.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/dcmd_blk.h>
#include "mmeint.h"
#include "xml.h"

struct msx_session {
    uint64_t msid;
    DIR *dir;
    int nfiles;
    int skip;
    unsigned offset;
    char path[4000];
    char *base;
    int padfbc;
};

struct msx_ops {
    const char *name;
    int version;
    int (*init)(void);
    int (*term)(void);
    int (*probe)(const char *mountpath, int *rating);
    int (*start)(void *hdl, const char *path, uint64_t msid);
    int (*end)(void *hdl, int id);
    int (*count)(void *hdl, int id);
    int (*seek)(void *hdl, int id, unsigned offset);
    int (*get)(void *hdl, int id, int *isdir, char *buf, size_t size);
};

extern struct msx_session ipod_sessions[4] __asm__("d_0822ea08");
static char ipod_show_all = 0;

int mme_ms_mountpath_get(uint64_t msid, char *buf, int size);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);

static struct msx_session *ipod_session_find(unsigned id)
{
    if (id > 3) {
        MME_LOG(2, "session_find", 75, 0, "Request for invalid session ID of %d.", id);
        return NULL;
    }
    if (ipod_sessions[id].msid == 0) {
        MME_LOG(2, "session_find", 79, 0, "Session with ID %d is not valid.", id);
        return NULL;
    }
    return &ipod_sessions[id];
}

static int ipod_init(void)
{
    void *e;

    memset(ipod_sessions, 0, sizeof ipod_sessions);
    e = conf_get_element("Explore/MSX");
    if (e)
        conf_get_bool_from_element_attr(e, "ipod", "show_all", &ipod_show_all, 0);
    MME_VLOG(3, 5, "init", 109, 4, "Initialized ipod msx.");
    return 0;
}

static int ipod_term(void)
{
    return 0;
}

static int ipod_probe(const char *mountpath, int *rating)
{
    char path[4000];
    struct xml_node *doc;
    char *dev;

    doc = xmlcreate();
    if (doc == NULL) {
        MME_LOG(2, "probe", 157, 0, "Unable to create empty XML document.");
        return -1;
    }
    sprintf(path, "%s/.FS_info./info.xml", mountpath);
    if (xmlload(doc, path) == -1) {
        xmldestroy(doc);
        *rating = 0;
        return 0;
    }
    dev = xmlgetdocfield(doc, "media/device");
    if (dev == NULL) {
        xmldestroy(doc);
        *rating = 0;
        return 0;
    }
    if (strcmp("iPod", dev) == 0) {
        xmldestroy(doc);
        *rating = 80;
        return 0;
    }
    *rating = 0;
    if (doc)
        xmldestroy(doc);
    return 0;
}

static int ipod_session_close(struct msx_session *s)
{
    if (s->dir)
        closedir(s->dir);
    memset(s, 0, sizeof *s);
    return 0;
}

static int ipod_session_init(struct msx_session *s, const char *path, uint64_t msid)
{
    int len;
    char *mp;
    int fd;

    s->msid = msid;
    len = mme_ms_mountpath_get(msid, NULL, 0);
    if (len == -1) {
        MME_LOG(2, "session_init", 212, 0, "No mountpath found for media store %llu.", msid);
        return -1;
    }
    mp = alloca(len);
    if (mp == NULL) {
        MME_LOG(2, "session_init", 217, 0, "Unable to allocate space for mountpath.");
        return -1;
    }
    len = mme_ms_mountpath_get(msid, mp, len);
    if (len == -1)
        return -1;
    if (*path != '\0') {
        if (*path == '/')
            path++;
        snprintf(s->path, sizeof s->path, "%s/%s", mp, path);
    } else {
        snprintf(s->path, sizeof s->path, "%s", mp);
    }
    s->base = s->path + strlen(mp);
    MME_VLOG(3, 5, "session_init", 236, 4, "Opening session for full path \"%s\" (base path is \"%s\").", s->path, s->base);
    s->dir = opendir(s->path);
    if (s->dir == NULL) {
        MME_VLOG(-1, 3, "session_init", 240, 0, "Unable to open folder \"%s\": %s (%d).", s->path, strerror(errno), errno);
        ipod_session_close(s);
        return -1;
    }
    dircntl(s->dir, D_SETFLAG, (dircntl(s->dir, D_GETFLAG) & ~D_FLAG_FILTER) | D_FLAG_STAT);
    fd = open64(s->path, O_RDONLY);
    if (fd == -1) {
        if (verbose >= 0)
            MME_LOG(3, "session_init", 250, 0, "Unable to open path \"%s\": %s (%d).", s->path, strerror(errno), errno);
        ipod_session_close(s);
        return -1;
    }
    if (devctl(fd, 0x216, NULL, 0, &s->nfiles) == 0) {
        s->skip = 2;
        if (*path == '\0' && !ipod_show_all)
            s->skip = 3;
        MME_VLOG(3, 5, "session_init", 263, 4, "Path \"%s\" has %d usable entries.", s->path, s->nfiles - s->skip);
    }
    close(fd);
    return 0;
}

static int ipod_start(void *hdl, const char *path, uint64_t msid)
{
    struct msx_session *s = NULL;
    int i;

    for (i = 0; i < 4; i++) {
        if (ipod_sessions[i].msid == 0) {
            s = &ipod_sessions[i];
            break;
        }
    }
    if (s != NULL) {
        if (ipod_session_init(s, path, msid) == -1)
            return -1;
        MME_VLOG(3, 5, "start", 315, 4, "Starting session with ID %d.", i);
        return i;
    }
    MME_LOG(2, "start", 318, 0, "Too many sessions in use.");
    return -1;
}

static int ipod_end(void *hdl, int id)
{
    struct msx_session *s;

    s = ipod_session_find(id);
    if (s == NULL)
        return -1;
    MME_VLOG(3, 5, "end", 344, 4, "Ending session with ID %d.", id);
    return ipod_session_close(s);
}

static int ipod_count(void *hdl, int id)
{
    struct msx_session *s;

    s = ipod_session_find(id);
    if (s == NULL)
        return -1;
    return s->nfiles - s->skip;
}

static int ipod_skip(const char *base, const char *name)
{
    if (name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0')))
        return 1;
    if (*base == '\0' && !ipod_show_all && name[0] == '.')
        return 1;
    return 0;
}

static int ipod_seek(void *hdl, int id, unsigned offset)
{
    struct msx_session *s;
    struct dirent64 *de;

    s = ipod_session_find(id);
    if (s == NULL)
        return -1;
    MME_VLOG(3, 5, "seek", 422, 4, "Setting offset to %u for session on media store %llu (at %d).", offset, s->msid, s->offset);
    if (offset < s->offset) {
        s->offset = 0;
        rewinddir(s->dir);
    }
    while (offset > s->offset) {
        do {
            de = readdir64(s->dir);
            if (de == NULL) {
                MME_VLOG(3, 5, "seek", 439, 4, "No more elements in \"%s\",", s->path);
                return -1;
            }
        } while (ipod_skip(s->base, de->d_name));
        s->offset++;
    }
    MME_VLOG(3, 5, "seek", 447, 4, "Set offset to %u for session on media store %llu.", offset, s->msid);
    return 0;
}

static int ipod_get(void *hdl, int id, int *isdir, char *buf, size_t size)
{
    struct stat64 st;
    struct msx_session *s;
    struct dirent64 *de;
    char *p;
    int n;

    s = ipod_session_find(id);
    if (s == NULL) {
        errno = EINVAL;
        return -1;
    }
    do {
        de = readdir64(s->dir);
        if (de == NULL) {
            MME_VLOG(3, 5, "get", 483, 4, "No more elements in \"%s\",", s->path);
            errno = ENODATA;
            return -1;
        }
    } while (ipod_skip(s->base, de->d_name));
    s->offset++;
    if (*s->base != '\0')
        n = snprintf(buf, size, "%s/%s", s->base, de->d_name);
    else
        n = snprintf(buf, size, "/%s", de->d_name);
    if (n < 0) {
        MME_LOG(2, "get", 500, 0, "Error creating entity name.");
        errno = ENOMEM;
        return -1;
    }
    if (n > size - 1) {
        MME_LOG(2, "get", 505, 0, "Buffer length too short for entity name.");
        errno = EINVAL;
        return -1;
    }
    p = s->base + strlen(s->base);
    sprintf(p, "/%s", de->d_name);
    MME_VLOG(3, 5, "get", 516, 4, "Getting information for element \"%s\".", s->path);
    if (sync_stat(s->path, de, &st) == -1) {
        MME_LOG(2, "get", 520, 0, "Unable to get stat for \"%s\": %s (%d).", s->path, strerror(errno), errno);
        *p = '\0';
        return -1;
    }
    *isdir = 0;
    if (S_ISDIR(st.st_mode))
        *isdir = 1;
    n = strlen(buf) + 1;
    *p = '\0';
    return n;
}

const struct msx_ops mme_msx_ipod = {"ipod", 1, ipod_init, ipod_term, ipod_probe, ipod_start, ipod_end, ipod_count, ipod_seek, ipod_get};
