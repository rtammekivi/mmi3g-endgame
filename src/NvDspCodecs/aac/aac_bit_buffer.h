#ifndef AAC_BIT_BUFFER_H
#define AAC_BIT_BUFFER_H

typedef struct {
    unsigned char *base;
    unsigned char *end;
    unsigned char *read_next;
    unsigned char *write_next;
    short read_position;
    short write_position;
    int bits_left;
    int size;
} AacBitBuffer;

void aac_bit_buffer_move(AacBitBuffer *buffer, unsigned char **address, short count);
void aac_skip_bits(AacBitBuffer *buffer, short count);
void aac_bit_buffer_attach(AacBitBuffer *buffer, unsigned char *base, unsigned size);
AacBitBuffer *aac_bit_buffer_init(AacBitBuffer *buffer, unsigned char *base, unsigned size);
void aac_bit_buffer_save(const AacBitBuffer *buffer, AacBitBuffer *copy);

#endif
