/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strcpy=0x08044fb8 */
extern "C" char *strcpy(char *d, const char *s);

struct ga_Ctl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual int size(const char *path, unsigned int *bytes);
};

struct ga_Play;

struct ga_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ga_Ctl *ctl();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual ga_Play *play();
};

struct ga_Src {
    virtual void d1();
    virtual void d0();
    virtual ga_Sink *get();
};

struct ga_Base {
    virtual void d1();
};

struct ga_Aob {
    char name[28];
    unsigned int sectors;
    unsigned int start;
};

struct ga_Dev : ga_Base, ga_Src {
    char pad8[44];
    int ats;
    char pad56[332];
    ga_Aob aob[8];
};

char *ga_play_dir(ga_Play *p) __asm__("FUN_08206a00");
void ga_aob_name(char *buf, const char *dir, int type, int ats, int part) __asm__("FUN_0825ad40");
char *ga_path_str(char *buf) __asm__("FUN_0825ad80");

int ga_dev_set_ats(ga_Dev *d, int x, int ats) __asm__("FUN_08208a60");
int ga_dev_set_ats(ga_Dev *d, int x, int ats)
{
    if (ats == d->ats)
        return 0;
    if (ats) {
        unsigned int start = 0;
        for (unsigned int i = 0; i <= 7; i++) {
            char buf[28];
            unsigned int bytes;
            ga_aob_name(buf, ga_play_dir(d->get()->play()), 7, ats, i + 1);
            char *path = ga_path_str(buf);
            strcpy(d->aob[i].name, path);
            d->aob[i].start = start;
            int r = d->get()->ctl()->size(path, &bytes);
            if (!r)
                d->aob[i].sectors = (bytes + 0x7ff) >> 11;
            else {
                if (r != (int)0x80000046)
                    return r;
                d->aob[i].sectors = 0;
            }
            start += d->aob[i].sectors;
        }
    }
    d->ats = ats;
    return 0;
}
