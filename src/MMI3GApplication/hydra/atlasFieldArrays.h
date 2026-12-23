#ifndef ATLASFIELDARRAYS_H
#define ATLASFIELDARRAYS_H

typedef unsigned long AtlasBool;

template <typename Value, int Bits, typename Target>
void readBitArray(const char *data, int stride, unsigned position, const void *, unsigned count, void *target,
                  int targetStride)
{
    const int shift = 32 - Bits - position % 8;
    unsigned left = count;
    const char *source = data + position / 8;
    char *out = static_cast<char *>(target);
    for (; left > 0; left--) {
        const unsigned bits = *reinterpret_cast<const unsigned char *>(source);
        *reinterpret_cast<Target *>(out) = static_cast<Value>(bits << shift) >> (32 - Bits);
        source += stride;
        out += targetStride;
    }
}

template <typename Index, typename Value, typename Target>
void readLookupArray(const char *data, int stride, unsigned position, const void *table, const unsigned count,
                     void *const target, int targetStride)
{
    const char *source = data + position;
    char *out = static_cast<char *>(target);
    for (unsigned left = count; left > 0; left--) {
        *reinterpret_cast<Target *>(out) = static_cast<const Value *>(table)[*reinterpret_cast<const Index *>(source)];
        source += stride;
        out += targetStride;
    }
}

template <typename Value, typename Target>
void readValueArray(const char *data, int stride, unsigned position, const void *, const unsigned count,
                    void *const target, int targetStride)
{
    const char *source = data + position;
    char *out = static_cast<char *>(target);
    for (unsigned left = count; left > 0; left--) {
        *reinterpret_cast<Target *>(out) = *reinterpret_cast<const Value *>(source);
        source += stride;
        out += targetStride;
    }
}

#define ATLAS_ARRAY_PARAMETERS const char *, int, unsigned, const void *, unsigned, void *, int

#endif
