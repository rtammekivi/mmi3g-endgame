/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecRules {
    int f0;
    void *f4;
    int f8;
    void *f12;
    void *f16;
    int f20;
    void *f24;
    short f28;
    int f32;
};

struct StarRecSlms {
    int f0;
    int values[25];
    int f104;
    void *f108;
    void *f112;
    int f116;
    void *f120;
    void *f124;
    int f128;
    void *f132;
    int f136;
    void *f140;
    void *f144;
    int f148;
    void *f152;
    int f156;
    int f160;
    void *f164;
};

extern struct StarRecRef *StarRec_refs[64] __asm__("d_081808c8");
extern int StarRec_refsReady __asm__("d_0817fd8c");
extern char s_0817956c[], s_081796dc[];

void closefile(int fd, const char *path, const char *mode, int flags);
void IntTable_InitOnce(void *table, int *initialized) __asm__("FUN_080fe2e0");
int StarRecRef_Open(const char *name, const char *path, const char *mode, int *fd, struct StarRecRef **refs,
    int *index, int *created) __asm__("FUN_080fe304");
int StarRecFile_Open(int fd, struct StarRecHeader *header) __asm__("FUN_080ffda0");
int StarRecFile_End(int fd) __asm__("FUN_08100290");
int StarRecFile_Skip(int fd) __asm__("FUN_08100468");
int LangSet_Read(int fd, int size, void **out) __asm__("FUN_08108b70");
int HwDsr_ReadArdFile(const char *name, const char *path, const char *mode, struct StarRec **out)
    __asm__("FUN_080ff0cc");

static inline int readLangSet(int fd, int size, void **out)
{
    int err = LangSet_Read(fd, size, out);

    if (err == STARREC_OK)
        err = StarRecFile_End(fd);
    else if (err & 16)
        err = STARREC_ERROR_MEMORY;
    else if (err & 13)
        err = STARREC_ERROR_DATA;
    else
        err = STARREC_ERROR_READ;
    return err;
}

static inline void setModel(struct StarRecModel **out, struct StarRecModel **model,
    enum StarRecError *err)
{
    int proto = (*model)->f36 != 0;
    int gamat = (*model)->f40 != 0;
    int mvec = (*model)->f44 != 0;
    int offset = (*model)->f48 != 0;
    int same = 0;

    if (proto == gamat && gamat == mvec && mvec == offset)
        same = 1;
    if (proto == 0 && same == 1) {
        *out = 0;
        STARREC_FREE(*model);
    } else {
        *out = *model;
        if (*err == STARREC_OK && same != 1)
            *err = STARREC_ERROR_DATA;
    }
}

static inline int readArd(int fd, const char *path, struct StarRec **handle)
{
    char name[] = "HwDsr_ReadArdFile";
    struct StarRecHeader header;
    int *slmConfig;
    int *appConfig;
    struct StarRecModel *model;
    enum StarRecError err;
    struct StarRec *rec;
    struct StarRecLexicon *lexicon;
    struct StarRecRules *rules;
    struct StarRecDict *dict;
    struct StarRecSlms *slms;
    struct StarRecHmm *hmm;
    int nstates;
    int ret;

    rec = *handle = internStarRec_PAL_calloc(1, sizeof(struct StarRec));
    lexicon = internStarRec_PAL_calloc(1, sizeof(struct StarRecLexicon));
    rules = internStarRec_PAL_calloc(1, sizeof(struct StarRecRules));
    dict = internStarRec_PAL_calloc(1, sizeof(struct StarRecDict));
    slms = internStarRec_PAL_calloc(1, sizeof(struct StarRecSlms));
    model = internStarRec_PAL_calloc(1, sizeof(struct StarRecModel));
    nstates = 0;
    if (rec == 0 || model == 0 || lexicon == 0 || rules == 0 || dict == 0 || slms == 0) {
        STARREC_FREE(model);
        STARREC_FREE(rec);
        STARREC_FREE(lexicon);
        STARREC_FREE(rules);
        STARREC_FREE(dict);
        STARREC_FREE(slms);
        closefile(fd, path, s_0817956c, 0);
        *handle = 0;
        return 4;
    }
    model->f20 = 0;
    model->f24 = 0;
    model->f28 = 0;
    model->f32 = 0;
    model->f36 = 0;
    model->f40 = 0;
    model->f44 = 0;
    model->f48 = 0;
    rec->lexicon = lexicon;
    rec->f4 = rules;
    rec->dict = dict;
    rec->f12 = slms;
    rec->f28 = 0;
    rec->model = 0;
    hmm = &lexicon->hmm;
    rec->f40 = 0;
    rec->f44 = 0;
    rec->f48 = 0;
    err = STARREC_OK;
    do {
        err = StarRecFile_Open(fd, &header);
        if (err != STARREC_OK)
            break;
        if (header.f8 != 0 || header.f16 != 1 || header.f20 != 1)
            err = STARREC_ERROR_TYPE;
        if (StarRec_PAL_strcmp(header.name, "DSR_APPCONFIG") == 0) {
            err = STARREC_ERROR_VERSION;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_APPCONFIG") == 0) {
            unsigned int *data;
            unsigned int i;

            if (header.type != 3) {
                err = STARREC_ERROR_TYPE;
                break;
            }
            data = internStarRec_PAL_malloc(header.count * 4);
            if (data == 0) {
                err = STARREC_ERROR_MEMORY;
                break;
            }
            err = StarRecFile_ReadInts(fd, data);
            if (err != STARREC_OK)
                break;
            for (i = 0; i < header.count && err == STARREC_OK; i += (data[i] & ~0x7f00) + 1) {
                unsigned int size = data[i] & ~0x7f00;
                unsigned int pos = i + 1;
                switch (data[i] & 0x7f00) {
                case 'H' << 8:
                    lexicon->f0 = data[pos++];
                    lexicon->f12 = data[pos++];
                    lexicon->f8 = data[pos++];
                    lexicon->f20 = data[pos++];
                    lexicon->f28 = data[pos++];
                    lexicon->f36 = data[pos++];
                    lexicon->f16 = data[pos++];
                    break;
                case 'C' << 8:
                    hmm->f0 = data[pos++];
                    hmm->f4 = data[pos++];
                    hmm->f8 = data[pos++];
                    break;
                case 'I' << 8:
                    if (size <= 4) {
                        err = STARREC_ERROR_END;
                    } else {
                        rules->f0 = data[pos++];
                        rules->f8 = data[pos++];
                        rules->f20 = data[pos++];
                        rules->f28 = data[pos++];
                        rules->f32 = data[pos++];
                    }
                    break;
                case 'P' << 8:
                    if (size >= 1 && size <= 7)
                        err = STARREC_ERROR_DATA;
                    break;
                case 'L' << 8:
                    dict->f0 = data[pos++];
                    dict->f8 = data[pos++];
                    dict->f12 = data[pos++];
                    dict->f16 = data[pos++];
                    dict->f24 = data[pos++];
                    dict->f32 = data[pos++];
                    dict->f40 = data[pos++];
                    dict->nlocal = data[pos++];
                    dict->nglobal = data[pos++];
                    dict->f72 = data[pos++];
                    if (pos < i + size + 1)
                        dict->nshared = data[pos++];
                    else
                        dict->nshared = 0;
                    break;
                case 'M' << 8:
                    pos++;
                    pos++;
                    pos++;
                    pos++;
                    pos++;
                    slms->f104 = data[pos++];
                    slms->f116 = data[pos++];
                    pos++;
                    slms->f128 = data[pos++];
                    slms->f136 = data[pos++];
                    pos++;
                    slms->f148 = data[pos++];
                    if (pos < i + size + 1) {
                        if (i + size + 1 - pos <= 22) {
                            err = STARREC_ERROR_DATA;
                        } else {
                            int j;

                            for (j = 0; j < 21; j++)
                                pos++;
                            slms->f156 = data[pos++];
                            slms->f160 = data[pos++];
                        }
                    } else {
                        int j;

                        for (j = 0; j < 21; j++)
                            slms->values[4 + j] = 0;
                        slms->f156 = -1;
                        slms->f160 = 0;
                    }
                    break;
                }
            }
            internStarRec_PAL_free(data);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_MOD_MODELS") == 0
            || StarRec_PAL_strcmp(header.name, "DSR_INT_MOD_MODELS_LE") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &lexicon->f4);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_MOD_TRANS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &lexicon->f32);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_MOD_START") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &lexicon->f40);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_MODEL_STATES") == 0) {
            err = StarRecFile_Skip(fd);
            nstates++;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_MODEL_STATES") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &lexicon->f24);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_BMATIDXDIFFPROB") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &hmm->f16);
        } else if (StarRec_PAL_strcmp(header.name, "BMATROW0_I") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &lexicon->f44);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_PTV_PROTO") == 0) {
            err = StarRecFile_Skip(fd);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_PTV_PROTO") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &model->f36);
            model->f0 = header.count;
            model->f52 = header.f16;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_PTV_GAMAT") == 0) {
            err = StarRecFile_Skip(fd);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_PTV_GAMAT") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &model->f40);
            model->f8 = header.count;
            model->f56 = header.f16;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_PTV_MVEC") == 0) {
            err = StarRecFile_Skip(fd);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_PTV_MVEC") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &model->f44);
            model->f12 = header.count;
            model->f60 = header.f16;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_PTV_OFFSETPROD") == 0) {
            err = StarRecFile_Skip(fd);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_PTV_OFFSETPROD") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &model->f48);
            model->f16 = header.count;
            model->f64 = header.f16;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_BMATSTAOFFSET") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &hmm->f20);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_RUL_RULES") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &rules->f4);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_RUL_STRINGS") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &rules->f12);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_RUL_MONOPHONES") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &rules->f16);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_RUL_RANGES") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &rules->f24);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_TREE") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &dict->f4);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_MODSTRINGS") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &dict->f20);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_BACKPTR") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &dict->f28);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_WORDTYPE") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &dict->f52);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_LEXSTRING_INDEX") == 0) {
            err = StarRecFile_LoadInts(fd, &header, (void **)&dict->wordOffsets);
            dict->f36 = header.count;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_LEXSTRING") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, (void **)&dict->words);
            dict->f40 = header.count;
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_RULES") == 0) {
            err = StarRecFile_LoadInts(fd, &header, (void **)&dict->names);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LEX_RULENAMES") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, (void **)&dict->text);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_G2P") == 0) {
            err = readLangSet(fd, header.count, &rec->f28);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_SUBSETSTRING") == 0) {
            err = StarRecFile_LoadBytes(fd, &header, &slms->f108);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LMD_SLMS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f112);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LMD_WORDS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f120);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_LMD_WORDPROBS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f124);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LMD_GROUPS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f132);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LMD_PREDGROUP") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f140);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_INT_LMD_TRANSPROBS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f144);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_FLOAT_LMD_FIRSTNODES") == 0) {
            err = StarRecFile_LoadShorts(fd, &header, &slms->f152);
        } else if (StarRec_PAL_strcmp(header.name, "DSRREF_LMD_PSPHCONTEXTS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &slms->f164);
        } else if (StarRec_PAL_strcmp(header.name, "SWREC_ID_DSR_INT_LMDCONFIG") == 0) {
            slmConfig = 0;
            err = StarRecFile_LoadInts(fd, &header, (void **)&slmConfig);
            if (err == STARREC_OK) {
                unsigned int i;

                slms->f0 = slmConfig[0];
                for (i = 0; i < 25 && i < header.count - 1; i++)
                    slms->values[i] = slmConfig[i + 1];
                for (; i < 25; i++)
                    slms->values[i] = 0;
            }
            STARREC_FREE(slmConfig);
        } else if (StarRec_PAL_strcmp(header.name, "SWREC_ID_DSR_INT_APPCONFIG") == 0) {
            appConfig = 0;
            err = StarRecFile_LoadInts(fd, &header, (void **)&appConfig);
            if (err == STARREC_OK) {
                hmm->f0 = appConfig[0];
                hmm->f4 = appConfig[1];
                hmm->f8 = appConfig[2];
                hmm->f12 = appConfig[3];
            }
            STARREC_FREE(appConfig);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_PARSER_GRAMMAR") == 0) {
            rec->f52 = header.count;
            err = StarRecFile_LoadInts(fd, &header, &rec->f48);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_PARSER_WORDS_REC2PARS") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &rec->f44);
        } else if (StarRec_PAL_strcmp(header.name, "DSR_PARSER_WORDS_PARS2REC") == 0) {
            err = StarRecFile_LoadInts(fd, &header, &rec->f40);
        } else {
            err = StarRecFile_Skip(fd);
        }
    } while (err == STARREC_OK);
    if (err == STARREC_ERROR_END)
        err = STARREC_OK;
    else if (err != STARREC_OK)
        StarRecFile_Skip(fd);
    closefile(fd, path, s_0817956c, 0);
    setModel(&rec->model, &model, &err);
    ret = 0;
    if (err == STARREC_OK) {
        if (rec->lexicon == 0) {
            ret = 6;
        } else if (lexicon->f24 == 0 && nstates > 0) {
            ret = 9;
        } else {
            if (lexicon->f4 == 0 || lexicon->f24 == 0 || (lexicon->f32 == 0 && lexicon->f28 > 0)
                || (lexicon->f40 == 0 && lexicon->f36 > 0))
                ret = 6;
            if (hmm == 0)
                ret = 6;
            else if (hmm->f16 == 0 || hmm->f20 == 0)
                ret = 6;
            if (rec->dict == 0)
                ret = 6;
            if (rec->f12 == 0)
                ret = 6;
            if (rec->f28 == 0)
                ret = 6;
        }
    } else if (err == STARREC_ERROR_MEMORY) {
        ret = 4;
    } else if (err == STARREC_ERROR_DATA) {
        ret = 7;
    } else if (err == STARREC_ERROR_VERSION) {
        ret = 6;
    } else {
        ret = 2;
    }
    if (ret != 0)
        StarRec_Free(&rec);
    return ret;
}

int HwDsr_ReadArdFile(const char *name, const char *path, const char *mode, struct StarRec **out)
{
    int index;
    int created;
    int fd;
    int ret;

    IntTable_InitOnce(StarRec_refs, &StarRec_refsReady);
    ret = StarRecRef_Open(name, path, mode, &fd, StarRec_refs, &index, &created);
    if (ret != 0)
        return ret;
    StarRec_refs[index]->refs++;
    if (created) {
        ret = readArd(fd, path, (struct StarRec **)&StarRec_refs[index]->owner);
        if (ret != 0) {
            if (StarRec_refs[index] != 0)
                StarRec_Free((struct StarRec **)&StarRec_refs[index]->owner);
            return ret;
        }
        StarRec_GetParam(StarRec_refs[index]->data, "OutFont: ", s_081796dc,
            ((struct StarRec *)StarRec_refs[index]->owner)->outFont);
    }
    *out = StarRec_refs[index]->owner;
    return 0;
}
