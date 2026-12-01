#include "mmeint.h"

struct gn_trackinfo {
    int first;
    unsigned ntracks;
    int start[100];
    int length[100];
};

uint64_t mmpl_get_time_now(void);
uint64_t mmpl_lib_lookupField(void *db, int field, const char *value);
int mmpl_audiocd_getfolderid(void *db, uint64_t msid, uint64_t *folderid, int *filecount);
int mmpl_audiocd_updatefilecnt(void *db, uint64_t folderid, int count);
#pragma pack(4)
struct cd_metadata {
    unsigned year;
    uint64_t album_id;
    uint64_t genre_id;
    uint64_t artist_id;
    uint64_t composer_id;
    uint64_t opus_id;
    uint64_t soloist_id;
    uint64_t ensemble_id;
};
#pragma pack()
int mmpl_audiocd_updatetrk(void *db, uint64_t msid, int trk, struct cd_metadata md, const char *mdtitle, int duration, int size, int accurate, int dts, int *notify, uint64_t time, int id, uint64_t folderid, int *filecnt, int count);
const char *gnerr_get_error_message(int err);
int gn_album_data_get_album_title(void *album, char **title);
int gn_album_data_get_album_year(void *album, char **year);
int gn_album_data_get_album_track(void *album, int idx, void **track);
int gn_album_data_get_track_title(void *track, char **title);
int gn_album_data_get_track_artist(void *track, char **artist);
int gn_album_data_get_album_artist(void *album, char **artist);
int gn_album_data_get_track_genre_array_size(void *track, const char *level, int *size);
int gn_album_data_get_track_genre(void *track, const char *level, int idx, void **genre);
int gn_album_data_get_album_genre_array_size(void *album, const char *level, int *size);
int gn_album_data_get_album_genre(void *album, const char *level, int idx, void **genre);
int gn_album_data_get_genre_name(void *genre, char **name);
int gracenote_genre_is_classical(const char *genre);

int gracenote_extractdata(void *db, uint64_t msid, struct gn_trackinfo *ti, void *album, int dts, int status)
{
    struct sql_arg args[2];
    char *str;
    uint64_t folderid;
    int count;
    void *track;
    char *title;
    char *artist;
    int gsize;
    void *genre;
    char *gname;
    int flag;
    int filecnt;
    uint64_t albumid;
    uint64_t genreid;
    int year;
    unsigned i;
    int start;
    int length;
    int trk;
    uint64_t stamp;
    char *composer;
    char *opus;
    char *soloist;
    char *ensemble;
    int rc;
    char *p;
    int n;
    uint64_t composerid;
    uint64_t ensembleid;
    uint64_t opusid;
    uint64_t artistid;
    uint64_t none;

    none = 1;
    year = 1900;
    track = 0;
    folderid = 0;
    count = 0;
    filecnt = 0;
    flag = 1;
    stamp = mmpl_get_time_now();
    str = 0;
    rc = gn_album_data_get_album_title(album, &str);
    if (rc != 0 || str == 0) {
        mme_log(2, "gracenote_extractdata", 476, 0, "Unable to retrieve album title (%s)", gnerr_get_error_message(rc));
        return -1;
    }
    if (verbose > 2)
        mme_log(5, "gracenote_extractdata", 480, 3, "Title: %s", str);
    albumid = mmpl_lib_lookupField(db, 1, str);
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(str);
    args[0].data = str;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    if (sql_exec(db, 260, "UPDATE mediastores   SET name=?1 WHERE msid=?2;", args, 2, 0) == -1)
        return -1;
    str = 0;
    if (gn_album_data_get_album_year(album, &str) == 0 && str != 0) {
        year = strtoul(str, 0, 10);
        if (year == -1)
            year = 1900;
    }
    if (verbose > 2)
        mme_log(5, "gracenote_extractdata", 514, 3, "Year: %d", year);
    if (mmpl_audiocd_getfolderid(db, msid, &folderid, &count) == -1)
        return 6;
    trk = 1;
    for (i = 1; i <= ti->ntracks; i++) {
        start = ti->start[i - 1];
        length = ti->length[i - 1];
        rc = gn_album_data_get_album_track(album, i - 1, &track);
        if (rc != 0) {
            if (verbose > 0)
                mme_log(3, "gracenote_extractdata", 531, 1, "Unable to retrive/convert Gracenote track data %d, %s", i - 1, gnerr_get_error_message(rc));
            mmpl_audiocd_updatefilecnt(db, folderid, filecnt);
            return -1;
        }
        title = 0;
        if (gn_album_data_get_track_title(track, &title) != 0 && title == 0) {
            mmpl_audiocd_updatefilecnt(db, folderid, filecnt);
            return -1;
        }
        artist = 0;
        if (gn_album_data_get_track_artist(track, &artist) != 0 && artist == 0)
            if (gn_album_data_get_album_artist(album, &artist) != 0 && artist == 0)
                artist = "Unknown Artist";
        gsize = 0;
        genre = 0;
        rc = gn_album_data_get_track_genre_array_size(track, "1", &gsize);
        if (rc != 0) {
            if (verbose > 0)
                mme_log(3, "gracenote_extractdata", 568, 1, "Unable to retrieve track %d genre array size, %s", i, gnerr_get_error_message(rc));
        } else if (gsize != 0) {
            rc = gn_album_data_get_track_genre(track, "1", 0, &genre);
            if (rc != 0 && verbose > 0)
                mme_log(3, "gracenote_extractdata", 576, 1, "Unable to retrieve track genre, %s", gnerr_get_error_message(rc));
        }
        if (genre == 0) {
            rc = gn_album_data_get_album_genre_array_size(album, "1", &gsize);
            if (rc != 0) {
                if (verbose > 0)
                    mme_log(3, "gracenote_extractdata", 588, 1, "Unable to retrieve album genre array size, %s", gnerr_get_error_message(rc));
            } else {
                rc = gn_album_data_get_album_genre(album, "1", 0, &genre);
                if (rc != 0 && verbose > 0)
                    mme_log(3, "gracenote_extractdata", 596, 1, "Unable to retrieve album genre, %s", gnerr_get_error_message(rc));
            }
        }
        if (genre != 0) {
            rc = gn_album_data_get_genre_name(genre, &gname);
            if (rc != 0 && verbose > 0)
                mme_log(3, "gracenote_extractdata", 605, 1, "Unable to retrieve genre name, %s", gnerr_get_error_message(rc));
        }
        if (gname == 0)
            genreid = 1;
        else
            genreid = mmpl_lib_lookupField(db, 2, gname);
        if (verbose > 2)
            mme_log(5, "gracenote_extractdata", 619, 3, "Track %d, %s (%s) [%s] (%d msecs),", i, title, gname ? gname : "Unknown Genre", artist, start);
        if (gname != 0 && gracenote_genre_is_classical(gname)) {
            {
                register int k __asm__("r9");
                __asm__("" : "=r"(k));
                __asm__("" : : "r"(k));
            }
            composer = 0;
            opus = 0;
            ensemble = 0;
            soloist = 0;
            p = strpbrk(title, ":");
            if (p) {
                n = p - title + 1;
                composer = malloc(n);
                if (composer) {
                    strncpy(composer, title, n - 1);
                    composer[n - 1] = 0;
                }
                if (p[0] && p[1])
                    title = p + 2;
            }
            p = strpbrk(title, "\"-");
            if (p && *p == '"') {
                p = strpbrk(p, "\"");
                if (p)
                    p = strpbrk(p, "-");
            }
            if (p && p[0] == '-' && p[1] == ' ') {
                n = p - title;
                opus = malloc(n);
                if (opus) {
                    strncpy(opus, title, n - 1);
                    opus[n - 1] = 0;
                }
                title = p + 2;
            } else {
                opus = strdup(title);
                title = 0;
            }
            p = strpbrk(artist, ";");
            if (p == 0)
                soloist = strdup(artist);
            else if (artist[0] != ';') {
                n = p - artist + 1;
                soloist = malloc(n);
                if (soloist) {
                    strncpy(soloist, artist, n - 1);
                    soloist[n - 1] = 0;
                }
                if (p[1] && p[2])
                    ensemble = strdup(p + 2);
            } else if (artist[1])
                ensemble = strdup(artist + 2);
            if (title && verbose > 2)
                mme_log(5, "gracenote_extractdata", 740, 3, "Title: %s", title);
            if (artist && verbose > 2)
                mme_log(5, "gracenote_extractdata", 742, 3, "Artist: %s", artist);
            if (composer && verbose > 2)
                mme_log(5, "gracenote_extractdata", 744, 3, "Composer: %s", composer);
            if (opus && verbose > 2)
                mme_log(5, "gracenote_extractdata", 746, 3, "Opus: %s", opus);
            if (soloist && verbose > 2)
                mme_log(5, "gracenote_extractdata", 748, 3, "Soloist(s), Conductor: %s", soloist);
            if (ensemble && verbose > 2)
                mme_log(5, "gracenote_extractdata", 750, 3, "Ensemble: %s", ensemble);
            composerid = mmpl_lib_lookupField(db, 3, composer);
            ensembleid = mmpl_lib_lookupField(db, 8, ensemble);
            opusid = mmpl_lib_lookupField(db, 9, opus);
            artistid = mmpl_lib_lookupField(db, 0, soloist);
            mmpl_audiocd_updatetrk(db, msid, trk, (struct cd_metadata){ year, albumid, genreid, artistid, composerid, opusid, none, ensembleid }, title, start, length, 1, dts, &flag, stamp, status, folderid, &filecnt, count);
            free(opus);
            free(ensemble);
            free(soloist);
            free(composer);
        } else {
            artistid = mmpl_lib_lookupField(db, 0, artist);
            mmpl_audiocd_updatetrk(db, msid, trk, (struct cd_metadata){ year, albumid, genreid, artistid, 1, 1, 1, 1 }, title, start, length, 1, dts, &flag, stamp, status, folderid, &filecnt, count);
        }
        trk++;
    }
    if (mmpl_audiocd_updatefilecnt(db, folderid, filecnt) < 0)
        return -1;
    return 1;
}
