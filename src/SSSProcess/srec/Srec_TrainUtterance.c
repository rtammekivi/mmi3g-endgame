/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *internStarRec_PAL_realloc(void *data, unsigned int size);
void internStarRec_PAL_free(void *data);
unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *to, const char *from);
int StarRecNet_GrowRule(struct SrecLexicon *net, int rule, int size) __asm__("FUN_081034c0");
void StarRecNet_ResetRule(struct SrecLexicon *net, int rule) __asm__("FUN_08103e18");
int Srec_051(struct Srec *srec, int rule, int first, int last) __asm__("FUN_080b9814");
int Srec_052(struct Srec *srec, int *scores, int *total, int nwords, int first) __asm__("FUN_080b98fc");
int Srec_TrainUtterance(struct Srec *srec) __asm__("FUN_080b9b24");

int Srec_TrainUtterance(struct Srec *srec)
{
    int i;
    int count;
    int k;
    struct SrecTraining *training;
    int error = 0;
    int word;
    int rule;
    int length;
    int size;
    struct SrecLexicon *lexicon;
    struct SrecRule *rules;
    struct SrecWordList *node;
    struct SrecWordList *next;
    struct SrecResult *results = 0;
    int *scores = 0;
    int *best;
    int total = 0x2625a0;
    int first;
    int last;
    int limit;
    int nutterances;
    int n;
    int from;
    int to;
    struct SrecUtterance *utterance;

    rules = srec->lex->lexicon->rules;
    lexicon = srec->lex->lexicon;
    training = srec->training;
    rule = srec->lex->models->voice;
    length = training->utterance->nwords;
    if (!length)
        return 0;
    first = training->nwords;
    last = training->nwords + length;
    limit = rules[rule].nslots;
    nutterances = training->count;
    scores = internStarRec_PAL_calloc(length, sizeof(int));
    training->scores = internStarRec_PAL_realloc(training->scores, nutterances * sizeof(int *));
    if (!scores || !training->scores)
        error = -5;
    if (!error && rules[rule].nslots < last && !(error = StarRecNet_GrowRule(lexicon, rule, last))) {
        rules[rule].slots = internStarRec_PAL_realloc(rules[rule].slots, last * sizeof(struct SrecSlot));
        if (!rules[rule].slots)
            error = -5;
        for (word = limit; word < last; word++) {
            rules[rule].slots[word].list = internStarRec_PAL_calloc(sizeof(struct SrecWordList), 1);
            if (!rules[rule].slots[word].list)
                error = -5;
        }
        rules[rule].nslots = last;
        limit = last;
    }
    if (!error) {
        node = training->utterance->words;
        for (word = first; word < last; word++) {
            rules[rule].slots[word].list->text = node->text;
            node = node->next;
        }
        error = Srec_051(srec, rule, first, last - 1);
    }
    if (!error)
        error = Srec_052(srec, scores, &total, length, first);
    if (!error) {
        count = 0;
        for (i = 0; i < length; i++) {
            if (scores[i] < 0x2625a0)
                count++;
        }
        if (!count)
            count = 1;
        training->utterance->f44 = total;
        training->utterance->nwords = count;
        training->utterance->f28[0] = first;
        last = first + count;
        training->nwords = last;
        training->scores[nutterances - 1] = internStarRec_PAL_calloc(last, sizeof(int));
        if (!training->scores[nutterances - 1])
            error = -5;
        for (i = 0; i < nutterances - 1; i++) {
            training->scores[i] = internStarRec_PAL_realloc(training->scores[i], last * sizeof(int));
            if (!training->scores[i])
                error = -5;
        }
    }
    if (!error) {
        best = &training->scores[nutterances - 1][first];
        node = training->utterance->words;
        count = 0;
        i = 0;
        while (i < length - 1 && scores[i] == 0x2625a0) {
            next = node;
            node = node->next;
            internStarRec_PAL_free(next->text);
            next->text = 0;
            internStarRec_PAL_free(next);
            next = 0;
            i++;
        }
        if (i == length)
            best[count] = 0x2625a0;
        else
            best[count] = scores[i];
        count++;
        i++;
        training->utterance->words = node;
        for (; i < length; i++) {
            if (scores[i] == 0x2625a0) {
                next = node->next;
                node->next = next->next;
                internStarRec_PAL_free(next->text);
                next->text = 0;
                internStarRec_PAL_free(next);
                next = 0;
            } else {
                node = node->next;
                best[count] = scores[i];
                count++;
            }
        }
        node = training->utterance->words;
        for (word = first; word < last; word++) {
            size = StarRec_PAL_strlen(node->text);
            rules[rule].slots[word].list->text = internStarRec_PAL_calloc(1, size + 1);
            if (!rules[rule].slots[word].list->text) {
                error = -5;
            } else {
                StarRec_PAL_strcpy(rules[rule].slots[word].list->text, node->text);
                node = node->next;
            }
        }
        for (word = last; rules[rule].nslots > word; word++)
            rules[rule].slots[word].list->text = 0;
    }
    if (error) {
        for (word = first; rules[rule].nslots > word; word++)
            rules[rule].slots[word].list->text = 0;
    }
    StarRecNet_ResetRule(lexicon, rule);
    if (nutterances > 1 && !error) {
        length = training->utterance->nwords;
        if (!error)
            error = Srec_051(srec, rule, first, last - 1);
        if (!error) {
            results = srec->results;
            for (k = training->count - 2; k >= 0; k--) {
                srec->results = srec->results->next;
                if (!error) {
                    error = Srec_052(srec, &training->scores[k][first], &total, length, first);
                    training->utterance->f48[k] = total;
                }
            }
        }
        StarRecNet_ResetRule(lexicon, rule);
        srec->results = results;
        utterance = training->utterance;
        for (n = 0; n < nutterances - 1; n++) {
            utterance = utterance->next;
            from = utterance->f28[0];
            to = utterance->nwords + from;
            if (!error)
                error = Srec_051(srec, rule, from, to - 1);
            if (!error) {
                error = Srec_052(srec, &training->scores[nutterances - 1][from], &total, utterance->nwords, from);
                utterance->f48[nutterances - 1] = total;
            }
            StarRecNet_ResetRule(lexicon, rule);
        }
    }
    StarRecNet_ResetRule(lexicon, rule);
    internStarRec_PAL_free(scores);
    scores = 0;
    return error;
}
