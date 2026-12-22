/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int DsrPhase_2616(struct SrecTraining *training) __asm__("FUN_08110278");
int DsrPhase_2622(struct SrecUtterance *utterance, int rule) __asm__("FUN_08110528");
void DsrPhase_2625(struct SrecTraining *training, int rule) __asm__("FUN_08110848");
int Srec_054(struct Srec *srec, int rule) __asm__("FUN_080ba434");
int Srec_TrainUtterance(struct Srec *srec) __asm__("FUN_080b9b24");
int Training_CheckRule(struct SrecTraining *training, int rule, int f540, int f536, int f532,
                       int first) __asm__("FUN_08110578");
int Srec_FinishTraining(struct Srec *srec, int rule, int *value, int *count, int **results) __asm__("FUN_080ba6e8");

int Srec_FinishTraining(struct Srec *srec, int rule, int *value, int *count, int **results)
{
    struct SrecResult *result = srec->results;
    struct SrecTraining *training = srec->training;
    struct SrecUtterance *utterance = training->utterance;
    int nutterances = training->count;
    int error = 0;
    int first;
    int second;
    int j;
    int i;
    int state;
    int failed = -5;
    int voice = srec->lex->models->voice;
    int entry;
    int silence = srec->lex->models->silence;
    int silent = srec->lex->models->rules[silence];

    if (!srec->training)
        return -128;
    srec->f620 = 0;
    srec->f624 = 64;
    if (silent >= 0)
        srec->lex->models->rules[silence] = ~silent;
    srec->lex->models->f244 = 1;
    i = training->done;
    while (i < nutterances && !error) {
        for (j = i; j < nutterances - 1; j++) {
            srec->results = srec->results->next;
            training->utterance = training->utterance->next;
        }
        training->count = i + 1;
        entry = srec->lex->models->rules[voice];
        if (entry < 0)
            srec->lex->models->rules[voice] = ~entry;
        error = Srec_TrainUtterance(srec);
        entry = srec->lex->models->rules[voice];
        if (entry >= 0)
            srec->lex->models->rules[voice] = ~entry;
        if (!error && !srec->f568)
            srec->f568 = DsrPhase_2616(training);
        srec->results = result;
        training->utterance = utterance;
        i++;
    }
    training->count = nutterances;
    training->done = i;
    if (!error) {
        if (srec->lex->models->rules[rule] < 0)
            srec->lex->models->rules[rule] = ~srec->lex->models->rules[rule];
        srec->lex->models->f240 = 1;
        for (i = 0; i < training->count; i++) {
            for (j = i; j < nutterances - 1; j++) {
                srec->results = srec->results->next;
                training->utterance = training->utterance->next;
            }
            state = DsrPhase_2622(training->utterance, rule);
            if (state != 1)
                error = Srec_054(srec, rule);
            srec->results = result;
            training->utterance = utterance;
        }
        if (srec->lex->models->rules[rule] >= 0)
            srec->lex->models->rules[rule] = ~srec->lex->models->rules[rule];
        srec->lex->models->f240 = 0;
    }
    srec->results = result;
    training->utterance = utterance;
    srec->lex->models->f244 = 0;
    if (!error) {
        first = Training_CheckRule(srec->training, rule, srec->f540, srec->f536, srec->f532, 1);
        if (first && !srec->f540) {
            first = failed;
            *value = training->utterance->f36;
        }
        DsrPhase_2625(srec->training, rule);
        second = Training_CheckRule(srec->training, rule, srec->f540, srec->f536, srec->f532, 0);
        if (training->nresults <= 1) {
            if (failed == first)
                return failed;
            switch (srec->f568) {
            case 0xce81:
                return -2;
            case 0xce82:
                return -7;
            default:
                return -8;
            case 0:
                switch (second) {
                case 0:
                    return -10;
                default:
                    return -4;
                }
            }
        }
    }
    *count = training->nresults;
    *results = training->results;
    return error;
}
