#include "h264_error.h"

unsigned H264(show_bits)(Bitstream *bits, int count)
{
    unsigned position = bits->position;
    unsigned end = count + (position & 31);
    unsigned index = (position >> 5) + (end >> 5);
#ifdef H264_MAIN
    unsigned next;

    next = ((end & 31) != 0) * (bits->data[index] >> (32 - (end & 31))) * (end >> 5);
    return bits->data[position >> 5] << (position & 31) >> (32 - count) | next;
#else
    unsigned value = bits->data[position >> 5] << (position & 31);
    unsigned next = index > bits->size >> 5 ? 0 : ((end & 31) != 0) * (bits->data[index] >> (32 - (end & 31))) * (end >> 5);

    value = value >> (32 - count);
    value |= next;
    return value;
#endif
}

unsigned H264(read_bits)(Bitstream *bits, int count)
{
    unsigned position = bits->position;
    unsigned char offset = position & 31;
    unsigned value = bits->data[position >> 5];
    int crossing;
    unsigned char remainder;

    bits->position += count;
    value <<= offset;
    crossing = (offset + count) >> 5;
    if (bits->position > bits->size)
        H264(error)(ERROR_READ_PAST_END, bits->decoder);
    remainder = bits->position & 31;
    value = (crossing & (remainder != 0)) * (bits->data[bits->position >> 5] >> (32 - remainder)) | value >> (32 - count);
    return value;
}

unsigned char H264(read_bit)(Bitstream *bits)
{
    unsigned position = bits->position;
    unsigned value = bits->data[position >> 5] >> (31 - (position & 31));

    bits->position++;
    if (bits->position > bits->size)
        H264(error)(ERROR_READ_BIT_PAST_END, bits->decoder);
    return value & 1;
}

int H264(skip_bits)(Bitstream *bits, int count)
{
    bits->position += count;
    if (bits->position > bits->size)
        H264(error)(ERROR_SKIP_PAST_END, bits->decoder);
    return 1;
}
