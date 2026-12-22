/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

struct SrecSizes {
    int f0[4];
    int total;
};

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *text);
struct SrecLexicon *Srec_LoadLexicon(void *data) __asm__("FUN_08103894");
struct SrecFeatures *SAIPDevCBData_2376(struct SrecSizes *sizes) __asm__("FUN_08100cbc");
struct SrecModels *Srec_LoadModels(void *data) __asm__("FUN_0810da0c");
const char *StarRecNet_GetRuleName(struct SrecLexicon *net, int rule) __asm__("FUN_0810430a");
void Srec_FreePhon(struct SrecPhon **phon) __asm__("FUN_080c5c78");
extern const char srec_phonTag[] __asm__("d_0817f9b8");
struct SrecPhon *Srec_CreatePhon(int *version, struct SrecSizes *sizes, void *lexicon, void *models, int f52, int f56,
                                 int f60, int nstates, int f4576, int nframes, int *missing) __asm__("FUN_080c454c");

extern char s_0816178c[], s_08161794[], s_081617a0[], s_081617a8[], s_081617b0[];

struct SrecPhon *Srec_CreatePhon(int *version, struct SrecSizes *sizes, void *lexicon, void *models, int f52, int f56,
                                 int f60, int nstates, int f4576, int nframes, int *missing)
{
    struct SrecPhon *phon;
    int i;
    int n48;
    int n44;
    struct SrecTrace *lists;
    struct SrecFeatures *features;
    int silent;
    int nvoices;
    int k;
    int j;
    int name;
    int size;
    int found;

    phon = internStarRec_PAL_calloc(1, sizeof(struct SrecPhon));
    if (!phon)
        return 0;
    if (version)
        phon->version = *version;
    else
        phon->version = 7859;
    phon->history.f56 = 0;
    phon->nlists = 0;
    phon->nstates = nstates;
    phon->f4576 = f4576;
    phon->nframes = nframes;
    phon->f12 = srec_phonTag;
    phon->lexicon = Srec_LoadLexicon(lexicon);
    if (!phon->lexicon) {
        Srec_FreePhon(&phon);
        return 0;
    }
    sizes->total = 0;
    for (i = 0; i < phon->lexicon->nrules; i++) {
        if (phon->lexicon->sizes[i].count > 0)
            sizes->total += phon->lexicon->sizes[i].count;
    }
    features = phon->features = SAIPDevCBData_2376(sizes);
    if (!phon->features) {
        Srec_FreePhon(&phon);
        return 0;
    }
    n48 = features->f48;
    n44 = features->f44;
    phon->models = Srec_LoadModels(models);
    if (!phon->models) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->models->rules = internStarRec_PAL_calloc(phon->lexicon->nrules + 1, sizeof(int));
    if (!phon->models->rules) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->models->nrules = phon->lexicon->nrules + 1;
    silent = 1;
    found = 0;
    nvoices = phon->models->nvoices;
    if (phon->lexicon->nrules == 0) {
        silent = 0;
    } else {
        for (k = nvoices - 1; !found && k >= 0; k--) {
            const char *text = phon->models->strings + phon->models->voices[k].name;

            if (*text == '+' && StarRec_PAL_strcmp(text, s_0816178c) == 0) {
                silent = 0;
                found = 1;
            }
        }
    }
    if (silent == 1) {
        *missing = silent;
        Srec_FreePhon(&phon);
        return 0;
    }
    for (k = 0; k < phon->lexicon->nrules; k++) {
        const char *text = StarRecNet_GetRuleName(phon->lexicon, k);

        if (StarRec_PAL_strcmp(text, s_08161794) == 0) {
            found = 0;
            for (j = 0; j < nvoices && !found; j++) {
                if (StarRec_PAL_strcmp(phon->models->strings + phon->models->voices[j].name, s_0816178c) == 0) {
                    phon->models->rules[k] = ~j;
                    phon->models->voice = k;
                    found = 1;
                }
            }
        } else if (StarRec_PAL_strncmp(text, s_081617a0, 7) == 0) {
            found = 0;
            for (j = 0; j < nvoices && !found; j++) {
                name = phon->models->voices[j].name;
                size = StarRec_PAL_strlen(phon->models->strings + name);
                if (StarRec_PAL_strncmp(phon->models->strings + name, s_081617a8,
                                        4) == 0 && phon->models->strings[name + size - 1] == '+' && StarRec_PAL_strncmp(text + 7, phon->models->strings + name + 4, size - 5) == 0) {
                    phon->models->rules[k] = ~j;
                    found = 1;
                }
            }
        }
    }
    found = 0;
    for (j = 0; j < nvoices && !found; j++) {
        name = phon->models->voices[j].name;
        if (StarRec_PAL_strcmp(phon->models->strings + name, s_081617b0) == 0) {
            phon->models->rules[k] = ~j;
            phon->models->silence = k;
            found = 1;
        }
    }
    phon->f52 = f52;
    phon->f56 = f56;
    phon->f60 = f60;
    lists = &phon->trace;
    lists->f0 = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->f0) {
        Srec_FreePhon(&phon);
        return 0;
    }
    lists->links = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->links) {
        Srec_FreePhon(&phon);
        return 0;
    }
    lists->previous = internStarRec_PAL_calloc(nstates * nframes, sizeof(int));
    if (!lists->previous) {
        Srec_FreePhon(&phon);
        return 0;
    }
    lists = (struct SrecTrace *)&phon->history;
    {
        int *values;

        values = internStarRec_PAL_calloc(nstates, 3 * sizeof(int));
        if (!values) {
            Srec_FreePhon(&phon);
            return 0;
        }
        lists->f0 = values;
        values += nstates;
        lists->links = values;
        values += nstates;
        lists->previous = values;
    }
    phon->buffer = internStarRec_PAL_calloc(1, sizeof(struct SrecBuffer));
    if (!phon->buffer) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->buffer->size = 50;
    phon->buffer->last = -1;
    phon->paths.lengths = internStarRec_PAL_calloc(nstates, sizeof(int));
    if (!phon->paths.lengths) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f8 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f8) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f12 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f12) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f16 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f16) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f20 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f20) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f24 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f24) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f28 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f28) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f32 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f32) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f4444 = internStarRec_PAL_calloc(nstates, sizeof(int *));
    if (!phon->paths.f4444) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->nlists = nstates;
    for (i = 0; i < phon->nlists; i++) {
        phon->paths.f8[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f8[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f12[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f12[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f16[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f16[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f20[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f20[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f24[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f24[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f28[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f28[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f32[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f32[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
        phon->paths.f4444[i] = internStarRec_PAL_calloc(100, sizeof(int));
        if (!phon->paths.f4444[i]) {
            Srec_FreePhon(&phon);
            return 0;
        }
    }
    phon->paths.f36 = internStarRec_PAL_calloc(nstates, sizeof(int));
    if (!phon->paths.f36) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->paths.f40 = internStarRec_PAL_calloc(nstates, sizeof(int));
    if (!phon->paths.f40) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->history.beams = internStarRec_PAL_calloc(nframes, sizeof(int));
    if (!phon->history.beams) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->history.bests = internStarRec_PAL_calloc(nframes, sizeof(int));
    if (!phon->history.bests) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->history.gains = internStarRec_PAL_calloc(nframes, sizeof(int));
    if (!phon->history.beams) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->f28 = internStarRec_PAL_calloc(n48, sizeof(int));
    if (!phon->f28) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->f32 = internStarRec_PAL_calloc(n44, sizeof(int));
    if (!phon->f32) {
        Srec_FreePhon(&phon);
        return 0;
    }
    phon->history.levels = 0;
    phon->history.levels = internStarRec_PAL_calloc(201, sizeof(int));
    if (!phon->history.levels) {
        Srec_FreePhon(&phon);
        return 0;
    }
    return phon;
}
