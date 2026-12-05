/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove -nopad */
/* asmtree-syms: open=0x08045d38 close=0x08045e10 fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

extern const char s_fa_info_failed[] __asm__("s_082a99d4");
extern const char s_fa_start_failed[] __asm__("s_082a9a00");
extern const char s_fa_seek_failed[] __asm__("s_082a9a28");
extern const char s_fa_speed_failed[] __asm__("s_082a9a58");

extern "C" void iom_dbg_line(const char *line, int len);
extern "C" int open(const char *path, int flags, ...);
extern "C" int close(int fd);
int nv_file_audio_set_speed(NvFileAudio *f, float speed) __asm__("FUN_080cda00");
int nv_file_audio_set_speed(NvFileAudio *const f, float speed)
{
    long long t = 0;
    NvFaScope s(f->notify, f->id, 7);
    if (speed == f->speed)
        return 0;
    if (f->speed == 0.0 && speed == f->saved) {
        f->speed = speed;
        f->clock->SetRate(speed);
        return 0;
    }
    if (speed == 0.0) {
        f->saved = f->speed;
        f->speed = speed;
        f->clock->SetRate(0.0f);
        return 0;
    }
    if (!f->running)
        return 1;
    if (speed > -1.0 && speed < 1.0)
        return 1;
    NvFaInfo i;
    int r = nv_demux_info(&f->demux, &i);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_info_failed);
        return r;
    }
    if (!i.seekable || !i.x12) {
        if (speed != 1.0f)
            return 1;
        int fd = open("/HBpersistence/a2dp_norestart", 0);
        if (fd >= 0) {
            close(fd);
            iom_dbg_line("setrate live\n", 13);
        } else {
            f->clock->Stop();
            f->enc.Flush();
            f->clock->Start(f->start, 0);
            iom_dbg_line("setrate live restart\n", 21);
        }
        f->speed = speed;
        f->clock->SetRate(speed);
        return 0;
    }
    f->clock->Stop();
    nv_demux_stop(&f->demux);
    f->enc.Flush();
    if (f->speed >= 0.0)
        f->pts = 0x7fffffffffffffffLL;
    else
        f->pts = 0x8000000000000000LL;
    t = f->clock->Time();
    if (f->speed > 0.0 && f->pts < t)
        t = f->pts;
    else if (f->speed < 0.0 && f->pts > t)
        t = f->pts;
    if (t < 0)
        t = 0;
    if (t >= i.duration)
        return 1;
    f->speed = speed;
    r = nv_demux_seek(&f->demux, t, &f->start, t);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_seek_failed);
        return r;
    }
    f->clock->Start(f->start, 0);
    f->clock->SetRate(speed);
    r = nv_demux_speed(&f->demux, f->start, speed);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_speed_failed);
        return r;
    }
    r = nv_demux_start(&f->demux);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_start_failed);
        f->vt->play_stop(f);
        return r;
    }
    return 0;
}
