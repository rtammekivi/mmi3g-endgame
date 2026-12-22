/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_013(int profile, int id, int count) __asm__("FUN_080b5230");
void Feat_Compute(void *f204, void *f208, void *data, int size) __asm__("FUN_0810e4fc");
void Feat_ToInt(void *f208, struct SrecFrame *f212, void *f204) __asm__("FUN_0810e760");
int seg_GrobFein(struct Segmenter *search, struct SrecSegment *segment, int data) __asm__("FUN_080b2e38");
void seg_ItemEvaluate(struct SegFrame *frame, struct Segmenter *search) __asm__("FUN_080b2a00");
int Srec_026(struct Srec *srec, struct SrecPcm *pcm, struct Segmenter *search) __asm__("FUN_080b6b00");
int Srec_ProcessFeatures(struct Srec *srec, struct SrecFeature *features, int last) __asm__("FUN_080b76e4");

int Srec_ProcessFeatures(struct Srec *srec, struct SrecFeature *features, int last)
{
    struct SrecSession *session = &srec->session;
    struct Segmenter *search = srec->search;
    struct SrecSegment segment;
    struct SegFrame *frame = search->frames + search->f44;
    struct SegFrame *previous = seg_RingPrev(frame, search, 1);

    frame->f18 = -1;
    previous->f18 = -1;
    Srec_013(srec->profile, 5, 0);
    Feat_Compute(srec->f204, srec->f208, features->data, features->size);
    Srec_013(srec->profile, 5, 0);
    Feat_ToInt(srec->f208, srec->f212, srec->f204);
    segment.f0[0] = srec->f212->size;
    segment.f8 = 0;
    segment.f12 = 0;
    Srec_013(srec->profile, 8, 0);
    search->f172[0] = srec->signal->peak->f8;
    search->f172[1] = srec->signal->peak->f4;
    seg_GrobFein(search, &segment, srec->f212->data);
    Srec_013(srec->profile, 8, 0);
    srec->energy = frame->energy;
    if (session->running == 1 && search->state <= 1) {
        seg_ItemEvaluate(frame, search);
        if (search->state == 1)
            srec->f612 = 1;
        if (search->tooLong == 1)
            srec->f676 = 1;
        if (srec->f628) {
            int error = Srec_026(srec, session->pcm, search);

            if (error)
                return error;
        }
    }
    if (srec->progress.write) {
        struct SrecProgress progress;

        progress.last = last;
        progress.energy = srec->energy;
        srec->progress.write(srec->progress.context, 136, (struct SrecRecord *)&progress, srec->progress.user);
    }
    return 0;
}
