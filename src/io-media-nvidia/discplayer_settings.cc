/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: strnicmp=0x08045b70 strcmp=0x08045a50 memcpy=0x0804524c pthread_cond_signal=0x08045024 */
struct dp_parental {
    unsigned short country;
    unsigned char level;
    unsigned char x3;
};

struct dbg {
    struct dp_parental parental;
    char lang[8];
    char pad[0x30 - 12];
    unsigned char region;
    char pad1[0x38 - 0x31];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose
#define TRACE0(fmt) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_pml_mutex[] __asm__("s_0829c8dc");
extern const char msg_nvidia_mutex[] __asm__("s_0829dbac");
extern const char fmt_set_res[] __asm__("s_0829fae0");
extern const char str_dvd_prefix[] __asm__("s_0829fb1c");
extern const char str_region_code[] __asm__("s_0829fb24");
extern const char fmt_multi_region[] __asm__("s_0829fb30");
extern const char fmt_region_set[] __asm__("s_0829fb9c");
extern const char str_parental_control[] __asm__("s_0829fbc8");
extern const char fmt_parental_set[] __asm__("s_0829fbdc");
extern const char msg_release_pml[] __asm__("s_0829fc1c");
extern const char str_language_defaults[] __asm__("s_0829fc50");
extern const char fmt_name_data[] __asm__("s_0829fc64");
extern const char fmt_setting[] __asm__("s_0829fc90");
extern const char fmt_menu_lang[] __asm__("s_0829fcd0");
extern const char fmt_audio_lang[] __asm__("s_0829fcf4");
extern const char fmt_subtitle_lang[] __asm__("s_0829fd18");
extern const char fmt_lang_set[] __asm__("s_0829fd40");
extern const char fmt_get_res[] __asm__("s_0829fd68");
extern char nvidia_mutex[] __asm__("d_082c41ec");
extern char pml_mutex[] __asm__("d_08380788");
extern char pml_cond[] __asm__("d_08380790");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int strnicmp(const char *a, const char *b, unsigned n);
int strcmp(const char *a, const char *b);
void *memcpy(void *d, const void *s, unsigned n);
int pthread_cond_signal(void *c);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

int discplayer_set_resource(void *x, const char *name, void *data, int len) __asm__("FUN_080768a0");
int discplayer_get_resource(void *x, const char *name, void *data, int len) __asm__("FUN_08076ee4");

int discplayer_set_resource(void *x, const char *name, void *data, int len)
{
    unsigned char region;
    unsigned char bits;
    struct dp_parental pc;
    char *lang;

    TRACE(fmt_set_res, name, len);
    if (strnicmp(name, str_dvd_prefix, 4) == 0)
        name += 4;
    dp_mutex_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 3358);
    if (__builtin_strcmp(name, str_region_code) == 0 && len != 0) {
        region = 0;
        bits = *(unsigned char *)data;
        if (bits & (bits - 1)) {
            TRACE0(fmt_multi_region);
            dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
            return -22;
        }
        if (bits) {
            region = 1;
            while (!(bits & 1)) {
                bits >>= 1;
                region++;
            }
        }
        DBG->region = region;
        TRACE(fmt_region_set, DBG->region);
    } else if (__builtin_strcmp(name, str_parental_control) == 0 && len != 0) {
        __builtin_memcpy(&pc, data, 4);
        if (pc.level <= 8) {
            __builtin_memcpy((void *)DBG, &pc, 4);
            TRACE(fmt_parental_set, (unsigned short)(DBG->parental.country >> 8), DBG->parental.country & 0xff,
                  DBG->parental.level);
        }
        TRACE(fmt_line, msg_release_pml);
        dp_mutex_lock(pml_mutex, msg_pml_mutex, src_file, 3382);
        pthread_cond_signal(pml_cond);
        dp_mutex_unlock(pml_mutex, msg_pml_mutex);
    } else if (__builtin_strcmp(name, str_language_defaults) == 0 && len != 0) {
        lang = (char *)data;
        memcpy((void *)DBG->lang, data, 8);
        TRACE(fmt_name_data, name, data);
        TRACE(fmt_setting, name, len, data);
        TRACE(fmt_menu_lang, lang[0], lang[1]);
        TRACE(fmt_audio_lang, NV->lang[4], NV->lang[5]);
        TRACE(fmt_subtitle_lang, NV->lang[2], NV->lang[3]);
        TRACE0(fmt_lang_set);
    } else {
        dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
        return -48;
    }
    dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
    return 0;
}

int discplayer_get_resource(void *x, const char *name, void *data, int len)
{
    int r;

    r = 0;
    TRACE(fmt_get_res, name);
    if (strnicmp(name, str_dvd_prefix, 4) == 0)
        name += 4;
    if (__builtin_strcmp(name, str_region_code) == 0 && len != 0) {
        *(unsigned char *)data = DBG->region;
        return 1;
    }
    if (__builtin_strcmp(name, str_parental_control) == 0 && len != 0) {
        __builtin_memcpy(data, (void *)DBG, 4);
        return 4;
    }
    if (__builtin_strcmp(name, str_language_defaults) == 0 && len != 0) {
        __builtin_memcpy(data, (void *)DBG->lang, 8);
        return 8;
    }
    r = -48;
    return 0;
}
