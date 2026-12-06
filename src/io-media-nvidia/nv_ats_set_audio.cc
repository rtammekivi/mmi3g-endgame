/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */

struct go_out {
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
    virtual void set_range(int a, int b);
    virtual void v13();
    virtual void set_ats(int z, int a, int b, int c);
    virtual void set_sub(int z, int a, int b, int c);
    virtual void v16();
    virtual void set_audio(int n);
    virtual void v18();
    virtual void set_mode(int m);
};

struct go_sub {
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
    virtual int set(int v);
};

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual go_out *out();
    virtual go_sub *sub();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void *info2();
    virtual void *stream();
    virtual void v9();
    virtual void *disc();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int stop(int a, int mode);
};

struct go_timer {
    int x0;
};

int go_disc_type(void *disc) __asm__("FUN_08205d20");
struct go_shuffle {
    int x0;
};

void *go_info_audio(void *info) __asm__("FUN_08202dc0");
unsigned int go_audio_count(void *a) __asm__("FUN_0826ce60");
int go_audio_select(void *a, int f, int x, int *out) __asm__("FUN_0826d180");
int go_audio_set(void *a, unsigned int n) __asm__("FUN_0826d020");
int go_audio_end(void *a) __asm__("FUN_0826d160");
void go_audio_put(void *id, unsigned int n) __asm__("FUN_08260ca0");

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
    virtual go_dvd *dvd2();
};

struct go_b0 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual int resume();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual int play_title(int n);
    int x4;
};

void *go_disc_id(void *disc) __asm__("FUN_08205ae0");

struct go_ats : go_b0, go_base {
    int x12;
    go_timer timer;
    char pad20[100 - 20];
    int x100;
    int x104;
    int x108;
    int x112;
    char pad116[140 - 116];
    int x140;
    go_shuffle shuffle;
    char pad148[172 - 148];
    int x172;
    int x176;

    int NoCell() __asm__("FUN_08213320");
    int SetAudio(unsigned int n, int quiet) __asm__("FUN_08214860");
    void Stop() __asm__("FUN_08214bc0");
    int Err(int r) __asm__("FUN_082117a0");
};

int go_ats::SetAudio(unsigned int n, int quiet)
{
    if (__builtin_expect(go_audio_count(go_info_audio(dvd()->info())) == 0, 0))
        return 0;
    if (n == 0 || n > go_audio_count(go_info_audio(dvd()->info()))) {
        if (quiet == 0)
            return Err(0x80000035);
        return 0;
    }
    go_audio_put(go_disc_id(dvd()->disc()), n);
    int r = go_audio_select(go_info_audio(dvd()->info()), 1, x100, 0);
    if (__builtin_expect(r < 0, 1))
        return Err(r);
    r = go_audio_set(go_info_audio(dvd()->info()), n);
    if (r != 0)
        return Err(r);
    if (go_audio_end(go_info_audio(dvd()->info())) != 0 || go_disc_type(dvd()->disc()) == 7) {
        Stop();
        return NoCell();
    }
    return 0;
}
