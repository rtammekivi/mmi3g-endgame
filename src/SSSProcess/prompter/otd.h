struct OtdText {
    int id;
    unsigned short *text;
};

void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int StarRec_BStrStrLen(void *s, int *len);
int StarRec_BStrReadString16(void *s, unsigned short *buf);
int StarRec_BStrReadInt32(void *s, int *value);
int StarRec_BStrFindBlock(void *s, int id, int *size);
void OTD_FreeConceptStringArray(unsigned short ***list) __asm__("FUN_080e611c");
void OTD_FreeConceptNames(struct OtdText **list) __asm__("FUN_080e6164");
unsigned short *OTD_ReadString16(void *s) __asm__("FUN_080e61dc");
int OTD_LoadConceptNames(void *s, struct OtdText **list, int id) __asm__("FUN_080e6244");
int OTD_LoadConceptStringArray(void *s, unsigned short ***list, int id) __asm__("FUN_080e6338");
