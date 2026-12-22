/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZTV21CHuffmanDecompression=0x0982ae00 __udivsi3_i4=0x0804a33c */
#include "COrionDecompression.h"

extern const CGnTraceContext traceCreate __asm__("d_0982b48c");
extern const CGnTraceContext traceOverflow __asm__("d_0982b498");
extern const CGnTraceContext tracePlacement __asm__("d_0982b4a4");
extern const char s_false[] __asm__("s_0982b19c");
extern const char s_unknownCompression[] __asm__("s_0982b200");
extern const char s_internalSize[] __asm__("s_0982b248");
extern const char s_memoryOverflow[] __asm__("s_0982b164");
extern const char s_isInternal[] __asm__("s_0982b2d0");
extern const char s_placementBroken[] __asm__("s_0982b300");

void getTypeSize(EType type, unsigned short &alignment, unsigned short &size) __asm__("FUN_09254564");

bool CDecompression::create(ECompression compression, const unsigned char *type, COrionBitStream *stream, void *&memory,
                            CDecompression *&decompression, unsigned &size)
{
    switch (compression) {
    case Compression_Plain:
        return CPlainDecompression::create(static_cast<EType>(*type), stream, memory, decompression, size);
    case Compression_Bit:
        return CBitDecompression::create(static_cast<EType>(*type), stream, memory, decompression, size);
    case Compression_Huffman:
        return CHuffmanDecompression::create(static_cast<EType>(*type), stream, memory, decompression, size);
    default:
        GN_LIGHT_ASSERT(false, &traceCreate, GnError, 0x66, s_false, (s_unknownCompression));
        return false;
    }
}

bool CHuffmanDecompression::create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                                   unsigned &size)
{
    CHuffmanDecompression *&huffman = reinterpret_cast<CHuffmanDecompression *&>(decompression);
    huffman = new (memory) CHuffmanDecompression(stream);
    memory = static_cast<char *>(memory) + sizeof(CHuffmanDecompression);
    huffman->m_codeBits = SBitReader<unsigned short>::read(stream, 5) + 1;
    huffman->m_amount = SBitReader<unsigned>::read(stream, huffman->m_codeBits);
    unsigned char valueType = type;
    void *internalMemory = huffman->m_internal;
    CDecompression *internal;
    bool isCreated = CDecompression::create(static_cast<ECompression>(SBitReader<unsigned char>::read(stream, 8)),
                                            &valueType, stream, internalMemory, internal, size);
    GN_LIGHT_ASSERT(reinterpret_cast<unsigned>(internalMemory) - reinterpret_cast<unsigned>(huffman->internal()) <=
                        sizeof(huffman->m_internal),
                    &traceOverflow, GnFatal, 0x253, s_internalSize, (s_memoryOverflow));
    if (!isCreated || internal != huffman->internal()) {
        GN_LIGHT_ASSERT(internal == huffman->internal(), &tracePlacement, GnError, 0x257, s_isInternal,
                        (s_placementBroken));
        return false;
    }
    getTypeSize(type, huffman->m_alignment, huffman->m_size);
    huffman->m_distance = (alignUp(huffman->m_alignment, huffman->m_size) + 7) >> 3;
    huffman->m_size = (huffman->m_size + 7) >> 3;
    size = (huffman->m_distance + 2 * sizeof(SNode)) * huffman->m_amount - 12;
    return true;
}
