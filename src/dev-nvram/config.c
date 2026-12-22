#include "dev-nvram.h"

static iofunc_funcs_t ocb_funcs;

iofunc_mount_t nvram_mount = { 0, 0, 0, 0, &ocb_funcs };
static iofunc_funcs_t ocb_funcs = { _IOFUNC_NFUNCS, nvram_ocb_calloc, nvram_ocb_free };

char *control_name = ".ctl";
char *device_dir = "/dev/nvram";
config_t config = { 5, 0, -1, -1, -1, -1, 0 };

nvram_t *nvram_list = NULL;
volatile uint32_t *signal_reg = NULL;
char *progname;
size_t guard_size;
int selfrefresh_state;
