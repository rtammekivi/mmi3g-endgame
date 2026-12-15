#include "nv_file_audio.h"

extern "C" int nv_file_audio_flush(NvFileAudio *f);
int nv_file_audio_flush(NvFileAudio *f)
{
    if (!f->running)
        return 1;
    f->clock->Stop();
    f->enc.Flush();
    return 0;
}

int nv_file_audio_set_position(NvFileAudio *const f, long long pos) __asm__("FUN_080ce340");

extern "C" int nv_file_audio_restart(NvFileAudio *f);
int nv_file_audio_restart(NvFileAudio *f)
{
    int r;

    if (!f->running)
        return 1;
    r = nv_file_audio_set_position(f, f->clock->Time());
    if (r == 0)
        f->clock->SetRate(f->speed);
    return r;
}

extern "C" int nv_file_audio_run(NvFileAudio *f, int run);
int nv_file_audio_run(NvFileAudio *f, int run)
{
    if (!f->running || (f->speed == 0.0f && f->saved == 0.0f))
        return 1;
    if (!run && f->speed != 0.0f) {
        f->saved = f->speed;
        f->speed = 0.0f;
        f->clock->SetRate(0.0f);
    } else if (run && f->speed == 0.0f) {
        f->speed = f->saved;
        f->clock->SetRate(f->speed);
    }
    return 0;
}

struct nv_uni {
    nv_uni(const char *path, int len);
    ~nv_uni();
    void *p;
};

int nv_uni_media_type(nv_uni *f, int *type) __asm__("FUN_080bbee0");

extern "C" int nv_feed_type(const char *path, int *type);
int nv_feed_type(const char *path, int *type)
{
    nv_uni f(path, -1);

    return NV_FAILED(nv_uni_media_type(&f, type)) ? -1 : 0;
}

__asm__(".set _ZN6nv_uniC1EPKci, FUN_080b60a0\n.set _ZN6nv_uniD1Ev, FUN_08062e08");

extern "C" int nv_file_audio_resume(NvFileAudio *f);
int nv_file_audio_resume(NvFileAudio *f)
{
    if (!f->running)
        return 1;
    f->clock->Start(f->start, 0);
    f->clock->SetRate(f->speed);
    return 0;
}
