/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strcat(char *to, const char *from);
int StarRec_PAL_fclose(void *file);
unsigned int StarRec_PAL_fwrite(const void *data, int size, int count, void *file);
void internStarRec_PAL_free(void *data);
void DsrPhase_2550(void **buffer) __asm__("FUN_0810cfac");
int DsrPhase_2549(void *buffer) __asm__("FUN_0810cf84");
int DataBuf_Read(void *buffer, short *data, int count) __asm__("FUN_0810ced0");
int DataBuf_Skip(void *buffer, int count) __asm__("FUN_0810cf58");
int Srec_FlushPcmFile(char *srec, struct SrecPcmFile *pcm) __asm__("FUN_080b35a4");

extern char s_081610c8[], s_081610ec[];

int Srec_FlushPcmFile(char *srec, struct SrecPcmFile *pcm)
{
    if (pcm) {
        int overflow = pcm->overflow;
        int count;
        short data[1024];

        if (overflow) {
            StarRec_PAL_strcpy(srec + 824, s_081610c8);
            StarRec_PAL_strcat(srec + 824, pcm->name);
            StarRec_PAL_fclose(pcm->file);
            DsrPhase_2550(&pcm->buffer);
            internStarRec_PAL_free(pcm);
            pcm = 0;
            return 21;
        }
        count = DsrPhase_2549(pcm->buffer);
        if (count > 0) {
            if (DataBuf_Read(pcm->buffer, data, count))
                return 21;
            if (DataBuf_Skip(pcm->buffer, count))
                return 21;
            if (count != StarRec_PAL_fwrite(data, 2, count, pcm->file)) {
                StarRec_PAL_strcpy(srec + 824, s_081610ec);
                StarRec_PAL_strcat(srec + 824, pcm->name);
                return 21;
            }
        }
    }
    return 0;
}
