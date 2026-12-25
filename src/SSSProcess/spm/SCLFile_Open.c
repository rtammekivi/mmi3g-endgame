/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int StarRec_IoFileCRCInit(void **file, const char *path, int mode, int flags);
int StarRec_BStrOpenEx(void **bstr, void *io, int mode, int tag, int version, int flags);
int StarRec_BStrGetVersion(void *bstr, int *version);
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
int SCLList_Contains(struct SCLList *list, const char *name) __asm__("FUN_08084210");
int SCLList_Lock(struct SCLList *list, const char *name, struct SCL **scl) __asm__("FUN_080840c0");
int SCLFile_ReadSections(struct SCLFile *file) __asm__("FUN_08082c68");
int SCL_IsSingle(struct SCL *scl, int *single) __asm__("FUN_080848ae");
int SCL_HasPattern(struct SCL *scl, int *has) __asm__("FUN_08084a34");
int SCLFile_Open(const char *name, struct SCLFile **out, int *inList, int *single, int *section, struct SCLList *lists,
                 void *cdispatcher) __asm__("FUN_0808306c");

extern char s_0814a4dc[];

int SCLFile_Open(const char *name, struct SCLFile **out, int *inList, int *single, int *section, struct SCLList *lists,
                 void *cdispatcher)
{
    int res = 0;
    char *p;
    char *path = 0;
    void *bstr = 0;
    struct SCL *scl = 0;
    struct SCLFile *file = 0;
    int i;
    const char *sub;
    int ret = 1;
    void *io = 0;
    int has = 1;

    if (name == 0 || out == 0 || inList == 0 || single == 0 || section == 0 || lists == 0 || cdispatcher == 0) {
        ret = 0;
    } else {
        *inList = 0;
        *out = 0;
        *section = 0;
        if ((file = internStarRec_PAL_malloc(sizeof(*file))) == 0) {
            ret = 0;
        } else {
            file->scl = 0;
            file->mode = 1;
            file->bstr = 0;
            file->io = 0;
            file->version = 0;
            file->sectionCount = 0;
            file->sectionTags = 0;
            file->sectionVersions = 0;
            file->sectionNames = 0;
        }
        if (file != 0 && ret == 1) {
            if (SCLList_Contains(lists, name) == 1) {
                *inList = 1;
                file->version = 3;
                if (SCLList_Lock(lists, name, &scl) != 1) {
                    ret = 0;
                } else {
                    file->mode = 1;
                    file->scl = scl;
                    if (SCL_IsSingle(scl, single) != 1)
                        ret = 0;
                    else if (*single == 1)
                        file->version = 4;
                    else if (SCL_HasPattern(scl, &has) != 1)
                        ret = 0;
                    else if (has == 1)
                        file->version = 2;
                }
            } else {
                sub = 0;
                i = 0;
                p = StarRec_PAL_strchr(name, '<');
                if (p != 0)
                    sub = p + 1;
                if (SPMCheckSCL(cdispatcher, name, &path) != 1) {
                    ret = 0;
                } else if (StarRec_IoFileCRCInit(&io, path, 2, 0) != 0) {
                    ret = 0;
                } else {
                    *inList = 0;
                    if (StarRec_BStrOpenEx(&bstr, io, 0, 0x53434c53, 5, 1) != 0) {
                        ret = 0;
                    } else if (StarRec_BStrGetVersion(bstr, &file->version) != 0) {
                        ret = 0;
                    } else {
                        file->bstr = bstr;
                        file->mode = 0;
                        file->io = io;
                        if (file->version == 4 || file->version == 5)
                            *single = 1;
                        else if (file->version == 1)
                            ret = 0;
                        else
                            *single = 0;
                    }
                }
                if (ret == 1 && file->version == 5) {
                    if (SCLFile_ReadSections(file) != 1) {
                        ret = 0;
                    } else if (sub != 0) {
                        for (i = 1; i < file->sectionCount; i++) {
                            if (StarRec_PAL_strcmp(sub, file->sectionNames[i]) == 0 && file->sectionTags[i] == 0x53434c53) {
                                *section = i;
                                file->version = file->sectionVersions[i];
                            }
                        }
                        if (*section == 0) {
                            CDispatcher_SendError2Router(cdispatcher, s_0814a4dc);
                            ret = 0;
                        }
                    }
                }
            }
        }
    }
    if (ret == 0 && file != 0) {
        if (file->bstr != 0)
            StarRec_BStrClose(&file->bstr);
        if (file->io != 0)
            StarRec_IoFileClose(&io);
        internStarRec_PAL_free(file);
        file = 0;
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    if (out != 0)
        *out = file;
    return ret;
}
