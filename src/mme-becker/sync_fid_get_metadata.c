#include "sync.h"

int sync_fid_get_metadata(void *db, uint64_t fid, struct md *md, uint64_t *msid)
{
    char ext[32];
    struct sql_arg arg;
    char xml[4000];
    void *res;
    void *mres;
    char *path;
    char *mountpath;
    int type;
    void *mss;
    struct mds_plugin *mds;
    int rc;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 28, "SELECT  (SELECT mountpath FROM mediastores WHERE msid=(SELECT msid FROM library WHERE fid=?1)) ||   (SELECT basepath FROM folders WHERE folderid=(SELECT folderid FROM library WHERE fid=?1)) ||   filename AS filename,  msid,  (SELECT storage_type FROM mediastores WHERE msid=(SELECT msid FROM LIBRARY WHERE fid=?1)),  (SELECT mssname FROM mediastores WHERE msid=(SELECT msid FROM LIBRARY WHERE fid=?1)) FROM library  WHERE fid=?1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "sync_fid_get_metadata", 3141, 0, "Could not get information about fid %lld to sync immediately", fid);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "sync_fid_get_metadata", 3147, 0, "Could not get information about fid %lld to sync immediately", fid);
        qdb_freeresult(res);
        return -1;
    }
    path = qdb_cell(res, 0, 0);
    *msid = *(uint64_t *)qdb_cell(res, 0, 1);
    type = *(int *)qdb_cell(res, 0, 2);
    mss = getMssPlugin(qdb_cell(res, 0, 3));
    mme_util_getLowerCaseExtension(ext, path, 30);
    if (mss == NULL) {
        MME_LOG(1, "sync_fid_get_metadata", 3159, 0, "Could not get mss plugin for fid %llu", fid);
        qdb_freeresult(res);
        return -1;
    }
    mds = getMdsPlugin(db, mss, type, ext, *msid, 0);
    if (mds == NULL) {
        MME_LOG(2, "sync_fid_get_metadata", 3166, 0, "No suitable metadata parser found");
        qdb_freeresult(res);
        return -1;
    }
    if (mds->get_metadata == NULL) {
        MME_LOG(2, "sync_fid_get_metadata", 3171, 0, "No suitable metadata parser found");
        qdb_freeresult(res);
        return -1;
    }
    if (type == 8) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = msid;
        if (sql_exec(db, 29, "SELECT mountpath FROM mediastores WHERE msid=?1 LIMIT 1;", &arg, 1, &mres) == -1) {
            MME_LOG(2, "sync_fid_get_metadata", 3191, 0, "Could not get mountpath of ipod fid %lld to sync immediately", fid);
            qdb_freeresult(res);
            return -1;
        }
        if (qdb_rows(mres) != 1) {
            MME_LOG(2, "sync_fid_get_metadata", 3198, 0, "Could not get information about ipod fid %lld to sync immediately", fid);
            qdb_freeresult(mres);
            qdb_freeresult(res);
            return -1;
        }
        mountpath = qdb_cell(mres, 0, 0);
        sprintf(xml, "%s/.FS_info./info.xml", mountpath);
        rc = mds->get_metadata(db, md, xml);
        qdb_freeresult(mres);
    } else {
        rc = mds->get_metadata(db, md, path);
    }
    qdb_freeresult(res);
    return rc;
}
