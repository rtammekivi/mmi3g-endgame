#include <stdint.h>
#include "mp4_parser.h"

void AoLog(int level, const char *fmt, ...);
int is_channel_playing(struct mp4_channel *ch);
int64_t mp4_frame_to_time(int frame, struct mp4_track *t);

int getOutputChannelsData(struct mp4_filter *f, int64_t pos, int len, struct mp4_trk *trk)
{
    int i;
    int j;
    int k;
    int64_t cur = 0;
    int64_t next = 0;
    int start = -1;
    int s;
    int first;
    int num;
    int last = -1;
    int64_t end = pos + len;
    int sum;
    int rem;
    int n;
    int m;
    struct mp4_track *t;
    short flag;
    int idx;

    for (j = 0; j < f->priv->nchannels; j++) {
        trk[j].f0 = -1;
        trk[j].f1c = 1;
        trk[j].f18 = 0;
    }
    i = 0;
    cur = f->priv->tracks[f->priv->refs[i].track].offs[f->priv->refs[i].chunk];
    if (i + 1 == f->priv->nrefs) {
        start = i;
        next = cur;
    } else
        next = f->priv->tracks[f->priv->refs[i + 1].track].offs[f->priv->refs[i + 1].chunk];
    if (end < cur)
        return 0;
    while (i < f->priv->nrefs - 2) {
        if (start == -1) {
            if (next > pos && cur < end)
                start = i;
        } else {
            if (next > pos && cur < end)
                last = i;
            if (cur > end)
                break;
        }
        i++;
        cur = f->priv->tracks[f->priv->refs[i].track].offs[f->priv->refs[i].chunk];
        next = f->priv->tracks[f->priv->refs[i + 1].track].offs[f->priv->refs[i + 1].chunk];
    }
    if (i == f->priv->nrefs - 2) {
        t = &f->priv->tracks[f->priv->refs[i + 1].track];
        cur = f->priv->tracks[f->priv->refs[i + 1].track].offs[f->priv->refs[i + 1].chunk];
        first = t->first[f->priv->refs[i + 1].chunk];
        num = t->num[f->priv->refs[i + 1].chunk];
        sum = 0;
        for (k = 0; k < num; k++)
            sum += t->sizes[first + k];
        if (pos > sum + cur)
            return 0;
        if (start == -1) {
            if (next > pos && cur < end) {
                start = i;
                if (next < end)
                    last = i + 1;
            } else {
                if (next < end)
                    start = i + 1;
            }
        } else {
            if (next > pos && cur < end)
                last = i;
            if (next < end)
                last = i + 1;
        }
    }
    if (start == -1)
        return 0;
    if (last == -1)
        last = start;
    for (i = start; i <= last; i++) {
        for (j = 0; j < f->priv->nchannels; j++) {
            if (is_channel_playing(&f->channels[j])) {
                t = f->channels[j].link->track;
                if (t->id != f->priv->refs[i].track) {
                } else {
                    if (trk[j].f0 == -1) {
                        trk[j].time = -1;
                        if (i == start) {
                            cur = t->offs[f->priv->refs[i].chunk];
                            if (cur < pos) {
                                flag = 0;
                                first = t->first[f->priv->refs[i].chunk];
                                num = t->num[f->priv->refs[i].chunk];
                                sum = 0;
                                for (k = 0; k < num; k++) {
                                    sum += t->sizes[first + k];
                                    if (pos == sum + cur) {
                                        s = k;
                                        rem = 0;
                                        flag = 1;
                                        break;
                                    }
                                    if (pos < sum + cur) {
                                        s = k;
                                        rem = cur + sum - pos;
                                        break;
                                    }
                                }
                                if (k == num && first + k != t->nframes) {
                                    trk[j].f0 = -1;
                                    continue;
                                } else {
                                    if (first + k == t->nframes)
                                        s = k;
                                    if (f->priv->refs[i].track == f->priv->f100)
                                        f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * (s + first);
                                    trk[j].f0 = 0;
                                    if (t->f148 > 0) {
                                        idx = s + first + (flag == 1);
                                        trk[j].time = mp4_frame_to_time(idx, t) + t->f14c[idx];
                                        trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                    } else {
                                        idx = s + first + (flag == 1);
                                        trk[j].time = mp4_frame_to_time(idx, t);
                                        trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                    }
                                    trk[j].f1c = t->f138[f->priv->refs[i].chunk];
                                    if (i == last) {
                                        sum = rem;
                                        if (rem + pos > end) {
                                            trk[j].size = len;
                                            trk[j].kind = 1;
                                            AoLog(6, "MP4Paser: (%s) sample larger than buffer size and spanning 3 buffers\n", __FUNCTION__);
                                            return 0;
                                        }
                                        for (k = s + 1; k < num; k++) {
                                            rem += t->sizes[first + k];
                                            if (rem + pos > end) {
                                                if (flag == 0) {
                                                    trk[j].size = sum;
                                                    trk[j].kind = 2;
                                                    trk[j].f18 = first + k == t->nframes;
                                                    return sum;
                                                } else {
                                                    if (len == 0) {
                                                        trk[j].f0 = -1;
                                                        return 0;
                                                    }
                                                    trk[j].size = len;
                                                    trk[j].kind = 1;
                                                    rem -= len;
                                                    for (n = 0; rem > n * f->channels[j].fmt.f408; n++)
                                                        ;
                                                    n--;
                                                    rem -= n * f->channels[j].fmt.f408;
                                                    sum = rem;
                                                    for (m = k + 1; m < num; m++) {
                                                        rem += t->sizes[first + m];
                                                        if (rem > f->channels[j].fmt.f408)
                                                            break;
                                                        sum = rem;
                                                    }
                                                    trk[j].fc = trk[j].size + sum + n * f->channels[j].fmt.f408;
                                                    trk[j].f18 = first + k == t->nframes;
                                                    return 0;
                                                }
                                            }
                                            if (rem + pos == end) {
                                                trk[j].size = len;
                                                if (flag == 0)
                                                    trk[j].kind = 2;
                                                else
                                                    trk[j].kind = 0;
                                                trk[j].f18 = first + k == t->nframes;
                                                return 0;
                                            }
                                            sum = rem;
                                        }
                                        if (t->f148 > 0) {
                                            trk[j].time = mp4_frame_to_time(first + k, t) + t->f14c[first + k];
                                            trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                        } else {
                                            trk[j].time = mp4_frame_to_time(first + k, t);
                                            trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                        }
                                        trk[j].size = rem;
                                        if (flag == 0)
                                            trk[j].kind = 2;
                                        else
                                            trk[j].kind = 0;
                                        trk[j].f18 = first + k == t->nframes;
                                        return 0;
                                    } else {
                                        for (k = s + 1; k < num; k++)
                                            rem += t->sizes[first + k];
                                        trk[j].size = rem;
                                        if (flag == 0)
                                            trk[j].kind = 2;
                                        else
                                            trk[j].kind = 0;
                                        trk[j].f18 = first + k == t->nframes;
                                    }
                                }
                            } else {
                                if (cur == pos)
                                    trk[j].f0 = 0;
                                else
                                    trk[j].f0 = cur - pos;
                                first = t->first[f->priv->refs[i].chunk];
                                num = t->num[f->priv->refs[i].chunk];
                                if (t->f148 > 0) {
                                    trk[j].time = mp4_frame_to_time(first, t) + t->f14c[first];
                                    trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                } else {
                                    trk[j].time = mp4_frame_to_time(first, t);
                                    trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                                }
                                if (i == last) {
                                    sum = 0;
                                    rem = 0;
                                    for (k = 0; k < num; k++) {
                                        sum += t->sizes[first + k];
                                        if (sum + cur > end) {
                                            trk[j].size = len - trk[j].f0;
                                            trk[j].kind = 1;
                                            sum -= trk[j].size;
                                            for (n = 0; sum > n * f->channels[j].fmt.f408; n++)
                                                ;
                                            n--;
                                            sum -= n * f->channels[j].fmt.f408;
                                            rem = sum;
                                            for (m = k + 1; m < num; m++) {
                                                sum += t->sizes[first + m];
                                                if (sum > f->channels[j].fmt.f408)
                                                    break;
                                                rem = sum;
                                            }
                                            trk[j].fc = trk[j].size + rem + n * f->channels[j].fmt.f408;
                                            if (f->priv->refs[i].track == f->priv->f100)
                                                f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                            if (first + k == t->nframes)
                                                trk[j].f18 = 1;
                                            trk[j].f18 = k == t->nframes;
                                            return 0;
                                        }
                                        if (sum + cur == end) {
                                            trk[j].size = len - trk[j].f0;
                                            trk[j].kind = 0;
                                            if (f->priv->refs[i].track == f->priv->f100)
                                                f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                            trk[j].f18 = first + k + 1 == t->nframes;
                                            return 0;
                                        }
                                    }
                                    trk[j].size = sum;
                                    trk[j].kind = 0;
                                    if (f->priv->refs[i].track == f->priv->f100)
                                        f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                    trk[j].f18 = first + k == t->nframes;
                                    return 0;
                                } else {
                                    sum = 0;
                                    for (k = 0; k < num; k++)
                                        sum += t->sizes[first + k];
                                    trk[j].size = sum;
                                    trk[j].kind = 0;
                                    trk[j].f18 = first + k == t->nframes;
                                    if (f->priv->refs[i].track == f->priv->f100)
                                        f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                }
                            }
                        } else if (i == last) {
                            trk[j].f0 = t->offs[f->priv->refs[i].chunk] - pos;
                            rem = len - trk[j].f0;
                            first = t->first[f->priv->refs[i].chunk];
                            num = t->num[f->priv->refs[i].chunk];
                            sum = 0;
                            if (t->f148 > 0) {
                                trk[j].time = mp4_frame_to_time(first, t) + t->f14c[first];
                                trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                            } else {
                                trk[j].time = mp4_frame_to_time(first, t);
                                trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                            }
                            for (k = 0; k < num; k++) {
                                sum += t->sizes[first + k];
                                if (rem < sum) {
                                    trk[j].size = rem;
                                    trk[j].kind = 1;
                                    sum -= rem;
                                    for (n = 0; sum > n * f->channels[j].fmt.f408; n++)
                                        ;
                                    n--;
                                    sum -= n * f->channels[j].fmt.f408;
                                    rem = sum;
                                    for (m = k + 1; m < num; m++) {
                                        sum += t->sizes[first + m];
                                        if (sum > f->channels[j].fmt.f408)
                                            break;
                                        rem = sum;
                                    }
                                    trk[j].fc = trk[j].size + rem + n * f->channels[j].fmt.f408;
                                    if (f->priv->refs[i].track == f->priv->f100)
                                        f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                    trk[j].f18 = first + k == t->nframes;
                                    return 0;
                                }
                                if (rem == sum) {
                                    trk[j].size = sum;
                                    trk[j].kind = 0;
                                    if (f->priv->refs[i].track == f->priv->f100)
                                        f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                    trk[j].f18 = first + k == t->nframes;
                                    return 0;
                                }
                            }
                            trk[j].f18 = first + k == t->nframes;
                            if (rem > sum) {
                                trk[j].size = sum;
                                trk[j].kind = 0;
                                if (f->priv->refs[i].track == f->priv->f100)
                                    f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                                return 0;
                            }
                        } else {
                            first = t->first[f->priv->refs[i].chunk];
                            num = t->num[f->priv->refs[i].chunk];
                            sum = 0;
                            if (t->f148 > 0) {
                                trk[j].time = mp4_frame_to_time(first, t) + t->f14c[first];
                                trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                            } else {
                                trk[j].time = mp4_frame_to_time(first, t);
                                trk[j].time = (trk[j].time * 1000000 + (t->timescale >> 1)) / t->timescale;
                            }
                            for (k = 0; k < num; k++)
                                sum += t->sizes[first + k];
                            trk[j].f0 = f->priv->tracks[f->priv->refs[i].track].offs[f->priv->refs[i].chunk] - pos;
                            trk[j].size = sum;
                            trk[j].kind = 0;
                            trk[j].f18 = first + k == t->nframes;
                            if (f->priv->refs[i].track == f->priv->f100)
                                f->priv->fc8 = f->priv->tracks[f->priv->f100].dur * first;
                        }
                    } else
                        return t->offs[f->priv->refs[i].chunk] - pos;
                }
            }
        }
    }
    return 0;
}
