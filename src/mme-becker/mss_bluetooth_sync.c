/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
typedef unsigned long long u64;

struct bind {
    int index;
    int type;
    int len;
    const void *data;
    u64 value;
};

struct stmt {
    const char *sql;
    int line;
    int nbind;
};

struct mss {
    u64 msid;
    int pad[3];
    void **db;
};

extern const char sql_select_folderid_from_folders_w[] __asm__("s_0820277c");
extern const char str_mss_bluetooth_sync[] __asm__("s_082027c4");
extern const char msg_unable_to_get_root_folder_for_blueto[] __asm__("s_082027d8");
extern const char sql_insert_into_library_msid_filen[] __asm__("s_08202824");
extern const char sql_update_folders_set_filecount_f[] __asm__("s_082028a0");
extern const char msg_could_not_insert_bluetooth_fid_into[] __asm__("s_082028dc");
extern const char str_null[] __asm__("s_0820291c");
#define sql_root_folder sql_select_folderid_from_folders_w
#define fn_name str_mss_bluetooth_sync
#define msg_no_root msg_unable_to_get_root_folder_for_blueto
#define sql_insert sql_insert_into_library_msid_filen
#define sql_update sql_update_folders_set_filecount_f
#define msg_insert msg_could_not_insert_bluetooth_fid_into
#define null_str str_null
int sql_exec_uint64(void **db, int line, const char *sql, struct bind *b, int nbind, u64 *out);
int sql_exec_atomic(void **db, int flags, struct stmt *s, int nstmt, struct bind *b);
void mme_log(int level, const char *fn, int line, int x, const char *fmt, ...);
#define LOG(args...) do { mme_log(args); } while (0)
u64 mmpl_get_time_now(void);
const char *qdb_geterrmsg(void *h);

int mss_bluetooth_sync(struct mss *ms, int stage)
{
    struct stmt s[2];
    struct bind b[4];
    u64 folderid;
    const char *err;
    int r;

    if (stage == 0) {
        b[0].index = 1;
        b[0].type = 1;
        b[0].len = 8;
        b[0].data = &ms->msid;
        r = sql_exec_uint64(ms->db, 0x13d, sql_root_folder, b, 1, &folderid);
        if (r == -1)
            return 6;
        if (r == 0) {
            LOG(2, fn_name, 0xb3, 0, msg_no_root, ms->msid);
            return 6;
        }
        b[1].index = 2;
        b[1].type = 1;
        b[1].value = 5;
        b[1].len = 8;
        b[1].data = &b[1].value;
        b[2].index = 3;
        b[2].type = 1;
        b[2].value = mmpl_get_time_now();
        b[2].len = 8;
        b[2].data = &b[2].value;
        b[3].index = 4;
        b[3].type = 1;
        b[3].len = 8;
        b[3].data = &folderid;
        s[0].sql = sql_insert;
        s[0].line = 0x13e;
        s[0].nbind = 4;
        s[1].sql = sql_update;
        s[1].line = 0x13f;
        s[1].nbind = 4;
        if (sql_exec_atomic(ms->db, 3, s, 2, b) == -1) {
            err = qdb_geterrmsg(*ms->db);
            LOG(0xab, fn_name, 0xc9, 0, msg_insert, err ? err : null_str);
            return 6;
        }
    }
    return 0;
}
