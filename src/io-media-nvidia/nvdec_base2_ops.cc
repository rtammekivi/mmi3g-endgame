/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct Fp2Notify;
struct Fp2NotifyVt {
    void *v[4];
    int (*notify)(Fp2Notify *n, int id, int what);
};
struct Fp2Notify {
    Fp2NotifyVt *vt;
    int Notify(int id, int what) { return vt->notify(this, id, what); }
};

struct Fp2Sink {
    virtual ~Fp2Sink();
    virtual void f8();
    virtual void Close();
    virtual int Info(void *i, int n);
    virtual void Stop();
    virtual int Pause();
    virtual int Start();
};

struct Fp2Priv {
    char *name;
    char *open_name;
    void *mixer;
    Fp2Sink *sink;
    Fp2Notify *notify;
    int id;
    void Note(int what)
    {
        if (notify && id != -1)
            notify->Notify(id, what);
    }
};

struct Fp2Media {
    char pad[124];
    Fp2Priv priv;
};

int fp2_base_start(Fp2Media *m) __asm__("FUN_080e3120");
int fp2_base_pause(Fp2Media *m) __asm__("FUN_080e3140");

int fp2_dec_start(Fp2Media *m) __asm__("FUN_081921c0");
int fp2_dec_start(Fp2Media *m)
{
    m->priv.Note(3);
    if (m->priv.sink) {
        int err = m->priv.sink->Start();
        if (err < 0)
            return err;
    }
    return fp2_base_start(m);
}

int fp2_dec_pause(Fp2Media *m) __asm__("FUN_08192220");
int fp2_dec_pause(Fp2Media *m)
{
    m->priv.Note(4);
    if (m->priv.sink) {
        int err = m->priv.sink->Pause();
        if (err < 0)
            return err;
    }
    return fp2_base_pause(m);
}
