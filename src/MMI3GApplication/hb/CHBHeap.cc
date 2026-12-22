/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c atomic_add_value=0x0804b1c8 atomic_sub_value=0x0804aac8 memcpy=0x08049910 memset=0x0804b7cc memcmp=0x0804b44c pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 __get_errno_ptr=0x0804acc0 */
#include "CHBHeap.h"
#include "CHBString.h"

extern "C" {
unsigned atomic_add_value(int *value, int count);
unsigned atomic_sub_value(int *value, int count);
void *memcpy(void *to, const void *from, size_t size);
void *memset(void *to, int value, size_t size);
int memcmp(const void *a, const void *b, size_t size);
int pthread_mutex_lock(int *mutex);
int pthread_mutex_unlock(int *mutex);
int *__get_errno_ptr();
}

void hbHeapReport(int code, const char *text, ...) __asm__("FUN_0808251c") __attribute__((noreturn));
void hbLogFailure(int code, const char *format, ...) __asm__("FUN_08082470") __attribute__((noreturn));
void hbTraceFile(CHBString &text, const CHBString &path, const CHBString &suffix) __asm__("FUN_0807ea8c");
void *hbTraceMalloc(size_t size) __asm__("FUN_0805e5e0");
void hbTraceFree(void *memory) __asm__("FUN_0805e7a0");

extern const char corruptedBlock[] __asm__("s_093d5934");
extern const char duplicatedFree[] __asm__("s_093d5954");
extern const char shmemPath[] __asm__("s_093d5a70");
extern const char assertSuffix[] __asm__("s_093d5a7c");
extern const char allocationFailed[] __asm__("s_093d5a80");

void *plainAllocate(void *memory, int size, CHBHeap *heap) __asm__("FUN_0807deb4");
void *plainFree(void *memory, CHBHeap *heap) __asm__("FUN_0807dee0");
void *taggedAllocate(void *memory, int size, CHBHeap *heap) __asm__("FUN_0807df2c");
void *taggedFree(void *memory, CHBHeap *heap) __asm__("FUN_0807df7c");
void *linkedAllocate(void *memory, int size, CHBHeap *heap) __asm__("FUN_0807dff4");
void *linkedFree(void *memory, CHBHeap *heap) __asm__("FUN_0807e064");
CHBHeapSize hbHeapUsed() __asm__("FUN_0807e478");
void hbRelease(void *memory) __asm__("FUN_0807e428");
void *hbCheckedMalloc(size_t size) __asm__("FUN_0807e774");
void *hbNewNoThrow(size_t size) __asm__("FUN_0807e74c");
void hbDeleteNoThrow(void *memory) __asm__("FUN_0807e788");
void hbDeleteArrayNoThrow(void *memory) __asm__("FUN_0807e7b0");

void *plainFree(void *memory, CHBHeap *heap)
{
    int *block = (int *)memory;
    if (block) {
        block--;
        int size = *block;
        atomic_sub_value(&heap->m_used, size);
        memset(block, heap->m_fillValue, (size + heap->m_overhead) * heap->m_fill);
    }
    return block;
}

void *taggedAllocate(void *memory, int size, CHBHeap *heap)
{
    int *block = (int *)memory;
    if (block) {
        *block++ = size;
        *block++ = heap->m_startTag;
        memcpy((char *)block + size, &heap->m_endTag, 4);
        atomic_add_value(&heap->m_used, size);
    }
    return block;
}

void *taggedFree(void *memory, CHBHeap *heap)
{
    int *block = (int *)memory;
    if (block) {
        int tag = *--block;
        int size = *--block;
        if (tag != heap->m_startTag || memcmp((char *)memory + size, &heap->m_endTag, 4) != 0)
            hbHeapReport(0, corruptedBlock);
        atomic_sub_value(&heap->m_used, size);
        memset(block, heap->m_fillValue, (size + heap->m_overhead) * heap->m_fill);
    }
    return block;
}

void *linkedAllocate(void *memory, int size, CHBHeap *heap)
{
    if (memory) {
        pthread_mutex_lock(heap->m_mutex);
        CHBHeapBlock *block = (CHBHeapBlock *)memory;
        block->m_next = 0;
        block->m_previous = 0;
        if (heap->m_first == 0) {
            heap->m_first = block;
            heap->m_last = block;
        } else {
            heap->m_last->m_next = block;
            block->m_previous = heap->m_last;
            heap->m_last = block;
        }
        memory = taggedAllocate(&block->m_size, size, heap);
        pthread_mutex_unlock(heap->m_mutex);
    }
    return memory;
}

void *linkedFree(void *memory, CHBHeap *heap)
{
    if (memory) {
        pthread_mutex_lock(heap->m_mutex);
        CHBHeapBlock *block = (CHBHeapBlock *)((char *)taggedFree(memory, heap) - 8);
        if (heap->m_last != 0 && heap->m_first != 0 && block->m_next == 0 && block->m_previous == 0)
            hbHeapReport(0, duplicatedFree);
        if (block->m_next)
            block->m_next->m_previous = block->m_previous;
        else
            heap->m_last = block->m_previous;
        if (block->m_previous)
            block->m_previous->m_next = block->m_next;
        else
            heap->m_first = block->m_next;
        block->m_next = 0;
        block->m_previous = 0;
        memory = block;
        pthread_mutex_unlock(heap->m_mutex);
    }
    return memory;
}

CHBHeap *CHBHeap::create()
{
    CHBHeap *heap = hbHeap;
    if (heap == 0) {
        hbHeap = &hbHeapStorage;
        heap = hbHeap;
        heap->m_used = 0;
        heap->m_flags = hbHeapFlags();
        heap->m_headerSize = 0;
        heap->m_overhead = 0;
        heap->m_allocateHook = 0;
        heap->m_freeHook = 0;
        heap->m_fill = 0;
        heap->m_fillValue = 0xcd;
        if (heap->m_flags) {
            heap->m_startTag = 0xabbaaffe;
            heap->m_endTag = 0xdeadbeef;
            heap->m_headerSize = 4;
            heap->m_overhead = 4;
            heap->m_allocateHook = plainAllocate;
            heap->m_freeHook = plainFree;
            if ((heap->m_flags >> 1 & 1) != 0) {
                heap->m_headerSize = 12;
                heap->m_overhead = 12;
                heap->m_allocateHook = taggedAllocate;
                heap->m_freeHook = taggedFree;
            }
            if ((heap->m_flags >> 3 & 1) != 0) {
                heap->m_headerSize = 20;
                heap->m_overhead = 12;
                heap->m_allocateHook = linkedAllocate;
                heap->m_freeHook = linkedFree;
            }
            if ((heap->m_flags >> 2 & 1) != 0)
                heap->m_fill = 1;
        }
    }
    return heap;
}

void *hbMalloc(size_t size)
{
    void *memory = 0;
    *__get_errno_ptr() = 0;
    if (size) {
        CHBHeap *heap = CHBHeap::instance();
        memory = hbTraceMalloc(size + heap->m_headerSize);
        if (heap->m_allocateHook)
            memory = heap->m_allocateHook(memory, size, heap);
    }
    return memory;
}

void hbFree(void *memory)
{
    if (memory) {
        CHBHeap *heap = CHBHeap::instance();
        if (heap->m_freeHook)
            memory = heap->m_freeHook(memory, heap);
        hbTraceFree(memory);
    }
}

void hbRelease(void *memory)
{
    if (memory) {
        CHBHeap *heap = CHBHeap::instance();
        if (heap->m_freeHook)
            memory = heap->m_freeHook(memory, heap);
        hbTraceFree(memory);
    }
}

CHBHeapSize hbHeapUsed()
{
    return CHBHeapSize(CHBHeap::instance()->m_used);
}

void *hbNew(size_t size)
{
    void *memory = hbMalloc(size);
    if ((memory == 0 && size != 0) != 0) {
        {
            CHBString path(shmemPath);
            CHBString suffix(assertSuffix);
            CHBString text;
            text.format(allocationFailed, size);
            hbTraceFile(text, path, suffix);
        }
        hbLogFailure(0, allocationFailed, size);
    }
    return memory;
}

void *operator new(size_t size) throw()
{
    return hbNew(size);
}

void *operator new[](size_t size) throw()
{
    return hbNew(size);
}

void operator delete(void *memory) throw()
{
    hbFree(memory);
}

void operator delete[](void *memory) throw()
{
    hbFree(memory);
}

void *hbCheckedMalloc(size_t size)
{
    return hbMalloc(size);
}

void *hbNewNoThrow(size_t size)
{
    return hbMalloc(size);
}

void hbDeleteNoThrow(void *memory)
{
    hbFree(memory);
}

void hbDeleteArrayNoThrow(void *memory)
{
    hbFree(memory);
}
