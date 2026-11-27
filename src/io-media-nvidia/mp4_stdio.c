/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: vfprintf=0x08045e34 fopen=0x08045930 fread=0x08045894 fwrite=0x08045c0c fclose=0x08045990 fseek=0x0804563c ftell=0x08045960 */
typedef unsigned u32;
typedef unsigned long long u64;
typedef struct gs_FILE gs_FILE;

int vfprintf(gs_FILE *fp, const char *fmt, __builtin_va_list ap);
gs_FILE *fopen(const char *name, const char *mode);
u32 fread(void *p, u32 size, u32 n, gs_FILE *fp);
u32 fwrite(const void *p, u32 size, u32 n, gs_FILE *fp);
int fclose(gs_FILE *fp);
int fseek(gs_FILE *fp, long off, int whence);
long ftell(gs_FILE *fp);

int gs_fprintf(gs_FILE *fp, const char *fmt, ...) __asm__("FUN_08224400");
int gs_fprintf(gs_FILE *fp, const char *fmt, ...)
{
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = vfprintf(fp, fmt, ap);
    __builtin_va_end(ap);
    return r;
}

gs_FILE *gs_fopen(const char *name, const char *mode) __asm__("FUN_08224480");
gs_FILE *gs_fopen(const char *name, const char *mode)
{
    return fopen(name, mode);
}

u64 gs_fread(void *p, u64 size, u64 n, gs_FILE *fp) __asm__("FUN_082244a0");
u64 gs_fread(void *p, u64 size, u64 n, gs_FILE *fp)
{
    return fread(p, size, n, fp);
}

u64 gs_fwrite(const void *p, u64 size, u64 n, gs_FILE *fp) __asm__("FUN_082244c0");
u64 gs_fwrite(const void *p, u64 size, u64 n, gs_FILE *fp)
{
    return fwrite(p, size, n, fp);
}

int gs_fclose(gs_FILE *fp) __asm__("FUN_082244e0");
int gs_fclose(gs_FILE *fp)
{
    return fclose(fp);
}

int gs_fseek(gs_FILE *fp, long off, u32 whence) __asm__("FUN_08224500");
int gs_fseek(gs_FILE *fp, long off, u32 whence)
{
    register int w __asm__("r6");
    switch (whence) {
    case 0:
        w = 0;
        break;
    case 1:
        w = 1;
        break;
    case 2:
        w = 2;
        break;
    }
    return fseek(fp, off, w);
}

long gs_ftell(gs_FILE *fp) __asm__("FUN_08224580");
long gs_ftell(gs_FILE *fp)
{
    return ftell(fp);
}
