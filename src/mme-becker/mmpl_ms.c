#include "mmeint.h"

struct mme_db {
    void *hdl;
    int pad[6];
    int stmt[347];
};

struct ms_ident {
    const char *path;
    int slottype;
};

struct mss_plugin {
    const char *name;
    int pad;
    int (*init)(struct mme_db *db);
    int (*rate)(struct mme_db *db, struct ms_ident *info, int **prio);
    int (*getid)(struct mme_db *db, const char *path, char *id, int len);
};

struct mss_caps_plugin {
    int pad[8];
    int (*capabilities)(struct mme_db *db, uint64_t msid, uint64_t *caps);
};

struct browser_plugin {
    int pad[4];
    int (*capabilities)(struct mme_db *db, uint64_t msid, uint64_t *caps);
};

extern struct mss_plugin *msstable[];
extern struct browser_plugin *browserstable[];

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int mmpl_ms_getslottypebypath(struct mme_db *db, const char *path);
int qdb_statement(void *hdl, const char *fmt, ...);
int mmpl_ms_getstoragetype(struct mme_db *db, uint64_t msid);
struct mss_caps_plugin *getMssPluginByMsid(struct mme_db *db, uint64_t msid);
int getBrowserPluginIndex(struct mme_db *db, int stype, uint64_t msid);
int ms_state_get(struct mme_db *db, uint64_t msid);

int mmpl_ms_getident(struct mme_db *db, const char *path, int *type, char *name, int namelen, char *id, int idlen)
{
    int bestval = 0;
    int best = 0;
    int bestidx = 0;
    struct ms_ident info = { 0 };
    int prio;
    int *pp = NULL;
    int i;
    int r;

    prio = 0;
    info.path = path;
    info.slottype = mmpl_ms_getslottypebypath(db, path);
    pp = &prio;
    for (i = 0; msstable[i] != NULL; i++) {
        if (msstable[i]->rate != NULL) {
            r = msstable[i]->rate(db, &info, &pp);
            MME_VLOG(2, 5, "mmpl_ms_getident", 628, 3, "MSS '%s' rated \"%s\" %d (current is %d).", msstable[i]->name, path, r, best);
            if (r > best) {
                best = r;
                bestval = prio;
                bestidx = i;
            }
        }
    }
    if (bestval <= 0) {
        errno = ENOTSUP;
        return -1;
    }
    *type = bestval;
    if (name != NULL)
        strncpy(name, msstable[bestidx]->name, namelen);
    if (msstable[bestidx]->getid == NULL) {
        MME_LOG(2, "mmpl_ms_getident", 647, 0, "Invalid plugin \"%s\"; has no ID function.", msstable[bestidx]->name ? msstable[bestidx]->name : "<no name>");
        return -1;
    }
    if (msstable[bestidx]->getid(db, path, id, idlen) == -1) {
        MME_LOG(2, "mmpl_ms_getident", 655, 0, "Plugin \"%s\" failed to get ID for \"%s\".", msstable[bestidx]->name ? msstable[bestidx]->name : "<no name>", path);
        return -1;
    }
    id[idlen - 1] = '\0';
    return 1;
}

uint64_t mmpl_ms_getid_byident(struct mme_db *db, int type, const char *ident)
{
    struct sql_arg args[2];
    void *res;
    uint64_t msid;

    if (type == 0) {
        errno = EINVAL;
    } else if (strlen(ident) == 0) {
        errno = EINVAL;
    } else {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = type;
        args[0].len = 8;
        args[0].data = &args[0].value;
        args[1].idx = 2;
        args[1].type = 3;
        args[1].len = strlen(ident);
        args[1].data = (void *)ident;
        if (sql_exec(db, 46, "SELECT msid FROM mediastores where storage_type=?1 AND identifier=?2 LIMIT 1;", args, 2, &res) != -1) {
            if (qdb_rows(res) > 0) {
                msid = *(uint64_t *)qdb_cell(res, 0, 0);
                qdb_freeresult(res);
                return msid;
            }
            qdb_freeresult(res);
            errno = 61;
        }
    }
    return 0;
}

uint64_t mmpl_ms_getmsid_byslot(struct mme_db *db, const char *mountpath, uint64_t slot)
{
    struct sql_arg args[2];
    uint64_t msid = -1;
    void *res = NULL;

    if (db != NULL && mountpath != NULL) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &slot;
        args[1].idx = 2;
        args[1].type = 3;
        args[1].len = strlen(mountpath);
        args[1].data = (void *)mountpath;
        if (sql_exec(db, 47, "SELECT msid  FROM mediastores WHERE mountpath=?2   AND slot=?1   AND available=1 LIMIT 1;", args, 2, &res) == -1)
            return msid;
        if (qdb_rows(res) <= 0) {
            errno = 61;
            qdb_freeresult(res);
            return -1;
        }
        msid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    }
    return msid;
}

int mmpl_ms_getmountpath_bymsid(struct mme_db *db, uint64_t msid, char *buf, int len)
{
    struct sql_arg arg;
    int rc = -1;
    void *res = NULL;

    if (db != NULL && buf != NULL && len != 0) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &msid;
        rc = sql_exec(db, 48, "SELECT mountpath FROM mediastores WHERE msid=?1 LIMIT 1;", &arg, 1, &res);
        if (rc == -1)
            return -1;
        if (qdb_rows(res) <= 0) {
            MME_LOG(2, "mmpl_ms_getmountpath_bymsid", 770, 0, "Mountpath doesn't exist for msid %llu", msid);
            qdb_freeresult(res);
            return -1;
        }
        strncpy(buf, qdb_cell(res, 0, 0), len);
        buf[len - 1] = '\0';
        qdb_freeresult(res);
        rc = 1;
    } else {
        errno = EINVAL;
    }
    return rc;
}

int mmpl_get_basepath_byfolderid(struct mme_db *db, uint64_t folderid, char *buf, int len)
{
    struct sql_arg arg;
    int rc = -1;
    void *res = NULL;

    if (db != NULL && buf != NULL && len != 0) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &folderid;
        rc = sql_exec(db, 49, "SELECT basepath FROM folders WHERE folderid=?1 LIMIT 1;", &arg, 1, &res);
        if (rc != -1) {
            if (qdb_rows(res) <= 0) {
                qdb_freeresult(res);
                rc = -1;
            } else {
                strncpy(buf, qdb_cell(res, 0, 0), len);
                buf[len - 1] = '\0';
                qdb_freeresult(res);
                rc = 1;
            }
        }
    }
    return rc;
}

int mmpl_ms_updateCapabilities(struct mme_db *db, uint64_t msid, uint64_t *out)
{
    uint64_t c;
    uint64_t caps = 0;
    int type;
    struct mss_caps_plugin *p;
    int i;

    type = mmpl_ms_getstoragetype(db, msid);
    p = getMssPluginByMsid(db, msid);
    if (p == NULL || p->capabilities == NULL) {
        MME_VLOG(0, 3, "mmpl_ms_updateCapabilities", 842, 1, "No suitable synchronizer found for msid=%llu with storage_type %d.", msid, type);
    } else {
        c = 0;
        if (p->capabilities != NULL) {
            p->capabilities(db, msid, &c);
            caps |= c & 0x0fffffff;
        }
    }
    i = getBrowserPluginIndex(db, type, msid);
    if (i == -1) {
        MME_VLOG(0, 3, "mmpl_ms_updateCapabilities", 854, 1, "No suitable browser plugin found for msid=%lld", msid);
    } else {
        c = 0;
        browserstable[i]->capabilities(db, msid, &c);
        caps |= c & 0xf0000000;
    }
    if (out != NULL)
        *out = caps;
    if (qdb_statement(db->hdl, "UPDATE mediastores SET capabilities=%lld WHERE msid=%lld;", caps, msid) == -1) {
        MME_LOG(2, "mmpl_ms_updateCapabilities", 870, 0, "Could not update mediastores table with capabilities");
        return -1;
    }
    return 1;
}

int mmpl_ms_isavailable(struct mme_db *db, uint64_t msid)
{
    int s;

    s = ms_state_get(db, msid);
    if (s == 3)
        return 1;
    return s == 2;
}

int mmpl_ms_isactive(struct mme_db *db, uint64_t msid)
{
    return ms_state_get(db, msid) == 3;
}
