#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include "device.h"
#include "hblog.h"

uintptr_t cpu_map(uint32_t base, uint32_t size)
{
    void *vaddr;

    vaddr = mmap_device_memory(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, base);
    if (vaddr == MAP_FAILED)
        hb_error("Can't map CPU-Range memory");
    return (uintptr_t)vaddr;
}
