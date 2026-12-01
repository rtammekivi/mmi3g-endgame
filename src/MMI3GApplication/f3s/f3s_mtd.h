#ifndef F3S_MTD_H
#define F3S_MTD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

#define F3S_BASETYPE unsigned long long
#define F3S_POWER_VCC 1

typedef union intunion_s {
	unsigned char w8;
	unsigned short w16;
	unsigned int w32;
	unsigned long long w64;
} intunion_t;

typedef struct f3s_flashcfg_s {
	unsigned bus_width;
	unsigned device_width;
	unsigned cfi_width;
	unsigned chip_inter;
	F3S_BASETYPE device_mult;
} f3s_flashcfg_t;

typedef struct f3s_geo_s {
	unsigned short unit_num;
	unsigned short unit_pow2;
} f3s_geo_t;

typedef struct f3s_dbase_s {
	int struct_size;
	unsigned char pad4[12];
	unsigned short chip_inter;
	unsigned short chip_width;
	unsigned char pad20[30];
	unsigned short geo_num;
	f3s_geo_t geo_vect[8];
} f3s_dbase_t;

typedef struct f3s_socket_s {
	unsigned char pad0[36];
	unsigned unit_size;
	unsigned char pad40[24];
} f3s_socket_t;

typedef struct f3s_service_s {
	int struct_size;
	void *status;
	unsigned char *(*page)(f3s_socket_t *socket, int flags, int offset, int *size);
} f3s_service_t;

typedef struct f3s_access_s {
	f3s_socket_t socket;
	f3s_service_t *service;
} f3s_access_t;

typedef struct f3s_flash_s {
	int struct_size;
	int (*ident)(f3s_dbase_t *dbase, f3s_access_t *access, int flags, int offset);
	void (*reset)(f3s_dbase_t *dbase, f3s_access_t *access, int flags, int offset);
	int (*read)(f3s_dbase_t *dbase, f3s_access_t *access, int flags, int offset, int size, unsigned char *buffer);
	void *pad16[5];
} f3s_flash_t;

typedef struct f3s_flash_v2_s {
	int struct_size;
	void *pad4[8];
	int (*v2read)(f3s_dbase_t *dbase, f3s_access_t *access, int flags, int offset, int size, unsigned char *buffer);
	void *pad40[9];
} f3s_flash_v2_t;

extern f3s_flashcfg_t flashcfg __asm__("d_09a504f0");
extern unsigned amd_command_mask __asm__("d_09a50508");
extern unsigned verbose __asm__("d_09ce4a08");
extern void (*writemem)(volatile void *ptr, F3S_BASETYPE value) __asm__("d_09da9e7c");
extern F3S_BASETYPE (*readmem)(volatile void *ptr) __asm__("d_09da9e78");

void writemem8(volatile void *ptr, F3S_BASETYPE value);
F3S_BASETYPE readmem8(volatile void *ptr);
void writemem16(volatile void *ptr, F3S_BASETYPE value);
F3S_BASETYPE readmem16(volatile void *ptr);
void writemem32(volatile void *ptr, F3S_BASETYPE value);
F3S_BASETYPE readmem32(volatile void *ptr);
void writemem64(volatile void *ptr, F3S_BASETYPE value);
F3S_BASETYPE readmem64(volatile void *ptr);
void flashcfg_setup(void);

#endif
