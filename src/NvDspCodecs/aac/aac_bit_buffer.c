#include "aac_basic_ops.h"
#include "aac_bit_buffer.h"

void aac_bit_buffer_move(AacBitBuffer *buffer, unsigned char **address, short count)
{
    *address += count;
    if (*address > buffer->end) {
        *address = *address + (buffer->base - buffer->end) - 1;
    }
    if (*address < buffer->base) {
        *address = *address + (buffer->end - buffer->base) + 1;
    }
}

void aac_skip_bits(AacBitBuffer *buffer, short count)
{
    short bytes;

    if (count) {
        buffer->read_position = sub16(buffer->read_position, count);
        bytes = shr16(buffer->read_position, 3);
        buffer->read_position = sub16(buffer->read_position, shl16(bytes, 3));
        if (bytes)
            aac_bit_buffer_move(buffer, &buffer->read_next, negate16(bytes));
        buffer->bits_left = _ssub(buffer->bits_left, count);
    }
}

void aac_bit_buffer_attach(AacBitBuffer *buffer, unsigned char *base, unsigned size)
{
    buffer->base = base;
    buffer->end = base + size - 1;
    buffer->read_next = base;
    buffer->write_next = base;
    buffer->write_position = 7;
    buffer->read_position = 7;
    buffer->bits_left = size << 3;
    buffer->size = size << 3;
}

AacBitBuffer *aac_bit_buffer_init(AacBitBuffer *buffer, unsigned char *base, unsigned size)
{
    buffer->base = base;
    buffer->end = base + size - 1;
    buffer->read_next = base;
    buffer->write_next = base;
    buffer->write_position = 7;
    buffer->read_position = 7;
    buffer->bits_left = 0;
    buffer->size = size << 3;
    return buffer;
}

void aac_bit_buffer_save(const AacBitBuffer *buffer, AacBitBuffer *copy)
{
    *copy = *buffer;
}
