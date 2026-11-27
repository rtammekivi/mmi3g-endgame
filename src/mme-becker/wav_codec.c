struct ima_state {
    int predictor;
    int index;
};

extern int wav_ulaw_base[] __asm__("d_08224d10");
extern int wav_ima_index[] __asm__("d_08224d30");
extern int wav_ima_step[] __asm__("d_08224d70");

short wav_ulaw_to_linear(unsigned char u)
{
    unsigned seg;
    unsigned d;
    int t;

    u = ~u;
    seg = (u >> 4) & 7;
    d = (u & 15) << (seg + 3);
    t = wav_ulaw_base[seg] + d;
    if (!(u & 0x80))
        t = -t;
    return (short)t;
}

short wav_ima_decode(unsigned char nib, struct ima_state *s)
{
    int step = wav_ima_step[s->index];
    int diff = step >> 3;

    if (nib & 1)
        diff += step >> 2;
    if (nib & 2)
        diff += step >> 1;
    if (nib & 4)
        diff += step;
    if (nib & 8)
        diff = -diff;
    s->predictor += diff;
    if (s->predictor > 32767)
        s->predictor = 32767;
    else if (s->predictor < -32768)
        s->predictor = -32768;
    s->index += wav_ima_index[nib];
    if (s->index < 0)
        s->index = 0;
    else if (s->index > 88)
        s->index = 88;
    return s->predictor;
}
