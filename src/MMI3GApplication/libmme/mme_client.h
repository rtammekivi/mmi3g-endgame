#ifndef MME_CLIENT_H
#define MME_CLIENT_H

typedef unsigned short uint16_t;
typedef unsigned long long uint64_t;

struct sigevent {
    int sigev_notify;
    int sigev_signo;
    int sigev_value;
    int sigev_code;
};

typedef struct {
    void *iov_base;
    unsigned iov_len;
} iov_t;

#define SETIOV(iov, addr, len) ((iov)->iov_base = (void *)(addr), (iov)->iov_len = (len))

typedef struct qdb_hdl qdb_hdl_t;
typedef struct qdb_result qdb_result_t;

typedef struct mme_hdl {
    int fd;
    int pad4;
    uint64_t browse_msid;
    uint64_t browse_bid;
    qdb_hdl_t *db;
    int pad28;
    struct sigevent event;
    uint64_t timeout;
    uint64_t remaining;
} mme_hdl_t;

struct mme_msg_hdr {
    uint16_t type;
    uint16_t combine_len;
    uint16_t mgrid;
    uint16_t subtype;
};

#define MME_HDR(h, st, len) \
    do { \
        (h).type = 0x113; \
        (h).mgrid = 19; \
        (h).subtype = (st); \
        (h).combine_len = (len); \
    } while (0)

typedef struct mme_output_attr {
    uint64_t a[3];
} mme_output_attr_t;

typedef struct mme_event {
    int a[24];
} mme_event_t;

typedef struct mme_play_status {
    uint64_t a[4];
} mme_play_status_t;

typedef struct mme_copy_status {
    uint64_t a[6];
} mme_copy_status_t;

typedef struct mme_play_info {
    int a[16];
} mme_play_info_t;

typedef struct mme_audio_status {
    int a[16];
} mme_audio_status_t;

typedef struct mme_video_info {
    int a[17];
} mme_video_info_t;

typedef struct mme_video_properties {
    int a[13];
} mme_video_properties_t;

typedef struct mme_video_status {
    int a[3];
} mme_video_status_t;

typedef struct mme_video_angle_info {
    int a[2];
} mme_video_angle_info_t;

typedef struct mme_video_audio_info {
    int a[14];
} mme_video_audio_info_t;

typedef struct mme_video_subtitle_info {
    int a[26];
} mme_video_subtitle_info_t;

typedef struct mme_dvd_status {
    int a[20];
} mme_dvd_status_t;

typedef struct mme_sync_status {
    int a[6];
} mme_sync_status_t;

typedef struct mme_trksessionview_info {
    uint64_t trksessionid;
    int reserved[2];
    int track;
    int tracks;
    int title;
    int titles;
    uint64_t more[3];
} mme_trksessionview_info_t;

struct mme_copy_info {
    uint64_t a;
    const char *s1;
    const char *s2;
    uint64_t b;
};

typedef struct mme_metadata_fields {
    const char *s[16];
    int rest[6];
} mme_metadata_fields_t;

typedef struct mme_metadata_hdl {
    char *data;
    int size;
    int len;
} mme_metadata_hdl_t;

struct dvd_parental {
    short country;
    signed char level;
    char pad;
};

extern const char dvd_control_fmt[] __asm__("d_09a26bc4");
extern const char dvd_control_name[] __asm__("d_09a26bd4");
extern const char dvd_region_code[] __asm__("d_09a26bd8");
extern const char dvd_parental_control[] __asm__("d_09a26be4");
extern const char dvd_cppm_crypted_key[] __asm__("d_09a26bf8");
typedef struct mme_explore_info {
    int flags;
    int index;
    char *path;
    mme_metadata_hdl_t *metadata;
} mme_explore_info_t;

typedef struct mme_explore_hdl {
    mme_hdl_t *hdl;
    int pad4;
    uint64_t msid;
    mme_explore_info_t info;
    int pathlen;
    char *filter;
    int id;
    int position;
} mme_explore_hdl_t;

extern const char browse_root_sql[] __asm__("d_09a26b1c");
extern const char browse_name_sql[] __asm__("d_09a26b54");
extern const char no_filter[] __asm__("d_09a26b9c");
extern const char slash[] __asm__("d_09a26ba0");
extern const char empty[] __asm__("d_09a26ba4");
extern const char all_copyqueue[] __asm__("d_09a26ba8");

int MsgSend(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes) __asm__("FUN_08049018");
int MsgSendv(int coid, const iov_t *siov, int sparts, const iov_t *riov, int rparts) __asm__("FUN_0804bac0");
int MsgSendvs(int coid, const iov_t *siov, int sparts, void *rmsg, int rbytes) __asm__("FUN_0804ca80");
int TimerTimeout(int id, int flags, const struct sigevent *notify, const uint64_t *ntime, uint64_t *otime) __asm__("FUN_0804d0bc");
int _devctl(int fd, int dcmd, void *data, unsigned nbytes, unsigned flags) __asm__("FUN_0804a64c");
int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info) __asm__("FUN_0804c188");
void *calloc(unsigned n, unsigned size);
void *malloc(unsigned size);
void free(void *p);
int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int close(int fd) __asm__("FUN_0804d12c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08049910");
char *strncpy(char *d, const char *s, unsigned n) __asm__("FUN_0804b1ac");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");
char *strcat(char *d, const char *s) __asm__("FUN_0804a8ec");
unsigned strlen(const char *s) __asm__("FUN_0804cc08");
int snprintf(char *s, unsigned n, const char *fmt, ...) __asm__("FUN_080492f0");
int control_open(const char *path, int flags) __asm__("FUN_089f5680");
int control_set(int fd, const char *name, const void *value, int size) __asm__("FUN_089f6180");
int control_close(int fd) __asm__("FUN_089f5800");
int strcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
void *realloc(void *p, unsigned size);
void *memset(void *d, int c, unsigned n);
int MsgSendsv(int coid, const void *smsg, int sbytes, const iov_t *riov, int rparts) __asm__("FUN_0804bbd8");
qdb_hdl_t *qdb_connect(const char *dev, int flags) __asm__("FUN_089f19e0");
int qdb_disconnect(qdb_hdl_t *db) __asm__("FUN_089f1b60");
int qdb_statement(qdb_hdl_t *db, const char *fmt, ...) __asm__("FUN_089f1ea0");
qdb_result_t *qdb_getresult(qdb_hdl_t *db) __asm__("FUN_089f2000");
int qdb_rows(qdb_result_t *res) __asm__("FUN_089f2280");
void *qdb_cell(qdb_result_t *res, int row, int col) __asm__("FUN_089f2480");
int qdb_freeresult(qdb_result_t *res) __asm__("FUN_089f2ba0");
unsigned __stackavail(void) __asm__("FUN_0804a080");
#define __ALLOCA_ALIGN(s) (((s) + (sizeof(int) - 1)) & ~(sizeof(int) - 1))
#define alloca(s) ((__ALLOCA_ALIGN(s) < __stackavail()) ? __builtin_alloca(s) : 0)
int *__get_errno_ptr(void) __asm__("FUN_0804acc0") __attribute__((const));
#define errno (*__get_errno_ptr())

/* prototypes */
int mme_set_api_timeout(mme_hdl_t *hdl, unsigned ms) __asm__("FUN_093bd740");
int mme_get_api_timeout_remaining(mme_hdl_t *hdl, int *remaining) __asm__("FUN_093bd780");
void mme_timeout_arm(mme_hdl_t *hdl) __asm__("FUN_093bd7c0");
void mme_timeout_check(mme_hdl_t *hdl) __asm__("FUN_093bd800");
int mme_browse_start(mme_hdl_t *hdl, const char *dbname, uint64_t msid) __asm__("FUN_093bd840");
int mme_browse_end(mme_hdl_t *hdl) __asm__("FUN_093bd940");
int mme_browse_root(mme_hdl_t *hdl, uint64_t *bid) __asm__("FUN_093bda00");
int mme_browse_current(mme_hdl_t *hdl, uint64_t *bid) __asm__("FUN_093bdae0");
int mme_browse_lookup(mme_hdl_t *hdl, const char *name, uint64_t *bid) __asm__("FUN_093bdb40");
int mme_browse_back(mme_hdl_t *hdl, uint64_t *bid) __asm__("FUN_093bdc20");
int mme_browse_enter(mme_hdl_t *hdl, uint64_t bid) __asm__("FUN_093bdce0");
int mme_browse_enter_path(mme_hdl_t *hdl, const char *path, uint64_t *bid) __asm__("FUN_093bdd80");
int mme_explore_close(int fd, int id) __asm__("FUN_093bde80");
mme_explore_hdl_t *mme_explore_start(mme_hdl_t *hdl, uint64_t msid, const char *path, int flags) __asm__("FUN_093bdee0");
int mme_explore_end(mme_explore_hdl_t *x) __asm__("FUN_093be020");
int mme_explore_position_set(mme_explore_hdl_t *x, int position) __asm__("FUN_093be0c0");
int mme_explore_filter_set(mme_explore_hdl_t *x, int position, int count, const char *filter, int flags) __asm__("FUN_093be180");
mme_explore_info_t *mme_explore_info_get(mme_explore_hdl_t *x, int flags) __asm__("FUN_093be320");
void *mme_metadata_find(char *p, unsigned size, int type, const char *name, int *len) __asm__("FUN_093be460");
void *mme_metadata_getinfo(mme_metadata_hdl_t *md, const char *name, int unused, int *len) __asm__("FUN_093be520");
void *mme_metadata_getimage(mme_metadata_hdl_t *md, const char *name) __asm__("FUN_093be580");
mme_hdl_t *mme_connect(const char *path, int flags) __asm__("FUN_093be5e0");
int mme_disconnect(mme_hdl_t *hdl) __asm__("FUN_093be640");
int mme_set_notification_interval(mme_hdl_t *hdl, unsigned x) __asm__("FUN_093be680");
int mme_output_set_permanent(mme_hdl_t *hdl, uint64_t id, int v) __asm__("FUN_093be700");
int mme_play_set_output_attr(mme_hdl_t *hdl, uint64_t id, mme_output_attr_t *attr) __asm__("FUN_093be780");
int mme_play_get_output_attr(mme_hdl_t *hdl, uint64_t id, mme_output_attr_t *attr) __asm__("FUN_093be820");
int mme_play_attach_output(mme_hdl_t *hdl, int a, int b, uint64_t id) __asm__("FUN_093be8c0");
int mme_play_detach_output(mme_hdl_t *hdl, int a, int b, uint64_t id) __asm__("FUN_093be940");
int mme_setzone(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093be9c0");
int mme_getzone(mme_hdl_t *hdl, uint64_t *id) __asm__("FUN_093bea40");
int mme_zone_create(mme_hdl_t *hdl, const char *name, uint64_t *id) __asm__("FUN_093beae0");
int mme_zone_delete(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093bebc0");
int mme_shutdown(mme_hdl_t *hdl) __asm__("FUN_093bec40");
int mme_setlocale(mme_hdl_t *hdl, const char *locale) __asm__("FUN_093becc0");
int mme_getlocale(mme_hdl_t *hdl, char *locale) __asm__("FUN_093bed60");
int mme_media_set_def_lang(mme_hdl_t *hdl, const char *lang) __asm__("FUN_093bede0");
int mme_media_get_def_lang(mme_hdl_t *hdl, char *lang) __asm__("FUN_093bee80");
int mme_resync_mediastore(mme_hdl_t *hdl, uint64_t a, int flags, uint64_t b) __asm__("FUN_093bef00");
int mme_delete_mediastores(mme_hdl_t *hdl, int a) __asm__("FUN_093befa0");
int mme_sync_cancel(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093bf020");
int mme_sync_suspend(mme_hdl_t *hdl, uint64_t id, int v) __asm__("FUN_093bf0a0");
int mme_sync_resume(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093bf120");
int mme_charconvert_setup(mme_hdl_t *hdl, const char *name, unsigned type) __asm__("FUN_093bf1a0");
int mme_sync_directed(mme_hdl_t *hdl, uint64_t msid, const char *path, int flags) __asm__("FUN_093bf280");
int mme_sync_file(mme_hdl_t *hdl, uint64_t msid, uint64_t fid, const char *path) __asm__("FUN_093bf3e0");
int mme_directed_sync_cancel(mme_hdl_t *hdl, int id) __asm__("FUN_093bf540");
int mme_getclientcount(mme_hdl_t *hdl) __asm__("FUN_093bf5e0");
int mme_getccid(mme_hdl_t *hdl, uint64_t *id) __asm__("FUN_093bf660");
int mme_trksession_get_info(mme_hdl_t *hdl, uint64_t *trksession, uint64_t *track, uint64_t *tracks) __asm__("FUN_093bf700");
int mme_rmtrksession(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093bf7e0");
int mme_settrksession(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093bf860");
int mme_newtrksession(mme_hdl_t *hdl, const char *statement, int mode, uint64_t *id) __asm__("FUN_093bf8e0");
int mme_play(mme_hdl_t *hdl, uint64_t fid) __asm__("FUN_093bf9a0");
int mme_play_file(mme_hdl_t *hdl, uint64_t msid, const char *path) __asm__("FUN_093bfa20");
int mme_setrandom(mme_hdl_t *hdl, int mode) __asm__("FUN_093bfac0");
int mme_getrandom(mme_hdl_t *hdl) __asm__("FUN_093bfb40");
int mme_setrepeat(mme_hdl_t *hdl, int mode) __asm__("FUN_093bfbc0");
int mme_getrepeat(mme_hdl_t *hdl) __asm__("FUN_093bfc40");
int mme_stop(mme_hdl_t *hdl) __asm__("FUN_093bfcc0");
int mme_next(mme_hdl_t *hdl) __asm__("FUN_093bfd40");
int mme_prev(mme_hdl_t *hdl) __asm__("FUN_093bfdc0");
int mme_setscanmode(mme_hdl_t *hdl, uint64_t time) __asm__("FUN_093bfe40");
int mme_getscanmode(mme_hdl_t *hdl, uint64_t *time) __asm__("FUN_093bfec0");
int mme_play_set_speed(mme_hdl_t *hdl, int speed) __asm__("FUN_093bff40");
int mme_play_get_speed(mme_hdl_t *hdl, int *speed) __asm__("FUN_093bffc0");
int mme_unsupported1(void) __asm__("FUN_093c0040");
int mme_unsupported2(void) __asm__("FUN_093c0060");
int mme_seektotime(mme_hdl_t *hdl, uint64_t time) __asm__("FUN_093c0080");
int mme_get_event(mme_hdl_t *hdl, mme_event_t *status) __asm__("FUN_093c0100");
int mme_play_get_status(mme_hdl_t *hdl, mme_play_status_t *info) __asm__("FUN_093c0180");
int mme_mediacopier_cleanup(mme_hdl_t *hdl) __asm__("FUN_093c0220");
int mme_mediacopier_get_status(mme_hdl_t *hdl, mme_copy_status_t *info) __asm__("FUN_093c02a0");
int mme_mediacopier_setmode(mme_hdl_t *hdl, int mode) __asm__("FUN_093c0360");
int mme_mediacopier_getmode(mme_hdl_t *hdl, int *mode) __asm__("FUN_093c03e0");
void *mme_buf_alloc(unsigned size) __asm__("FUN_093c0460");
void mme_buf_free(void *data) __asm__("FUN_093c04a0");
int mme_getphoto(mme_hdl_t *hdl, int a, int b, void **data, unsigned *len) __asm__("FUN_093c04c0");
int mme_play_get_info(mme_hdl_t *hdl, mme_play_info_t *info) __asm__("FUN_093c0740");
int mme_setautopause(mme_hdl_t *hdl, char enable) __asm__("FUN_093c07e0");
int mme_getautopause(mme_hdl_t *hdl) __asm__("FUN_093c0880");
int mme_trksession_save_state(mme_hdl_t *hdl) __asm__("FUN_093c0900");
int mme_trksession_resume_state(mme_hdl_t *hdl) __asm__("FUN_093c0980");
int mme_trksession_set_msid(mme_hdl_t *hdl, uint64_t msid) __asm__("FUN_093c0a00");
int mme_play_resume_msid(mme_hdl_t *hdl, uint64_t msid) __asm__("FUN_093c0a80");
int mme_button(mme_hdl_t *hdl, int button) __asm__("FUN_093c0b00");
int mme_trksessionview_update(mme_hdl_t *hdl) __asm__("FUN_093c0b80");
int mme_setpriorityfolder(mme_hdl_t *hdl, uint64_t folderid) __asm__("FUN_093c0c00");
int mme_mediacopier_add(mme_hdl_t *hdl, struct mme_copy_info *arg, const char *s) __asm__("FUN_093c0c80");
int mme_mediacopier_remove(mme_hdl_t *hdl, const char *s, int unused) __asm__("FUN_093c0e00");
int mme_mediacopier_clear(mme_hdl_t *hdl) __asm__("FUN_093c0ec0");
int mme_mediacopier_enable(mme_hdl_t *hdl, int id) __asm__("FUN_093c0f00");
int mme_mediacopier_disable(mme_hdl_t *hdl, int id) __asm__("FUN_093c0f80");
int mme_start_device_detection(mme_hdl_t *hdl) __asm__("FUN_093c1000");
int mme_audio_get_status(mme_hdl_t *hdl, mme_audio_status_t *status) __asm__("FUN_093c1080");
int mme_video_get_info(mme_hdl_t *hdl, mme_video_info_t *info) __asm__("FUN_093c1120");
int mme_video_set_properties(mme_hdl_t *hdl, mme_video_properties_t *props) __asm__("FUN_093c11c0");
int mme_video_get_status(mme_hdl_t *hdl, mme_video_status_t *status) __asm__("FUN_093c1260");
int mme_video_get_angle_info(mme_hdl_t *hdl, uint64_t title, mme_video_angle_info_t *info) __asm__("FUN_093c1300");
int mme_video_set_angle(mme_hdl_t *hdl, uint64_t title, int angle) __asm__("FUN_093c13a0");
int mme_video_get_audio_info(mme_hdl_t *hdl, uint64_t title, mme_video_audio_info_t *info) __asm__("FUN_093c1420");
int mme_video_set_audio(mme_hdl_t *hdl, uint64_t title, int audio) __asm__("FUN_093c14c0");
int mme_video_get_subtitle_info(mme_hdl_t *hdl, uint64_t title, mme_video_subtitle_info_t *info) __asm__("FUN_093c1540");
int mme_video_set_subtitle(mme_hdl_t *hdl, uint64_t title, int subtitle) __asm__("FUN_093c15e0");
int mme_dvd_get_status(mme_hdl_t *hdl, mme_dvd_status_t *status) __asm__("FUN_093c1660");
int mme_sync_get_status(mme_hdl_t *hdl, mme_sync_status_t *entries, int count) __asm__("FUN_093c1700");
int mme_sync_get_msid_status(mme_hdl_t *hdl, uint64_t id, mme_sync_status_t *entry) __asm__("FUN_093c17c0");
int mme_dvd_get_disc_region(mme_hdl_t *hdl, uint64_t id, unsigned *region) __asm__("FUN_093c1880");
int mme_register_for_events(mme_hdl_t *hdl, int classes, struct sigevent *event) __asm__("FUN_093c1900");
int mme_playlist_create(mme_hdl_t *hdl, uint64_t msid, const char *name, uint64_t *id) __asm__("FUN_093c19a0");
int mme_playlist_set_statement(mme_hdl_t *hdl, uint64_t id, const char *statement) __asm__("FUN_093c1a40");
int mme_playlist_delete(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093c1ac0");
int mme_bookmark_create(mme_hdl_t *hdl, const char *name, uint64_t *id) __asm__("FUN_093c1b20");
int mme_bookmark_delete(mme_hdl_t *hdl, uint64_t fid, uint64_t id) __asm__("FUN_093c1c00");
int mme_play_bookmark(mme_hdl_t *hdl, uint64_t id) __asm__("FUN_093c1ca0");
int mme_metadata_set(mme_hdl_t *hdl, uint64_t fid, mme_metadata_fields_t *fields, uint64_t flags) __asm__("FUN_093c1d20");
int mme_set_debug(mme_hdl_t *hdl, unsigned char a, unsigned char b) __asm__("FUN_093c1e20");
int mme_set_files_permanent(mme_hdl_t *hdl, char flag, const char *s) __asm__("FUN_093c1ec0");
int mme_seek_title_chapter(mme_hdl_t *hdl, uint64_t title, uint64_t chapter) __asm__("FUN_093c1f80");
int mme_get_title_chapter(mme_hdl_t *hdl, uint64_t *title, uint64_t *titles, uint64_t *chapter, uint64_t *chapters) __asm__("FUN_093c2000");
int mme_trksessionview_get_info(mme_hdl_t *hdl, int a, unsigned b, mme_trksessionview_info_t *info) __asm__("FUN_093c20c0");
mme_metadata_hdl_t *mme_trksessionview_metadata_get(mme_hdl_t *hdl, int track, int title, int chapter, const char *types, int flags) __asm__("FUN_093c21a0");
void mme_metadata_free(mme_metadata_hdl_t *md) __asm__("FUN_093c22e0");
mme_metadata_hdl_t *mme_ms_metadata_get(mme_hdl_t *hdl, uint64_t msid, const char *file, const char *types, int flags) __asm__("FUN_093c2300");
int mme_trksessionview_writedb(mme_hdl_t *hdl) __asm__("FUN_093c2460");
int mme_trksessionview_read(mme_hdl_t *hdl, uint64_t *fids, int size, int offset, int count, int flags) __asm__("FUN_093c24c0");
void mme_timeout_start(mme_hdl_t *hdl) __asm__("FUN_093c25a0");
int mme_dvd_set_cppm_key(mme_hdl_t *hdl, const char *device, void *key, int size) __asm__("FUN_093c2600");
int mme_dvd_set_drive_region(mme_hdl_t *hdl, int unused, int region) __asm__("FUN_093c2640");
int mme_dvd_set_parental_control(mme_hdl_t *hdl, int unused, const char *country, unsigned char level) __asm__("FUN_093c26a0");
int mme_play_offset(mme_hdl_t *hdl, unsigned offset, int flags) __asm__("FUN_093c2740");
int dvd_control_set_region(const char *device, char region) __asm__("FUN_093c27c0");
int dvd_control_set_parental(const char *device, struct dvd_parental *parental) __asm__("FUN_093c2860");
int dvd_control_set_cppm_key(const char *device, void *key, int size) __asm__("FUN_093c2920");

#endif
