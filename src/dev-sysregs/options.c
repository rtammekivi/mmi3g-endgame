#include <ctype.h>
#include <dlfcn.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int parse_options(int argc, char *argv[], area_t *areas)
{
    int ret = 0;
    char *dll = NULL;
    int c;
    char *end;
    unsigned long value;
    unsigned long delay;
    uint32_t base;
    uint32_t size;
    char unit;
    int len;

    while ((c = getopt(argc, argv, "c:s:vbrD:d:A:")) != -1) {
        switch (c) {
        case 'v':
            verbose++;
            break;
        case 's':
            value = strtoul(optarg, NULL, 0);
            if (value <= 7) {
                hb_slog_level = value & 7;
            } else {
                hb_error("Slog severity out of range 0...7");
                ret = -1;
            }
            break;
        case 'r':
            poweron = 1;
            break;
        case 'd':
            if (optarg != NULL) {
                len = strlen(optarg) + sizeof("sysregs-") + sizeof(".so") - 1;
                dll = malloc(len);
                if (dll != NULL) {
                    memcpy(dll, "sysregs-", 9);
                    strcpy(dll + 8, optarg);
                    memcpy(dll + len - 4, ".so", 4);
                } else {
                    ret = -1;
                    hb_error("Cannot allocate memory for dll name");
                }
            }
            break;
        case 'c':
            config_file = optarg;
            break;
        case 'b':
            foreground = 1;
            break;
        case 'D':
            delay = strtoul(optarg, NULL, 0);
            if (delay > 32767) {
                hb_error("Delay for DMA thread out of range 0..32767");
                ret = -1;
            } else
                dma_delay = delay & 32767;
            break;
        case 'A':
            base = strtoul(optarg, &end, 0);
            if (*end++ != ',') {
                hb_error("Size of additional area missing");
                ret = -1;
                break;
            }
            size = strtoul(end, &end, 0);
            unit = toupper(*end);
            if (unit == 'K')
                size <<= 10;
            else if (unit == 'M')
                size <<= 20;
            else {
                hb_error("Size of additional area must end with 'K' or 'M'");
                ret = -1;
                break;
            }
            if ((base & (size - 1)) == 0) {
                if (add_area(areas, base, size) != 0) {
                    hb_error("Can't add area 0x%08lX len 0x%08lX", base, size);
                    ret = -1;
                }
            } else {
                hb_error("Area 0x%08lX len 0x%08lX mask no fit", base, size);
                ret = -1;
            }
            break;
        }
    }
    dll_handle = NULL;
    if (dll != NULL) {
        if (verbose > 0)
            hb_error("Open dll <%s>", dll);
        dll_handle = dlopen(dll, RTLD_LAZY);
        if (dll_handle == NULL) {
            hb_error("Unable to open dll <%s>", dll);
            ret = -1;
        }
        free(dll);
    }
    return ret;
}
