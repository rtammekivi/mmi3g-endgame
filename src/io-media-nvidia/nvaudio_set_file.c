/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)
#define S_SBC ((const char *)0x08298198)
#define S_MP3 ((const char *)0x08298820)

#define TRACE(fmt, ...)                                                                            \
    do {                                                                                           \
        if (DBG->verbose > 0)                                                                      \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
        else                                                                                       \
            DBG->verbose = DBG->verbose;                                                           \
    } while (0)

#define TRACE0(fmt)                                                                   \
    do {                                                                              \
        if (DBG->verbose > 0)                                                         \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
        else                                                                          \
            DBG->verbose = DBG->verbose;                                              \
    } while (0)

struct err {
    int code;
    int pad[3];
};

struct mixer {
    char pad[8];
    struct {
        int pad;
        int id;
    } *input;
};

struct graph {
    char pad0[8];
    void *owner;
    char pad1[0x58 - 0xc];
    struct mixer mixer;
    char pad2[0xb8 - 0x64];
    int channel;
    char pad3[0xd8 - 0xbc];
    char *file;
    char pad4[0x128 - 0xdc];
    unsigned flags;
};

extern const char msg_nvaudio_set_file_to_s_mime_s[] __asm__("s_082987d0");
extern const char str_copy[] __asm__("s_08298804");
extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_sbc_mime_specified[] __asm__("s_0829880c");
extern const char msg_mp3_mime_specified[] __asm__("s_08298824");
extern const char msg_encode_to_s_not_supported[] __asm__("s_08298838");
extern const char msg_attaching_output_to_mixer_dspout_pci[] __asm__("s_08298854");
extern const char DSPOUT_PCI1_RIPPER[] __asm__("s_08298894");
extern const char msg_auto_acquiring_input_channel[] __asm__("s_082988a8");
extern const char msg_input_channel_id_d_set_file_successf[] __asm__("s_082988c8");
extern const char msg_end_nvaudio_set_file_out[] __asm__("s_08298908");
extern const char msg_set_file_failed[] __asm__("s_08298920");

typedef unsigned int size_t;
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *s, int c, size_t n);
void free(void *p);
char *strdup(const char *s);
int stricmp(const char *a, const char *b);
int *__get_errno_ptr(void) __attribute__((__const__));
void iom_set_error(void *owner, struct err *err, const char *fmt, ...) __asm__("FUN_0807c5e0");
int mixer_find_channel(struct mixer *m, const char *name, int *channel) __asm__("FUN_0804cca8");
int mixer_acquire_input(struct mixer *m, void *x) __asm__("FUN_0804ef98");
void mixer_set_input_channel(struct mixer *m, int channel) __asm__("FUN_0804cb68");

int nVAudio_set_file(struct graph *c, const char *file, const char *mime) __asm__("FUN_08051748");

int nVAudio_set_file(struct graph *c, const char *file, const char *mime)
{
    int channel;
    char x[4];
    struct err err;

    if (file) {
        TRACE(msg_nvaudio_set_file_to_s_mime_s, file, mime ? mime : str_copy);
        memset(&err, 0, sizeof err);
        c->flags &= ~0xe0;
        free(c->file);
        if ((c->file = strdup(file))) {
            if (!mime || !*mime || !stricmp(mime, str_copy)) {
                c->flags |= 0x80;
                return 0;
            }
            if (!stricmp(mime, S_SBC)) {
                c->flags |= 0x40;
                TRACE(fmt_trace, msg_sbc_mime_specified);
            } else if (!stricmp(mime, S_MP3)) {
                c->flags |= 0x20;
                TRACE(fmt_trace, msg_mp3_mime_specified);
            } else {
                err.code = 0x10004;
                iom_set_error(c->owner, &err, msg_encode_to_s_not_supported, mime);
                return -1;
            }
            TRACE0(msg_attaching_output_to_mixer_dspout_pci);
            if (mixer_find_channel(&c->mixer, DSPOUT_PCI1_RIPPER, &channel) > 0) {
                TRACE(fmt_trace, msg_auto_acquiring_input_channel);
                if (c->mixer.input || !mixer_acquire_input(&c->mixer, x)) {
                    c->channel = c->mixer.input->id;
                    TRACE(msg_input_channel_id_d_set_file_successf, c->channel);
                    TRACE(fmt_trace, msg_end_nvaudio_set_file_out);
                    return 0;
                }
                mixer_set_input_channel(&c->mixer, channel);
            }
            free(c->file);
            c->file = 0;
        }
        err.code = *__get_errno_ptr();
    } else {
        err.code = 0x20001;
    }
    iom_set_error(c->owner, &err, msg_set_file_failed);
    TRACE(fmt_trace, msg_end_nvaudio_set_file_out);
    return *__get_errno_ptr();
}
