#include "conn.h"

int multifile_receive(conn_t *conn, const char *data, int size, buffer_t *buf) __asm__("FUN_08047980");
int multicons_switch(multicons_t *mc, char channel, buffer_t *buf) __asm__("FUN_08047700");
int multicons_fill(multicons_t *mc, const char *data, int size, buffer_t *buf) __asm__("FUN_08047820");

int multifile_receive(conn_t *conn, const char *data, int size, buffer_t *buf)
{
    unsigned int n = 0;
    multicons_t *mc;
    multifile_t *mf;
    int len;
    int written;

    if (data == NULL || buf == NULL || size <= 0 || conn == NULL)
        return 0;
    mc = conn->multicons;
    if (mc != NULL) {
        mf = conn->multifile;
        if (mf != NULL) {
            while (n < size) {
                switch (mf->state) {
                case 0:
                    mf->channel = data[n++];
                    mf->state = 1;
                    mf->offset = 0;
                    break;
                case 1:
                    mf->length = (unsigned char)data[n++];
                    mf->state = 2;
                    break;
                case 2:
                    len = mf->length - mf->offset > size - n ? size - n : mf->length - mf->offset;
                    if (conn->buffers->out->first->used == 0)
                        conn->buffers->out->first->channel = mf->channel;
                    if (multicons_switch(mc, mf->channel, buf) == 0)
                        return n;
                    written = multicons_fill(mc, data + n, len, buf);
                    n += written;
                    mf->offset += written;
                    if (written < len)
                        return n;
                    if (mf->offset == mf->length)
                        mf->state = 0;
                    break;
                default:
                    mf->state = 0;
                    break;
                }
            }
            return n;
        }
    }
    return 0;
}
