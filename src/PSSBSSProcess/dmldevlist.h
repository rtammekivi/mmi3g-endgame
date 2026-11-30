struct DmlMgrModelInfo {
    char vendor[128];
    char model[128];
    char version[128];
};

struct DmlMgrModel {
    char name[16];
    struct DmlMgrModelInfo info;
};

struct DmlMgrDevice {
    char addr[18];
    char pad12[2];
    unsigned int age;
    unsigned int nModels;
    struct DmlMgrModel models[8];
    unsigned int nServices;
    char services[8][32];
};

struct DmlMgrDeviceList {
    char name[40];
    unsigned int count;
    struct DmlMgrDevice *devices;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_fopen(const char *path, const char *mode) __asm__("FUN_080491b8");
int StarRec_PAL_fclose(void *fp) __asm__("FUN_0804767c");
unsigned int StarRec_Crc32Calc(const void *p, unsigned int len) __asm__("FUN_08046ba8");
unsigned int StarRec_PAL_fread(void *p, unsigned int size, unsigned int n, void *fp) __asm__("FUN_08048188");
unsigned int StarRec_PAL_fwrite(const void *p, unsigned int size, unsigned int n, void *fp) __asm__("FUN_08047510");

int DmlMgrDeviceList_Destroy(struct DmlMgrDeviceList **pp) __asm__("FUN_0804abcc");
int DmlMgrDeviceList_InitDevice(struct DmlMgrDevice *d) __asm__("FUN_0804ac14");
int DmlMgrDeviceList_Clear(struct DmlMgrDeviceList *l) __asm__("FUN_0804acc4");
int DmlMgrDeviceList_Create(struct DmlMgrDeviceList **pp, unsigned int n) __asm__("FUN_0804ad10");
int DmlMgrDeviceList_Find(struct DmlMgrDeviceList *l, const char *addr, unsigned int *idx) __asm__("FUN_0804adac");
int DmlMgrDeviceList_Remove(struct DmlMgrDeviceList *l, const char *addr) __asm__("FUN_0804ae14");
int DmlMgrDeviceList_Acquire(struct DmlMgrDeviceList *l, const char *addr, struct DmlMgrDevice **out)
    __asm__("FUN_0804ae68");
int DmlMgrDeviceList_AddService(struct DmlMgrDevice *d, const char *svc) __asm__("FUN_0804af84");
int DmlMgrDeviceList_FreeModel(struct DmlMgrDevice *d, struct DmlMgrModel **out) __asm__("FUN_0804b054");
int DmlMgrDeviceList_Get(struct DmlMgrDeviceList *l, const char *addr, struct DmlMgrDevice **out)
    __asm__("FUN_0804b0b4");
int DmlMgrDeviceList_FindModel(struct DmlMgrDevice *d, const char *name, struct DmlMgrModelInfo **out)
    __asm__("FUN_0804b10c");
int DmlMgrDeviceList_SetInfo(struct DmlMgrModelInfo *info, const char *vendor, const char *model, const char *version)
    __asm__("FUN_0804b180");
int DmlMgrDeviceList_ReadString(char *s, void *fp) __asm__("FUN_0804b220");
int DmlMgrDeviceList_ReadDevice(struct DmlMgrDevice *d, void *fp) __asm__("FUN_0804b284");
int DmlMgrDeviceList_WriteString(const char *s, void *fp) __asm__("FUN_0804b408");
int DmlMgrDeviceList_WriteDevice(struct DmlMgrDevice *d, void *fp) __asm__("FUN_0804b478");
int DmlMgrDeviceList_Save(void *list, const char *path) __asm__("FUN_0804b5c4");
int DmlMgrDeviceList_Load(void *list, const char *path) __asm__("FUN_0804b694");
