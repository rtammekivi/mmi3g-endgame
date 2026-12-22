/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct PNetWork {
    int f0[23];
    const char *name;
    int f96[30];
    int count;
    int pos;
};

struct Phonetizer {
    int f0[66];
    struct PNetWork *work;
};

extern int trace_steps __asm__("d_08180bd0");
extern int trace_calls __asm__("d_08180bd4");
extern int trace_names __asm__("d_08180bd8");
extern void *Lex_log __asm__("d_0817fe24");

int StarRec_PAL_printf(const char *format, ...);
void Lex_Trace(const char *format, ...) __asm__("FUN_081078ac");
int PNet_Transcribe(struct PNetWork *work, char **text) __asm__("FUN_081084b4");
int PNet_NextPath(struct PNetWork *work, int unused, int *more) __asm__("FUN_081086b0");
void Phonetizer_SetError(struct Phonetizer *phonetizer, unsigned short err, const char *caller) __asm__("FUN_0810a234");

unsigned short Phonetizer_Next(struct Phonetizer *phonetizer, char **text, int *more) __asm__("FUN_0810a3f4");

extern char s_0817a930[], s_0817a960[], s_0817a96c[], s_0817a99c[], s_0817a9bc[], s_0817a638[];

unsigned short Phonetizer_Next(struct Phonetizer *phonetizer, char **text, int *more)
{
    struct PNetWork *work = phonetizer->work;
    int err;

    if (trace_calls)
        StarRec_PAL_printf(s_0817a930);
    err = PNet_Transcribe(work, text);
    if (err == 0) {
        if ((trace_steps || trace_names) && Lex_log != 0)
            Lex_Trace(s_0817a960, work->name);
        if (trace_steps)
            Lex_Trace(s_0817a96c);
        err = PNet_NextPath(work, 0, more);
        if (err == 0) {
            if (trace_steps)
                Lex_Trace(s_0817a99c);
            work->pos++;
            if (work->pos >= work->count)
                *more = 0;
            if (trace_calls)
                StarRec_PAL_printf(s_0817a9bc, *text);
        }
    }
    Phonetizer_SetError(phonetizer, err, s_0817a638);
    return err;
}
