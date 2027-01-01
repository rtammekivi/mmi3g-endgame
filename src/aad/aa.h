#ifndef AA_AA_H
#define AA_AA_H

#include <stddef.h>
#include <stdint.h>

enum aa_channel {
	AA_CH_CONTROL = 0,
	AA_CH_INPUT = 1,
	AA_CH_SENSOR = 2,
	AA_CH_VIDEO = 3,
	AA_CH_MEDIA_AUDIO = 4,
	AA_CH_SPEECH_AUDIO = 5,
	AA_CH_SYSTEM_AUDIO = 6,
	AA_CH_AV_INPUT = 7,
	AA_CH_BLUETOOTH = 8,
	AA_CH_NAVIGATION = 9,
	AA_CH_MEDIA_STATUS = 10,
	AA_CH_MEDIA_BROWSER = 11,
	AA_CH_MAX = 12,
};

enum aa_key {
	AA_KEY_MENU = 0x02,
	AA_KEY_HOME = 0x03,
	AA_KEY_BACK = 0x04,
	AA_KEY_PHONE = 0x05,
	AA_KEY_CALL_END = 0x06,
	AA_KEY_UP = 0x13,
	AA_KEY_DOWN = 0x14,
	AA_KEY_LEFT = 0x15,
	AA_KEY_RIGHT = 0x16,
	AA_KEY_ENTER = 0x17,
	AA_KEY_MIC = 0x54,
	AA_KEY_TOGGLE_PLAY = 0x55,
	AA_KEY_PLAY = 0x7e,
	AA_KEY_PAUSE = 0x7f,
	AA_KEY_NEXT = 0x57,
	AA_KEY_PREV = 0x58,
	AA_KEY_ROTARY = 65536,
	AA_KEY_MEDIA = 65537,
	AA_KEY_NAV = 65538,
	AA_KEY_RADIO = 65539,
	AA_KEY_TEL = 65540,
};

enum {
	AA_FEAT_MEDIA_AUDIO = 1 << 0,
	AA_FEAT_SPEECH_AUDIO = 1 << 1,
	AA_FEAT_SYSTEM_AUDIO = 1 << 2,
	AA_FEAT_TOUCH = 1 << 3,
	AA_FEAT_MIC = 1 << 4,
	AA_FEAT_NAV_STATUS = 1 << 6,
	AA_FEAT_MEDIA_STATUS = 1 << 7,
	AA_FEAT_MEDIA_BROWSER = 1 << 8,
};

enum aa_video_mode {
	AA_VIDEO_NATIVE = 2,
	AA_VIDEO_NATIVE_TRANSIENT = 3,
};

enum aa_focus {
	AA_FOCUS_GAIN = 1,
	AA_FOCUS_GAIN_TRANSIENT = 2,
	AA_FOCUS_LOSS = 3,
	AA_FOCUS_LOSS_TRANSIENT_CAN_DUCK = 4,
	AA_FOCUS_LOSS_TRANSIENT = 5,
	AA_FOCUS_GAIN_MEDIA_ONLY = 6,
	AA_FOCUS_GAIN_TRANSIENT_GUIDANCE_ONLY = 7,
};

enum aa_sensor {
	AA_SENSOR_LOCATION = 1,
	AA_SENSOR_SPEED = 3,
	AA_SENSOR_RPM = 4,
	AA_SENSOR_FUEL = 6,
	AA_SENSOR_PARKING_BRAKE = 7,
	AA_SENSOR_GEAR = 8,
	AA_SENSOR_NIGHT = 10,
	AA_SENSOR_DRIVING_STATUS = 13,
	AA_SENSOR_LIGHT = 17,
};

enum {
	AA_LOC_ACCURACY = 1 << 0,
	AA_LOC_ALTITUDE = 1 << 1,
	AA_LOC_SPEED = 1 << 2,
	AA_LOC_BEARING = 1 << 3,
};

enum { AA_GEAR_DRIVE = 100, AA_GEAR_PARK = 101, AA_GEAR_REVERSE = 102 };

enum { AA_NAV_STATUS = 1 << 0, AA_NAV_TURN = 1 << 1, AA_NAV_DIST = 1 << 2, AA_NAV_DEST = 1 << 3, AA_NAV_ROAD = 1 << 4 };

enum aa_nav_status { AA_NAV_UNAVAILABLE = 0, AA_NAV_ACTIVE = 1, AA_NAV_INACTIVE = 2, AA_NAV_REROUTING = 3 };

enum aa_maneuver {
	AA_MAN_UNKNOWN = 0,
	AA_MAN_DEPART = 1,
	AA_MAN_NAME_CHANGE = 2,
	AA_MAN_KEEP_LEFT = 3,
	AA_MAN_KEEP_RIGHT = 4,
	AA_MAN_SLIGHT_LEFT = 5,
	AA_MAN_SLIGHT_RIGHT = 6,
	AA_MAN_LEFT = 7,
	AA_MAN_RIGHT = 8,
	AA_MAN_SHARP_LEFT = 9,
	AA_MAN_SHARP_RIGHT = 10,
	AA_MAN_U_TURN_LEFT = 11,
	AA_MAN_U_TURN_RIGHT = 12,
	AA_MAN_ON_RAMP_SLIGHT_LEFT = 13,
	AA_MAN_ON_RAMP_SLIGHT_RIGHT = 14,
	AA_MAN_ON_RAMP_LEFT = 15,
	AA_MAN_ON_RAMP_RIGHT = 16,
	AA_MAN_ON_RAMP_SHARP_LEFT = 17,
	AA_MAN_ON_RAMP_SHARP_RIGHT = 18,
	AA_MAN_ON_RAMP_U_TURN_LEFT = 19,
	AA_MAN_ON_RAMP_U_TURN_RIGHT = 20,
	AA_MAN_OFF_RAMP_SLIGHT_LEFT = 21,
	AA_MAN_OFF_RAMP_SLIGHT_RIGHT = 22,
	AA_MAN_OFF_RAMP_LEFT = 23,
	AA_MAN_OFF_RAMP_RIGHT = 24,
	AA_MAN_FORK_LEFT = 25,
	AA_MAN_FORK_RIGHT = 26,
	AA_MAN_MERGE_LEFT = 27,
	AA_MAN_MERGE_RIGHT = 28,
	AA_MAN_MERGE = 29,
	AA_MAN_ROUNDABOUT_ENTER = 30,
	AA_MAN_ROUNDABOUT_EXIT = 31,
	AA_MAN_ROUNDABOUT_CW = 32,
	AA_MAN_ROUNDABOUT_CW_ANGLE = 33,
	AA_MAN_ROUNDABOUT_CCW = 34,
	AA_MAN_ROUNDABOUT_CCW_ANGLE = 35,
	AA_MAN_STRAIGHT = 36,
	AA_MAN_FERRY_BOAT = 37,
	AA_MAN_FERRY_TRAIN = 38,
	AA_MAN_DESTINATION = 39,
	AA_MAN_DESTINATION_STRAIGHT = 40,
	AA_MAN_DESTINATION_LEFT = 41,
	AA_MAN_DESTINATION_RIGHT = 42,
	AA_MAN_ROUNDABOUT_ENTER_CW = 43,
	AA_MAN_ROUNDABOUT_EXIT_CW = 44,
	AA_MAN_ROUNDABOUT_ENTER_CCW = 45,
	AA_MAN_ROUNDABOUT_EXIT_CCW = 46,
	AA_MAN_FERRY_BOAT_LEFT = 47,
	AA_MAN_FERRY_BOAT_RIGHT = 48,
	AA_MAN_FERRY_TRAIN_LEFT = 49,
	AA_MAN_FERRY_TRAIN_RIGHT = 50,
};

struct aa_nav {
	unsigned has;
	int status;
	int maneuver;
	int exit;
	int angle;
	char road[96];
	int dist_m;
	int dist_s;
	int dest_m;
	int dest_s;
	char cur_road[96];
};

struct aa_location {
	uint64_t time_ms;
	int32_t lat_e7;
	int32_t lon_e7;
	uint32_t accuracy_mm;
	int32_t altitude_cm;
	int32_t speed_mms;
	int32_t bearing_e6;
	int has;
};

enum { AA_CLUSTER_IMAGE = 1, AA_CLUSTER_ENUM = 2 };
enum { AA_DRIVER_LEFT = 0, AA_DRIVER_RIGHT = 1 };

struct aa_config {
	const char *name;
	const char *model;
	int video_fps_code;
	int dpi;
	int margin_w;
	int margin_h;
	int features;
	int touch_w;
	int touch_h;
	int right_hand_drive;
	unsigned sensors;
	int version_minor;
	int tls_chacha;
	int hold_video;
	const char *vehicle_id;
};

struct aa_io {
	void *ctx;
	int (*send)(void *ctx, const uint8_t *data, size_t len);
	void (*video)(void *ctx, const uint8_t *data, size_t len, uint64_t ts);
	void (*audio)(void *ctx, int channel, const uint8_t *data, size_t len, uint64_t ts);
	void (*event)(void *ctx, const char *what, int value);
	void (*nav)(void *ctx, const struct aa_nav *nav);
	void (*media)(void *ctx, int channel, int id, const uint8_t *data, size_t len);
	int (*media_focus)(void *ctx);
	void (*log)(void *ctx, const char *msg);
	uint64_t (*now_us)(void *ctx);
	int (*entropy)(void *ctx, uint8_t *buf, size_t len);
	int defer_video_ack;
};

struct aa_session;

int aa_video_release(struct aa_session *s);
int aa_video_ack(struct aa_session *s);
unsigned aa_video_unacked(const struct aa_session *s);

struct aa_session *aa_new(const struct aa_config *cfg, const struct aa_io *io, const char *cert_pem,
			  const char *key_pem);
void aa_free(struct aa_session *s);
int aa_start(struct aa_session *s);
int aa_feed(struct aa_session *s, const uint8_t *data, size_t len);
int aa_tick(struct aa_session *s);
uint64_t aa_next_tick_us(const struct aa_session *s);
int aa_running(const struct aa_session *s);
int aa_established(const struct aa_session *s);
int aa_send_key(struct aa_session *s, int code, int pressed);
int aa_send_rotary(struct aa_session *s, int delta);
int aa_set_night(struct aa_session *s, int night);
int aa_set_driving(struct aa_session *s, int restricted);
int aa_set_location(struct aa_session *s, const struct aa_location *loc);
int aa_set_speed(struct aa_session *s, int speed_mms);
int aa_set_rpm(struct aa_session *s, int rpm);
int aa_set_headlight(struct aa_session *s, int state);
int aa_set_low_fuel(struct aa_session *s, int low);
int aa_set_gear(struct aa_session *s, int gear);
int aa_set_parking_brake(struct aa_session *s, int on);
int aa_video_focus(struct aa_session *s, int focused);
int aa_audio_focus(struct aa_session *s, int state);
int aa_media_get(struct aa_session *s, const char *path, int start);
int aa_media_input(struct aa_session *s, int action, const char *path);
int aa_nav_legacy(int event, int side);
int aa_send_mic(struct aa_session *s, const uint8_t *pcm, size_t n, uint64_t ts);

#endif
