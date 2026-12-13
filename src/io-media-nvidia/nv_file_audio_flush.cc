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

extern "C" int nv_file_audio_resume(NvFileAudio *f);
int nv_file_audio_resume(NvFileAudio *f)
{
    if (!f->running)
        return 1;
    f->clock->Start(f->start, 0);
    f->clock->SetRate(f->speed);
    return 0;
}
