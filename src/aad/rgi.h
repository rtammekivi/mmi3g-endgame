#ifndef AA_RGI_H
#define AA_RGI_H

#include <stddef.h>
#include <stdint.h>

#define RGI_MAX 32
#define RGI_ARRIVED_METERS 50

enum {
	RGI_RECALC_ROUTE = 10,
	RGI_FOLLOW_STREET = 11,
	RGI_CHANGE_LANE = 12,
	RGI_TURN = 13,
	RGI_EXIT_RIGHT = 15,
	RGI_EXIT_LEFT = 16,
	RGI_FORK_2 = 19,
	RGI_ROUNDABOUT_RHT = 21,
	RGI_ROUNDABOUT_LHT = 22,
	RGI_UTURN = 25,
	RGI_PREPARE_ROUNDABOUT = 29,
	RGI_ARRIVED = 3,
	RGI_NEAR_DESTINATION = 4,
};

int rgi_maneuver(int maneuver, int exit, int angle, int dist, int *rht, uint8_t *out);
int rgi_is_destination(int maneuver);
void rgi_road(int maneuver, int exit, int angle, const char *road, char *dst, size_t cap);
int rgi_recalc(uint8_t *out);
uint8_t rgi_roundabout_dir(int percent);

#endif
