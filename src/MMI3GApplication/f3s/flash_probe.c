/* asmtree-cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch -nopad */
/* asmtree-syms: flashcfg_setup=0x089f7020 */
#include "f3s_mtd.h"

int f3s_flash_probe(f3s_access_t *access, f3s_flash_t **flash_ptr, f3s_dbase_t *dbase)
{
	f3s_flash_v2_t **flash_ptr_v2 = (f3s_flash_v2_t **)flash_ptr;
	int error = 0, ident_size = 64, same, chip_size, geo_index, chip_total = 0, text_offset = 0, unit_size;
	unsigned char ident_string[64], compare_string[64], *memory;
	f3s_dbase_t dummy_dbase;
	unsigned bus_width, chip_inter;

	memory = access->service->page(&access->socket, F3S_POWER_VCC, 0, &ident_size);
	if (!memory)
		return -1;

	bus_width = flashcfg.bus_width;
	chip_inter = flashcfg.chip_inter;
	dbase->geo_num = 0;

	while ((*flash_ptr)->struct_size) {
		if (flashcfg.bus_width == 0) {
			for (flashcfg.device_width = 4; flashcfg.device_width > 0; flashcfg.device_width >>= 1) {
				if (verbose > 2)
					printf("\n(devf  t%d::%s:%d) trying device width = %d\n\n",
					       pthread_self(), __FUNCTION__, 90, flashcfg.device_width);

				for (flashcfg.chip_inter = 8 / flashcfg.device_width; flashcfg.chip_inter > 0;
				     flashcfg.chip_inter >>= 1) {
					flashcfg.bus_width = flashcfg.chip_inter * flashcfg.device_width;
					flashcfg.cfi_width = flashcfg.bus_width;
					if (verbose > 2) {
						printf("(devf  t%d::%s:%d) bus width  = %d, interleave = %d\n",
						       pthread_self(), __FUNCTION__, 101, flashcfg.bus_width, flashcfg.chip_inter);
					}
					flashcfg_setup();
					error = (*flash_ptr)->ident(dbase, access, 0, 0);
					if (error == EOK)
						break;
				}
				if (error == EOK)
					break;
			}
		} else {
			if (!flashcfg.chip_inter)
				flashcfg.chip_inter = 1;
			flashcfg.device_width = flashcfg.bus_width / flashcfg.chip_inter;
			flashcfg_setup();
			error = (*flash_ptr)->ident(dbase, access, 0, 0);
		}

		if (!error) {
			if (access->socket.unit_size) {
				unit_size = 0;
				for (geo_index = 0; geo_index < dbase->geo_num; geo_index++)
					unit_size = max(unit_size, 1 << dbase->geo_vect[geo_index].unit_pow2);

				while ((dbase->geo_vect[0].unit_pow2 < 32) && (unit_size != access->socket.unit_size)) {
					unit_size <<= 1;
					for (geo_index = 0; geo_index < dbase->geo_num; geo_index++)
						dbase->geo_vect[geo_index].unit_pow2++;
				}

				if (dbase->geo_vect[0].unit_pow2 == 32) {
					errno = ENOTSUP;
					return -1;
				}
			}

			ident_size = 2 * dbase->chip_width * dbase->chip_inter;

			if (((*flash_ptr)->struct_size == sizeof(f3s_flash_t)) && ((*flash_ptr)->read)) {
				ident_size = (*flash_ptr)->read(dbase, access, 0, 0, ident_size, ident_string);
				if (ident_size < 0)
					return -1;
			} else if (((*flash_ptr_v2)->struct_size == sizeof(f3s_flash_v2_t)) && ((*flash_ptr_v2)->v2read)) {
				ident_size = (*flash_ptr_v2)->v2read(dbase, access, 0, text_offset, ident_size, ident_string);
				if (ident_size < 0)
					break;
			} else {
				memory = access->service->page(&access->socket, F3S_POWER_VCC, 0, &ident_size);
				if (!memory)
					return -1;
				memcpy(ident_string, (void *)memory, ident_size);
			}

			chip_size = 0;
			for (geo_index = 0; geo_index < dbase->geo_num; geo_index++)
				chip_size += dbase->geo_vect[geo_index].unit_num << dbase->geo_vect[geo_index].unit_pow2;

			while (1) {
				chip_total++;
				text_offset += chip_size;

				if (((*flash_ptr)->struct_size == sizeof(f3s_flash_t)) && ((*flash_ptr)->read)) {
					ident_size = (*flash_ptr)->read(dbase, access, 0, text_offset, ident_size, compare_string);
					if (ident_size < 0)
						break;
				} else if (((*flash_ptr_v2)->struct_size == sizeof(f3s_flash_v2_t)) &&
				           ((*flash_ptr_v2)->v2read)) {
					ident_size = (*flash_ptr_v2)->v2read(dbase, access, 0, text_offset, ident_size,
					                                     compare_string);
					if (ident_size < 0)
						break;
				} else {
					memory = access->service->page(&access->socket, F3S_POWER_VCC, text_offset, &ident_size);
					if (!memory)
						break;
					memcpy(compare_string, (void *)memory, ident_size);
				}
				same = !memcmp(ident_string, compare_string, ident_size);
				if (same)
					break;

				error = (*flash_ptr)->ident(&dummy_dbase, access, 0, text_offset);
				if (error)
					break;

				(*flash_ptr)->reset(dbase, access, 0, text_offset);
			}

			(*flash_ptr)->reset(dbase, access, 0, 0);

			if (verbose > 0) {
				printf("(devf  t%d::%s:%d) chip total = %d, bus_width = %d, interleave = %d\n",
				       pthread_self(), __FUNCTION__, 241, chip_total, flashcfg.bus_width, flashcfg.chip_inter);
			}
			dbase->chip_inter = flashcfg.chip_inter;
			dbase->chip_width = (flashcfg.bus_width / flashcfg.chip_inter);

			return chip_total;
		}

		flashcfg.bus_width = bus_width;
		flashcfg.device_width = 0;
		flashcfg.chip_inter = chip_inter;

		*flash_ptr = (f3s_flash_t *)((unsigned char *)*flash_ptr + (*flash_ptr)->struct_size);
	}

	fprintf(stderr, "(devf  t%d::%s:%d) Unable to properly identify any flash devices\n",
	        pthread_self(), __FUNCTION__, 263);
	exit(EXIT_FAILURE);

	return -1;
}

void flashcfg_setup(void)
{
	if (flashcfg.bus_width == 1) {
		readmem = readmem8;
		writemem = writemem8;
	}
	if (flashcfg.bus_width == 2) {
		readmem = readmem16;
		writemem = writemem16;
	}
	if (flashcfg.bus_width == 4) {
		readmem = readmem32;
		writemem = writemem32;
	}
	if (flashcfg.bus_width == 8) {
		readmem = readmem64;
		writemem = writemem64;
	}

	if (flashcfg.device_width == 1) {
		if (flashcfg.chip_inter == 1)
			flashcfg.device_mult = 0x01;
		if (flashcfg.chip_inter == 2)
			flashcfg.device_mult = 0x0101;
		if (flashcfg.chip_inter == 4)
			flashcfg.device_mult = 0x01010101;
		if (flashcfg.chip_inter == 8)
			flashcfg.device_mult = 0x0101010101010101ULL;
	} else if (flashcfg.device_width == 2) {
		if (flashcfg.chip_inter == 1)
			flashcfg.device_mult = 0x0001;
		if (flashcfg.chip_inter == 2)
			flashcfg.device_mult = 0x00010001;
		if (flashcfg.chip_inter == 4)
			flashcfg.device_mult = 0x0001000100010001ULL;
	} else if (flashcfg.device_width == 4) {
		if (flashcfg.chip_inter == 1)
			flashcfg.device_mult = 0x00000001;
		if (flashcfg.chip_inter == 2)
			flashcfg.device_mult = 0x0000000100000001ULL;
	}

	if ((flashcfg.chip_inter * flashcfg.device_width) == 1)
		amd_command_mask = 0xfffff800;
	else if ((flashcfg.chip_inter * flashcfg.device_width) == 2)
		amd_command_mask = 0xfffff000;
	else if ((flashcfg.chip_inter * flashcfg.device_width) == 4)
		amd_command_mask = 0xffffe000;
	else if ((flashcfg.chip_inter * flashcfg.device_width) == 8)
		amd_command_mask = 0xffffc000;
	else
		fprintf(stderr, "(devf  t%d::%s:%d) unknown command mask\n", pthread_self(), __FUNCTION__, 350);

	if (flashcfg.device_width == 1)
		amd_command_mask = amd_command_mask << 1;
}

int set_flash_config(unsigned bus_width, unsigned chip_interleave)
{
	if ((bus_width != 1) && (bus_width != 2) && (bus_width != 4) && (bus_width != 8)) {
		if (verbose)
			fprintf(stderr, "(devf  t%d::%s:%d) invalid user defined bus width %d\n",
			        pthread_self(), __FUNCTION__, 383, bus_width);
		return (-1);
	}

	if ((chip_interleave != 1) && (chip_interleave != 2) && (chip_interleave != 4) && (chip_interleave != 8)) {
		if (verbose)
			fprintf(stderr, "(devf  t%d::%s:%d) invalid user defined chip interleave %d\n",
			        pthread_self(), __FUNCTION__, 391, chip_interleave);
		return (-1);
	}

	flashcfg.bus_width = bus_width;
	flashcfg.chip_inter = chip_interleave;
	flashcfg.device_width = bus_width / chip_interleave;

	return (1);
}
