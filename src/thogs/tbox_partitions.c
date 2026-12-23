/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _tbox_get_number_of_partitions=0x080443cc _tbox_get_name_by_partitionid=0x0804442c _tbox_get_partitionid_by_name=0x080444a8 */
#include <stdio.h>
#include <string.h>
#include <sys/neutrino.h>
#include "tbox_partitions.h"

#define SCHED_APS_QUERY_PARMS 200
#define SCHED_APS_LOOKUP 203
#define SCHED_APS_QUERY_PARTITION 204

typedef struct {
    unsigned long long cycles_per_ms;
    unsigned long long windowsize_cycles;
    unsigned long long windowsize2_cycles;
    unsigned long long windowsize3_cycles;
    unsigned scheduling_policy_flags;
    unsigned sec_flags;
    unsigned bankruptcy_policy;
    unsigned short num_partitions;
    unsigned short max_partitions;
    unsigned reserved[4];
} sched_aps_info;

typedef struct {
    char *name;
    short pid;
    short id;
} sched_aps_lookup_parms;

typedef struct {
    unsigned long long budget_cycles;
    unsigned long long critical_budget_cycles;
    char name[16];
    unsigned reserved[10];
    short id;
    short parent_id;
    unsigned reserved2;
} sched_aps_partition_info;

int _tbox_get_number_of_partitions(int *number)
{
    sched_aps_info info;
    int error;

    memset(&info, 0, sizeof(info));
    *number = 0;
    error = SchedCtl(SCHED_APS_QUERY_PARMS, &info, sizeof(info));
    if (error != 0) {
        printf("toolkit: _tbox_get_number_of_partitions access error(%d)\n", error);
        return 0;
    }
    *number = info.num_partitions;
    return 1;
}

int _tbox_get_name_by_partitionid(int id, char **name)
{
    sched_aps_partition_info info;
    int error;

    memset(&info, 0, sizeof(info));
    info.id = id;
    *name = strdup("");
    error = SchedCtl(SCHED_APS_QUERY_PARTITION, &info, sizeof(info));
    if (error != 0) {
        printf("toolkit: _tbox_get_name_by_partitionid error(%d) for id '%d'\n", error, id);
        return 0;
    }
    *name = strdup(info.name);
    return 1;
}

int _tbox_get_partitionid_by_name(const char *name, int *id)
{
    int error = -1;
    sched_aps_lookup_parms parms = {(char *)name};

    *id = error;
    error = SchedCtl(SCHED_APS_LOOKUP, &parms, sizeof(parms));
    if (error != 0) {
        printf("toolkit: _tbox_get_partitionid_by_name error(%d) for name '%s'\n", error, name);
        return 0;
    }
    *id = parms.id;
    return 1;
}
