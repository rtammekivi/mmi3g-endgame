#ifndef BT_PLAYER_H
#define BT_PLAYER_H

#define BT_PLAYER_PULSE 4

int bt_player_start(int coid);
void bt_player_stop(int coid);
int bt_player_metadata(void *db, uint64_t ccid, const char *device, int force);
int bt_player_time(const char *device, uint64_t *time, uint64_t *duration);

#endif
