#ifndef SIM_H
#define SIM_H

#include <stdint.h>
#include <pthread.h>
#include "ccb.h"
#include "sdc_hw.h"

typedef struct hba {
    uint32_t reserved00[2];
    sdc_t *sdc;
    void *simq;
    uint8_t reserved10[0x1c8];
    int state;
    int coid;
    int chid;
    uint32_t reserved1e4;
    pthread_t tid;
    uint32_t reserved1ec;
    unsigned path;
} hba_t;

typedef struct {
    const char *name;
    int (*parse)(char *options);
    int (*attach)(int arg);
    int (*detach)(void);
} cam_module_t;

typedef struct {
    int (*init)(hba_t *hba);
    int (*action)(hba_t *hba, ccb_t *ccb);
} sim_entry_t;

typedef struct {
    uint8_t device_type;
    uint8_t removable;
    uint8_t version;
    uint8_t format;
    uint8_t additional_length;
    uint8_t flags[3];
    char vendor[8];
    char product[16];
    char revision[4];
    uint8_t vendor_specific[60];
} sdc_inquiry_t;

typedef struct {
    uint32_t last_block;
    uint32_t block_size;
} __attribute__((packed)) sdc_capacity_t;

int cam_configure(const cam_module_t *modules, int count, int argc, char **argv);
hba_t *sim_alloc_hba(unsigned size);
void *simq_init(int coid, hba_t *hba, int a, int b, int c, int d, int e, int f);
void simq_dinit(void *simq);
void simq_scsi_reset(void *simq);
void simq_reset_dev(void *simq);
int simq_rel_simq(void *simq);
int simq_ccb_enqueue(void *simq, ccb_t *ccb);
ccb_t *simq_ccb_dequeue(void *simq);
unsigned simq_ccb_state(ccb_t *ccb, unsigned mask);
void simq_post_ccb(void *simq, ccb_t *ccb);
unsigned xpt_bus_register(const sim_entry_t *entry, hba_t *hba);
void xpt_bus_deregister(unsigned path);
void xpt_async(int event, unsigned path, int target, int lun, void *data, int count);

void sdc_free_hba(hba_t *hba);
int sdc_notify_launcher(hba_t *hba, int event, const char *name);
int sdc_enumerate(sdc_ext_t *ext, int async);
void sdc_set_state(int *state, int value);
int sdc_detach(void);
int sdc_poll(hba_t *hba);
int sdc_scsi_reset(hba_t *hba);
int sdc_reset_dev(hba_t *hba);
int sdc_rel_simq(hba_t *hba);
int sdc_term_io(hba_t *hba);
int sdc_path_inq(hba_t *hba, ccb_path_inq_t *ccb);
int sdc_action(hba_t *hba, ccb_t *ccb);
void sdc_sense(hba_t *hba, int key, int asc, int ascq);
void sdc_test_unit_ready(hba_t *hba);
void sdc_inquiry(hba_t *hba);
void sdc_start_stop(hba_t *hba);
void sdc_read_capacity(hba_t *hba);
void sdc_read_write(hba_t *hba);
void sdc_io(hba_t *hba);
void sdc_start_ccb(hba_t *hba);
void *sdc_driver_thread(void *arg);

#endif
