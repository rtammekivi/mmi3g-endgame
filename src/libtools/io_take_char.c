typedef struct IoBuf { unsigned char *base; char *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct Io { int w0[7]; IoBuf *buf; int w32[2]; int endian; unsigned csize; } Io;

int FUN_0001a21c(Io *h, unsigned *c)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (c == 0)
        rc = 2;
    else {
        switch (h->csize) {
        default:
            rc = 10;
            break;
        case 0:
            *c = (unsigned char)*h->buf->pos;
            h->buf->pos++;
            h->buf->left--;
            break;
        case 2: {
            if (h->endian == 1)
                *c = (h->buf->pos[0] << 24) | ((unsigned char)h->buf->pos[1] << 16) | ((unsigned char)h->buf->pos[2] << 8) | (unsigned char)h->buf->pos[3];
            else
                *c = (h->buf->pos[3] << 24) | ((unsigned char)h->buf->pos[2] << 16) | ((unsigned char)h->buf->pos[1] << 8) | (unsigned char)h->buf->pos[0];
            h->buf->pos += 4;
            h->buf->left -= 4;
            break;
        }
        case 1: {
            if (h->endian == 1)
                *c = ((unsigned char)h->buf->pos[0] << 8) | (unsigned char)h->buf->pos[1];
            else
                *c = ((unsigned char)h->buf->pos[1] << 8) | (unsigned char)h->buf->pos[0];
            h->buf->pos += 2;
            h->buf->left -= 2;
            break;
        }
        }
    }
    return rc;
}
