struct VERulePattern {
    char *rulename;
    char *patternfile;
    struct VERulePattern *next;
};

struct VERulePatternList {
    void *cdispatcher;
    struct VERulePattern *head;
    void *mutex;
    void *promptMutex;
    void *requireMutex;
    void *promptData;
    char *promptName;
    const char *requiredPrompt;
    int promptLocked;
};

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_malloc(unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
char *SSVERulePatternList_GetPatternfile4VERule(struct VERulePatternList *list, const char *rulename)
    __asm__("FUN_0806ff4c");
struct VERulePattern *CreateVERulePatternListElement(struct VERulePatternList *list, const char *rulename,
                                                     const char *patternfile) __asm__("FUN_08070048");
int SSVERulePatternList_SetVERulePatternInList(struct VERulePatternList *list, const char *rulename,
                                               const char *patternfile) __asm__("FUN_0807015c");
int SSVERulePatternList_FindVERuleInList(struct VERulePatternList *list, const char *rulename, const char *patternfile)
    __asm__("FUN_0807030c");
int SSVERulePatternList_GetFileName4Rule(struct VERulePatternList *list, int number, const char *rulename,
                                         char **fileName) __asm__("FUN_080703f0");
void SSVERulePatternList_FreeList(struct VERulePatternList *list) __asm__("FUN_0806fee4");
int SSVERulePatternList_SetIncompleteEncodedVEPrompt(struct VERulePatternList *list, const char *name, void **data)
    __asm__("FUN_08070994");
int SSVERulePatternList_DeInit(struct VERulePatternList **list) __asm__("FUN_08070b3c");
int SSVERulePatternList_RequireVEPrompt(struct VERulePatternList *list, const char *name, int *require)
    __asm__("FUN_08070bc8");
int SSVERulePatternList_RemoveVEPrompt(struct VERulePatternList *list, const char *name) __asm__("FUN_08070c50");
int SSVERulePatternList_Clear(struct VERulePatternList *list) __asm__("FUN_08070e2c");
