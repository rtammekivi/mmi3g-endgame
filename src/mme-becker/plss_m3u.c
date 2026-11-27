#include "mmeint.h"

int plss_m3u_getRating(void *db, uint64_t msid, int a, int b, uint64_t plid)
{
    char file[4000];
    char *ext;

    if (plss_get_playlist_filename(db, plid, file, sizeof file) == -1) {
        mme_log(2, "plss_m3u_getRating", 31, 0, "Could not get filename for playlist sync");
        return 0;
    }
    if ((ext = mme_util_getextension(file)) != 0 && stricmp("m3u", ext) == 0)
        return 90;
    return 1;
}

int plss_m3u_updateDevicePlaylists(struct sync_ctx *c, uint64_t plid)
{
    char file[4000];
    char line[1024];
    char dir[4000];
    uint64_t msid;
    uint64_t fid;
    FILE *fp;
    char *ext;
    char *p;
    int i;

    if (plss_delete_playlistdata(c->db, plid) == -1)
        return 6;
    if (plss_get_playlist_info(c->db, plid, file, sizeof file, dir, sizeof dir, &msid) == -1)
        return 6;
    if ((fp = fopen64(file, "r")) == NULL) {
        MME_LOG(2, "plss_m3u_updateDevicePlaylists", 79, 0, "Could not open %s because of error: %s", file, strerror(errno));
        if (device_mountpath_valid(c->mountpath) == -1)
            return 0x82;
        return 2;
    }
    for (i = 0; i < 5; i++) {
        if (fgets(line, sizeof line - 1, fp) == NULL) {
            if (feof(fp))
                break;
            MME_LOG(2, "plss_m3u_updateDevicePlaylists", 93, 0, "Error reading from playlist file \"%s\".", file);
            fclose(fp);
            if (device_mountpath_valid(c->mountpath) == -1)
                return 0x82;
            return 2;
        }
        line[sizeof line - 1] = 0;
        if (line[0] == '#')
            continue;
        mme_trim_line(line);
        if (strlen(line) == 0)
            continue;
        if ((ext = mme_util_getextension(line)) == NULL) {
            if (strstr(line, "://") == NULL) {
                MME_LOG(2, "plss_m3u_updateDevicePlaylists", 118, 0, "An invalid line (%s) was found in playlist %llu, ignoring playlist", line, plid);
                fclose(fp);
                return 2;
            }
        } else if (!mme_util_decodeextension(ext) && strstr(line, "://") == NULL) {
            MME_LOG(2, "plss_m3u_updateDevicePlaylists", 126, 0, "An invalid line (%s)(%s) was found in playlist %llu, ignoring playlist", line, ext, plid);
            fclose(fp);
            return 2;
        }
    }
    fseek(fp, 0, SEEK_SET);
    for (i = 0; i < maximum_playlist_lines; i++) {
        if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
            fclose(fp);
            return 0x85;
        }
        fid = 0;
        if (fgets(line, sizeof line - 1, fp) == NULL) {
            if (feof(fp))
                goto done;
            MME_LOG(2, "plss_m3u_updateDevicePlaylists", 150, 0, "Error reading from playlist file \"%s\".", file);
            fclose(fp);
            if (device_mountpath_valid(c->mountpath) == -1)
                return 0x82;
            return 2;
        }
        line[sizeof line - 1] = 0;
        if (line[0] == '#')
            continue;
        p = line;
        while ((p = strchr(p, '\\')) != NULL)
            *p = '/';
        mme_trim_line(line);
        if (strlen(line) == 0)
            continue;
        if (plss_match_filename(c->db, line, dir, &fid, msid) == -1) {
            fclose(fp);
            return 6;
        }
        if (fid == 0)
            MME_VLOG(2, 3, "plss_m3u_updateDevicePlaylists", 190, 3, "Could not find filename for playlist %llu line='%s'.", plid, line);
        if (plss_insert_playlistdata(c->db, plid, msid, fid) == -1) {
            fclose(fp);
            return 6;
        }
    }
    if (i == maximum_playlist_lines)
        MME_VLOG(0, 3, "plss_m3u_updateDevicePlaylists", 202, 1, "m3u file too long (max:%d)", i);
done:
    fclose(fp);
    return 0;
}
