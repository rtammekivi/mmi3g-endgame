#include "mmeint.h"

int plss_pls_find_fid(void *db, const char *path, const char *dir, uint64_t msid, uint64_t plid)
{
    uint64_t fid;

    if (plss_match_filename(db, path, dir, &fid, msid) == -1)
        return 6;
    if (fid == 0)
        MME_VLOG(2, 3, "plss_pls_find_fid", 60, 3, "Could not find filename for playlist %llu file= '%s'.", plid, path);
    if (plss_insert_playlistdata(db, plid, msid, fid) == -1)
        return 6;
    return 0;
}

int plss_pls_getRating(void *db, uint64_t msid, int a, int b, uint64_t plid)
{
    char file[4000];
    char *ext;

    if (plss_get_playlist_filename(db, plid, file, sizeof file) == -1) {
        mme_log(2, "plss_pls_getRating", 81, 0, "Could not get filename for playlist sync");
        return 0;
    }
    if ((ext = mme_util_getextension(file)) != 0 && stricmp("pls", ext) == 0)
        return 90;
    return 1;
}

struct pls_entry {
    unsigned filenumber;
    char file[1024];
    char title[1024];
    int length;
};

int plss_pls_updateDevicePlaylists(struct sync_ctx *c, uint64_t plid)
{
    char file[4000];
    char line[1024];
    char dir[4000];
    struct pls_entry e;
    uint64_t msid;
    FILE *fp;
    unsigned i;
    int state;
    int count;
    char *v;
    char *key;
    char *val;
    char *p;

    e.filenumber = 0;
    e.file[0] = 0;
    e.title[0] = 0;
    e.length = -1;
    if (plss_delete_playlistdata(c->db, plid) == -1)
        return 6;
    if (plss_get_playlist_info(c->db, plid, file, sizeof file, dir, sizeof dir, &msid) == -1)
        return 6;
    if ((fp = fopen64(file, "r")) == NULL) {
        MME_LOG(2, "plss_pls_updateDevicePlaylists", 141, 0, "Could not open %s because of error: %s", file, strerror(errno));
        if (device_mountpath_valid(c->mountpath) == -1)
            return 0x82;
        return 2;
    }
    state = 0;
    count = 0;
    for (i = 0; i < maximum_playlist_lines; i++) {
        if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
            fclose(fp);
            return 0x85;
        }
        if (fgets(line, sizeof line, fp) == NULL) {
            if (feof(fp))
                state = 2;
            else {
                mme_log(2, "plss_pls_updateDevicePlaylists", 178, 0, "Error reading from playlist file \"%s\".\n", file);
                do {
                    fclose(fp);
                } while (0);
                if (device_mountpath_valid(c->mountpath) == -1)
                    return 0x82;
                return 2;
            }
        }
        mme_trim_line(line);
        if (state == 0) {
            if (strstr(line, "[playlist]") != NULL) {
                MME_VLOG(4, 5, "plss_pls_updateDevicePlaylists", 198, 5, "Found pls playlist header");
                state = 1;
            } else {
                mme_log(2, "plss_pls_updateDevicePlaylists", 202, 0, "Playlist %llu is invalid, missing [playlist] marker on first line.", plid);
                do {
                    fclose(fp);
                } while (0);
                return 2;
            }
        } else if (state == 1) {
            if ((v = strchr(line, '=')) != NULL) {
                *v = 0;
                key = line;
                val = v + 1;
                if (strncmp("File", key, 4) == 0) {
                    if (count != 0) {
                        MME_VLOG(4, 5, "plss_pls_updateDevicePlaylists", 224, 5, "Playlist Entry: filenumber=%u, filename='%s' Title='%s' Length=%d", e.filenumber, e.file, e.title, e.length);
                        if (plss_pls_find_fid(c->db, e.file, dir, msid, plid) != 0) {
                            fclose(fp);
                            return 6;
                        }
                    }
                    count++;
                    e.filenumber = atoi(key + 4);
                    e.title[0] = 0;
                    e.length = -1;
                    p = val;
                    while ((p = strchr(p, '\\')) != NULL)
                        *p = '/';
                    strncpy(e.file, val, 1024);
                } else if (strncmp("Title", key, 5) == 0) {
                    if (atoi(key + 5) == e.filenumber)
                        strncpy(e.title, val, 1024);
                    else
                        MME_VLOG(1, 3, "plss_pls_updateDevicePlaylists", 274, 2, "Tag has invalid sequence number, '%s=%s'\n", key, val);
                } else if (strncmp("Length", key, 6) == 0) {
                    if (atoi(key + 6) == e.filenumber)
                        e.length = atoi(val);
                    else
                        MME_VLOG(1, 3, "plss_pls_updateDevicePlaylists", 292, 2, "Tag has invalid sequence number, '%s=%s'\n", key, val);
                }
            }
        } else if (state == 2) {
            if (count != 0) {
                MME_VLOG(4, 5, "plss_pls_updateDevicePlaylists", 305, 5, "Playlist Entry: filenumber=%u, filename='%s' Title='%s' Length=%d", e.filenumber, e.file, e.title, e.length);
                if (plss_pls_find_fid(c->db, e.file, dir, msid, plid) != 0) {
                    fclose(fp);
                    return 6;
                }
            }
            count = 0;
            goto done;
        }
    }
    if (i == maximum_playlist_lines)
        MME_VLOG(0, 3, "plss_pls_updateDevicePlaylists", 322, 1, "pls file too long (max:%d)", i);
done:
    fclose(fp);
    return 0;
}
