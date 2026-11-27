struct mmf_filter {
    void *f0;
    void *f4;
    void (*init)(void);
};

struct mmf_fourcc {
    const char *name;
    int code;
    void *f8;
};

extern struct mmf_filter *filterstable[];
extern struct mmf_fourcc mmf_fourccs[];
__asm__("\t.set mmf_fourccs, 0x08228080");

int MmInitialize(const char *opts);

int mmf_init(void)
{
    int i;

    for (i = 0; filterstable[i] != 0; i++)
        filterstable[i]->init();
    MmInitialize("NOADDONPATH");
    for (i = 0; mmf_fourccs[i].f8 != 0; i++)
        mmf_fourccs[i].code = mmf_fourccs[i].name[0] << 24 | mmf_fourccs[i].name[1] << 16
            | mmf_fourccs[i].name[2] << 8 | mmf_fourccs[i].name[3];
    return 1;
}
