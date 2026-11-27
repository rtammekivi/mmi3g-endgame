#ifdef __USAGE
%C Monitor USB status

   This utility enables reading and writing to registors (normally USB chipset)
   It also monitors for overcurrent condition and renables port power by 
   reseting this condition in ISP1562 registers.

Syntax:

   %C [options [parameter] ] 

Options:
    -v                                    Be verbose. 
    
    -p   prio                             Set priority for this utility
    
    -r   suboption1, suboption2           Read from registers

    	   Sub Options :
            addr=XX                       hexadecimal address of register
            num_regs=X                    number of register values to display
    
    -w   suboption1, suboption2           Write to register
    	
    	   Sub Options :
            addr=XX                       hexadecimal address of registor
            new_value=X                   hexadecimal value to set
    
    -m   suboption1, suboption2           Monitor USB overcurrent
    	
         Sub Options :
            interval=seconds              monitoring interval
            num_rootports=XX              number of root ports
            switch_off_interval=seconds   number of seconds to switch off 
                                          if overcurrent condition exists
                                          after 10 retries 
                                          (each retry after "interval" seconds)
        	

Note:
   This utility has to be started before the usb stack.

   Register access are done by mapping IO memory so that exclusively 
   mapped memory protection mechanisms can be bypassed.


Examples:
	
   Read values of 25 registers starting at address 0xdbffe000
   usbPowerMonitor -r addr=0xdbffe000,num_regs=25

   Write value of 0x00080103 to register at address 0xdbfff054
   usbPowerMonitor -w addr=0xdbfff054,new_value=0x00080103
	
   Monitor USB overcurrent
   usbPowerMonitor -m interval=5,num_rootports=1,switch_off_interval=300


Device controls

   include "dcmd_power_monitor.h" for devctl definations.
   
 POWER_ON_USB   -  Turn on USB port power
 POWER_OFF_USB  -  Turn off USB port power
 OVERCURRENT_DETECT - Monitor Overcurrent condition
 GET_USB_POWER_STATUS -  
 
Queries: mailto: NPatil@harmanbecker.com
#endif

#include "usbPowerMonitor.h"

uint32_t ohci1_base;
uint32_t ohci2_base;
uint32_t ehci_base;
unsigned long ohci1_port;
unsigned long ohci2_port;
unsigned long ehci_port;
uint32_t ohci1_port_phys;
uint32_t ohci2_port_phys;
uint32_t ehci_port_phys;
int num_rootports;
int monitor_mode;
unsigned verbose;
int registers_mapped;
int switch_off_interval = 300;
int poll_interval = 10;
const char *__progname;
resmgr_connect_funcs_t connect_funcs;
resmgr_io_funcs_t io_funcs;
int reserved[2];
struct usb_attr dev_attr;
iofunc_funcs_t ocb_funcs = { _IOFUNC_NFUNCS, ocb_calloc, ocb_free };
iofunc_mount_t dev_mount = { 0, 0, 0, 0, &ocb_funcs };
int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

void sighandler(int signo)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", signo);
    if (registers_mapped == 1)
        unmap_registers();
    hb_process_terminated();
    exit(0);
}

int main(int argc, char *argv[])
{
    thread_pool_attr_t pool_attr;
    resmgr_attr_t resmgr_attr;
    dispatch_t *dpp;
    thread_pool_t *tpp;
    int id;
    int i;

    hb_init();
    __progname = strdup("usbPowerMonitor");
    TAILQ_INIT(&dev_attr.ocbs);
    parse_options(argc, argv);
    if (!monitor_mode)
        return 0;
    for (i = 0; signals[i]; i++) {
        if (signal(signals[i], sighandler) == SIG_ERR)
            hb_error("%s: Could not attach signal %d (entry %d) errno %d <%s>", __progname, signals[i], i, errno,
                     strerror(errno));
    }
    if ((dpp = dispatch_create()) == NULL) {
        fprintf(stderr, "%s: Unable to allocate dispatch handle.\n", __progname);
        return 1;
    }
    memset(&resmgr_attr, 0, sizeof(resmgr_attr));
    resmgr_attr.nparts_max = 1;
    resmgr_attr.msg_max_size = 2048;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    connect_funcs.open = io_open;
    io_funcs.close_ocb = io_close_ocb;
    io_funcs.devctl = io_devctl;
    io_funcs.unblock = io_unblock;
    iofunc_attr_init(&dev_attr.attr, S_IFNAM | 0666, NULL, NULL);
    dev_attr.attr.mount = &dev_mount;
    id = resmgr_attach(dpp, &resmgr_attr, "/dev/usbPowerMonitor", _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &dev_attr);
    if (id == -1) {
        fprintf(stderr, "%s: Unable to attach name.\n", __progname);
        return 1;
    }
    memset(&pool_attr, 0, sizeof(pool_attr));
    pool_attr.handle = dpp;
    pool_attr.context_alloc = dispatch_context_alloc;
    pool_attr.block_func = dispatch_block;
    pool_attr.unblock_func = dispatch_unblock;
    pool_attr.handler_func = dispatch_handler;
    pool_attr.context_free = dispatch_context_free;
    pool_attr.lo_water = 2;
    pool_attr.hi_water = 4;
    pool_attr.increment = 1;
    pool_attr.maximum = 50;
    if ((tpp = thread_pool_create(&pool_attr, POOL_FLAG_USE_SELF)) == NULL) {
        fprintf(stderr, "%s: Unable to initialize thread pool.\n", __progname);
        return 1;
    }
    ((struct thread_pool_state *)tpp)->flags &= ~POOL_FLAG_USE_SELF;
    thread_pool_start(tpp);
    if (!pci_init())
        oc_monitor();
    return 0;
}
