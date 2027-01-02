/*
 *
 *  Bluetooth low-complexity, subband codec (SBC) library
 *
 *  Copyright (C) 2004-2006  Marcel Holtmann <marcel@holtmann.org>
 *  Copyright (C) 2004-2005  Henryk Ploetz <henryk@ploetzli.ch>
 *  Copyright (C) 2005-2006  Brad Midgley <bmidgley@xmission.com>
 *
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 */

#include "sbc_priv.h"
#include "sbc_math.h"
#include "sbc_tables.h"

#ifdef IMPROVED
#define WINDOW_ROWS 10
#define PCM_FOUR(x) (_sshl(_sadd(x, 1 << 14), 1) >> 16)
#define PCM_EIGHT(x) (_sshl(_sadd(x, 1 << 13), 2) >> 16)
#else
#define WINDOW_ROWS 11
#endif

static void sbc_matrix_four(struct sbc_decoder_state *state, int ch);
static void sbc_matrix_eight(struct sbc_decoder_state *state, int ch);

static uint8_t sbc_crc8(const uint8_t *data, size_t len)
{
	uint8_t crc = 0x0f;
	size_t i, j;
	size_t size = len % 8 == 0 ? len / 8 : len / 8 + 1;
	uint8_t octet;

	for (i = 0; i < size; i++) {
		octet = data[i];
		for (j = 0; j < 8 && i * 8 + j < len; j++) {
			char bit = ((octet ^ crc) & 0x80) >> 7;

			crc = ((crc & 0x7f) << 1) ^ (bit ? 0x1d : 0);

			octet = octet << 1;
		}
	}

	return crc;
}

static void sbc_calculate_bits(const struct sbc_frame *frame, int (*bits)[8], uint8_t sf)
{
	if (frame->channel_mode == MONO || frame->channel_mode == DUAL_CHANNEL) {
		int bitneed[2][8], loudness, max_bitneed, bitcount, slicecount, bitslice;
		int ch, sb;
		int need, mask, limit;

		for (ch = 0; ch < frame->channels; ch++) {
			if (frame->allocation_method == SNR) {
				bitneed[ch][0] = frame->scale_factor[ch][0];
				bitneed[ch][1] = frame->scale_factor[ch][1];
				bitneed[ch][2] = frame->scale_factor[ch][2];
				bitneed[ch][3] = frame->scale_factor[ch][3];
				if (((frame->subbands >> 3) == 0) == 0) {
					bitneed[ch][4] = frame->scale_factor[ch][4];
					bitneed[ch][5] = frame->scale_factor[ch][5];
					bitneed[ch][6] = frame->scale_factor[ch][6];
					bitneed[ch][7] = frame->scale_factor[ch][7];
				}
			} else {
				for (sb = 0; sb < frame->subbands; sb++) {
					if (frame->scale_factor[ch][sb] == 0) {
						bitneed[ch][sb] = -5;
					} else {
						if (frame->subbands == 4) {
							loudness = frame->scale_factor[ch][sb] - sbc_offset4[sf][sb];
						} else {
							loudness = frame->scale_factor[ch][sb] - sbc_offset8[sf][sb];
						}
						if (loudness > 0) {
							bitneed[ch][sb] = loudness >> 1;
						} else {
							bitneed[ch][sb] = loudness;
						}
					}
				}
			}

			max_bitneed = 0;
			for (sb = 0; sb < frame->subbands; sb++) {
				max_bitneed = _max2(max_bitneed, bitneed[ch][sb]);
			}

			bitcount = 0;
			slicecount = 0;
			bitslice = max_bitneed + 1;
			do {
				bitslice--;
				bitcount += slicecount;
				slicecount = 0;
				for (sb = 0; sb < frame->subbands; sb++) {
					if ((bitneed[ch][sb] > bitslice + 1) && (bitneed[ch][sb] < bitslice + 16)) {
						slicecount++;
					} else if (bitneed[ch][sb] == bitslice + 1) {
						slicecount += 2;
					}
				}
			} while (bitcount + slicecount < frame->bitpool);

			if (bitcount + slicecount == frame->bitpool) {
				bitcount += slicecount;
				bitslice--;
			}

			for (sb = 0; sb < frame->subbands; sb++) {
				need = bitneed[ch][sb] - bitslice;
				mask = _max2(need, 1);
				limit = _minu4(need, 16);
				mask = 1 - mask;
				bits[ch][sb] = _minu4(mask, limit);
			}

			sb = 0;
			while (bitcount < frame->bitpool && sb < frame->subbands) {
				if ((bits[ch][sb] >= 2) && (bits[ch][sb] < 16)) {
					bits[ch][sb]++;
					bitcount++;
				} else if ((bitneed[ch][sb] == bitslice + 1) && (frame->bitpool > bitcount + 1)) {
					bits[ch][sb] = 2;
					bitcount += 2;
				}
				sb++;
			}

			sb = 0;
			while (bitcount < frame->bitpool && sb < frame->subbands) {
				if (bits[ch][sb] < 16) {
					bits[ch][sb]++;
					bitcount++;
				}
				sb++;
			}

		}

	} else if (frame->channel_mode == STEREO || frame->channel_mode == JOINT_STEREO) {
		int bitneed[2][8], loudness, max_bitneed, bitcount, slicecount, bitslice;
		int ch, sb;
		int need, mask, limit;

		if (frame->allocation_method == SNR) {
			for (ch = 0; ch < 2; ch++) {
				for (sb = 0; sb < frame->subbands; sb++) {
					bitneed[ch][sb] = frame->scale_factor[ch][sb];
				}
			}
		} else {
			for (ch = 0; ch < 2; ch++) {
				for (sb = 0; sb < frame->subbands; sb++) {
					if (frame->scale_factor[ch][sb] == 0) {
						bitneed[ch][sb] = -5;
					} else {
						if (frame->subbands == 4) {
							loudness = frame->scale_factor[ch][sb] - sbc_offset4[sf][sb];
						} else {
							loudness = frame->scale_factor[ch][sb] - sbc_offset8[sf][sb];
						}
						if (loudness > 0) {
							bitneed[ch][sb] = loudness >> 1;
						} else {
							bitneed[ch][sb] = loudness;
						}
					}
				}
			}
		}

		max_bitneed = 0;
		for (ch = 0; ch < 2; ch++) {
			for (sb = 0; sb < frame->subbands; sb++) {
				max_bitneed = _max2(max_bitneed, bitneed[ch][sb]);
			}
		}

		bitcount = 0;
		slicecount = 0;
		bitslice = max_bitneed + 1;
		do {
			bitslice--;
			bitcount += slicecount;
			slicecount = 0;
			for (ch = 0; ch < 2; ch++) {
				for (sb = 0; sb < frame->subbands; sb++) {
					if ((bitneed[ch][sb] > bitslice + 1) && (bitneed[ch][sb] < bitslice + 16)) {
						slicecount++;
					} else if (bitneed[ch][sb] == bitslice + 1) {
						slicecount += 2;
					}
				}
			}
		} while (bitcount + slicecount < frame->bitpool);
		if (bitcount + slicecount == frame->bitpool) {
			bitcount += slicecount;
			bitslice--;
		}

		for (ch = 0; ch < 2; ch++) {
			for (sb = 0; sb < frame->subbands; sb++) {
				need = bitneed[ch][sb] - bitslice;
				mask = _max2(need, 1);
				limit = _minu4(need, 16);
				mask = 1 - mask;
				bits[ch][sb] = _minu4(mask, limit);
			}
		}

		ch = 0;
		sb = 0;
		while ((bitcount < frame->bitpool) && (sb < frame->subbands)) {
			if ((bits[ch][sb] >= 2) && (bits[ch][sb] < 16)) {
				bits[ch][sb]++;
				bitcount++;
			} else if ((bitneed[ch][sb] == bitslice + 1) && (frame->bitpool > bitcount + 1)) {
				bits[ch][sb] = 2;
				bitcount += 2;
			}
			if (ch == 1) {
				ch = 0;
				sb++;
			} else {
				ch = 1;
			}
		}

		ch = 0;
		sb = 0;
		while ((bitcount < frame->bitpool) && (sb < frame->subbands)) {
			if (bits[ch][sb] < 16) {
				bits[ch][sb]++;
				bitcount++;
			}
			if (ch == 1) {
				ch = 0;
				sb++;
			} else {
				ch = 1;
			}
		}

	}

}

int sbc_unpack_frame(const uint8_t *data, struct sbc_frame *frame, size_t len)
{
	int consumed;
	uint8_t crc_header[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	int crc_pos = 0;
	uint8_t sf;
	int ch, sb, blk;
	int bits[2][8];
	int32_t temp;

	if (len < 4)
		return -1;

	if (data[0] != SBC_SYNCWORD)
		return -2;

	sf = (data[1] >> 6) & 0x03;
	switch (sf) {
	case SBC_FS_16:
		frame->sampling_frequency = 16000;
		break;
	case SBC_FS_32:
		frame->sampling_frequency = 32000;
		break;
	case SBC_FS_44:
		frame->sampling_frequency = 44100;
		break;
	case SBC_FS_48:
		frame->sampling_frequency = 48000;
		break;
	}

	switch ((data[1] >> 4) & 0x03) {
	case SBC_NB_4:
		frame->blocks = 4;
		break;
	case SBC_NB_8:
		frame->blocks = 8;
		break;
	case SBC_NB_12:
		frame->blocks = 12;
		break;
	case SBC_NB_16:
		frame->blocks = 16;
		break;
	}

	frame->channel_mode = (data[1] >> 2) & 0x03;
	switch (frame->channel_mode) {
	case MONO:
		frame->channels = 1;
		break;
	case DUAL_CHANNEL:
	case STEREO:
	case JOINT_STEREO:
		frame->channels = 2;
		break;
	}

	frame->allocation_method = (data[1] >> 1) & 0x01;

	frame->subbands = (data[1] & 0x01) ? 8 : 4;

	frame->bitpool = data[2];

	if (((frame->channel_mode == MONO || frame->channel_mode == DUAL_CHANNEL)
	     && frame->bitpool > 16 * frame->subbands)
	    || ((frame->channel_mode == STEREO || frame->channel_mode == JOINT_STEREO)
		&& frame->bitpool > 32 * frame->subbands))
		return -4;

	consumed = 32;

	crc_header[0] = data[1];
	crc_header[1] = data[2];
	crc_pos = 16;

	if (frame->channel_mode == JOINT_STEREO) {
		if (len * 8 < consumed + frame->subbands)
			return -1;

		frame->join = 0x00;
		for (sb = 0; sb < frame->subbands - 1; sb++) {
			frame->join |= ((data[4] >> (7 - sb)) & 0x01) << sb;
		}
		if (frame->subbands == 4) {
			crc_header[crc_pos >> 3] = data[4] & 0xf0;
		} else {
			crc_header[crc_pos >> 3] = data[4];
		}

		consumed += frame->subbands;
		crc_pos += frame->subbands;
	}

	if (len * 8 < consumed + frame->subbands * frame->channels * 4)
		return -1;

	for (ch = 0; ch < frame->channels; ch++) {
		for (sb = 0; sb < frame->subbands; sb++) {
			frame->scale_factor[ch][sb] = (data[consumed >> 3] >> (4 - (consumed & 0x7))) & 0x0F;
			crc_header[crc_pos >> 3] |= frame->scale_factor[ch][sb] << (4 - (crc_pos & 0x7));

			consumed += 4;
			crc_pos += 4;
		}
	}

	if (data[3] != sbc_crc8(crc_header, crc_pos))
		return -3;

	sbc_calculate_bits(frame, bits, sf);

	for (blk = 0; blk < frame->blocks; blk++) {
		for (ch = 0; ch < frame->channels; ch++) {
			for (sb = 0; sb < frame->subbands; sb++) {
				int level, high, sample;
				uint16_t fraction;
				int shift;
				int length = bits[ch][sb];
				int value = 0;

				value = (data[consumed >> 3] << 16) | (data[(consumed >> 3) + 1] << 8) | data[(consumed >> 3) + 2];
				shift = (consumed & 0x7) + 8;
				value = _extu(value, shift, 31 - length);
				value = value >> 1;
				consumed += length;
				frame->audio_sample[blk][ch][sb] = value;

#ifdef IMPROVED
				if (length == 0) {
					frame->sb_sample[blk][ch][sb] = 0;
					continue;
				}
#endif
				temp = sbc_level_recip[bits[ch][sb] - 1];
				level = value * 2 + 1;
				high = sbc_mul_48(temp, level, &fraction);
				sample = high - 0x8000;
				fraction = fraction >> (16 - (frame->scale_factor[ch][sb] + 1));
				sample = sample << (frame->scale_factor[ch][sb] + 1);
				sample = sample | fraction;
				frame->sb_sample[blk][ch][sb] = sample >> 8;
			}
		}
	}

	if (frame->channel_mode == JOINT_STEREO) {
		for (blk = 0; blk < frame->blocks; blk++) {
			for (sb = 0; sb < frame->subbands; sb++) {
				if (frame->join & (0x01 << sb)) {
					do {
						frame->sb_sample[blk][0][sb] = sbc_sadd(frame->sb_sample[blk][0][sb], frame->sb_sample[blk][1][sb]);
						temp = frame->sb_sample[blk][1][sb] * 2;
						temp = -temp;
						frame->sb_sample[blk][1][sb] = sbc_sadd(frame->sb_sample[blk][0][sb], temp);
					} while (0);
				}
			}
		}
	}

	if ((consumed & 0x7) != 0)
		consumed += 8;

	return consumed >> 3;
}

void sbc_decoder_init(struct sbc_decoder_state *state, const struct sbc_frame *frame)
{
	memset(state->V, 0, sizeof(state->V));
	memset(state->U, 0, sizeof(state->U));
	state->subbands = frame->subbands;
	state->offset[0] = 0;
	state->offset[1] = 0;
}

static void sbc_synthesize_four(struct sbc_decoder_state *state,
				struct sbc_frame *frame, int ch, int blk, int16_t *pcm)
{
	int16_t *out;
	int channels = frame->channels;
	int i, j;
	int s0, s1, s2, s3;
	const int32_t *u;
	const int32_t *window;

	for (ch = 0; ch < frame->channels; ch++) {
		out = pcm + ch;
		for (blk = 0; blk < frame->blocks; blk++) {
			state->offset[ch] = (state->offset[ch] - 8) & 0x7f;
			memcpy(state->S, frame->sb_sample[blk][ch], 4 * sizeof(int32_t));
			sbc_matrix_four(state, ch);

			for (i = 0; i <= 4; i++) {
				uint16_t first, second;

				first = i * 16 + state->offset[ch];
				second = first + 12;
				first = first & 0x7f;
				second = second & 0x7f;
				memcpy(&state->U[i * 8], &state->V[ch][first], 4 * sizeof(int32_t));
				memcpy(&state->U[i * 8 + 4], &state->V[ch][second], 4 * sizeof(int32_t));
			}

			s0 = s1 = s2 = s3 = 0;
			i = 0;
			u = state->U;
			window = sbc_proto_4_40;
			for (j = WINDOW_ROWS; j != 0; j--) {
				i = sbc_mul_q31(*u++, *window++);
				s0 = sbc_sadd(s0, i);
				i = sbc_mul_q31(*u++, *window++);
				s1 = sbc_sadd(s1, i);
				i = sbc_mul_q31(*u++, *window++);
				s2 = sbc_sadd(s2, i);
				i = sbc_mul_q31(*u++, *window++);
				s3 = sbc_sadd(s3, i);
			}

			state->X[0] = -(s0 << 2);
			state->X[1] = -(s1 << 2);
			state->X[2] = -(s2 << 2);
			state->X[3] = -(s3 << 2);

			u = state->X;
			for (i = 0; i < 4; i++) {
#ifdef IMPROVED
				s0 = PCM_FOUR(*u++);
#else
				s0 = *u++ >> 14;
				s0 = s0 + 1;
				s0 = s0 >> 3;
#endif
				*out = s0;
				out += channels;
			}
		}
	}
}

static void sbc_synthesize_eight(struct sbc_decoder_state *state,
				struct sbc_frame *frame, int ch, int blk, int16_t *pcm)
{
	int16_t *out;
	int channels = frame->channels;
	int i, j;
	int s0, s1, s2, s3, s4, s5, s6, s7;
	const int32_t *u;
	const int32_t *window;

	for (ch = 0; ch < frame->channels; ch++) {
		out = pcm + ch;
		for (blk = 0; blk < frame->blocks; blk++) {
			state->offset[ch] = (state->offset[ch] - 16) & 0xff;
			memcpy(state->S, frame->sb_sample[blk][ch], 8 * sizeof(int32_t));
			sbc_matrix_eight(state, ch);

			for (i = 0; i <= 4; i++) {
				uint16_t first, second;

				first = i * 32 + state->offset[ch];
				second = first + 24;
				first = first & 0xff;
				second = second & 0xff;
				memcpy(&state->U[i * 16], &state->V[ch][first], 8 * sizeof(int32_t));
				memcpy(&state->U[i * 16 + 8], &state->V[ch][second], 8 * sizeof(int32_t));
			}

			s0 = s1 = s2 = s3 = s4 = s5 = s6 = s7 = 0;
			window = sbc_proto_8_80;
			u = state->U;
			for (j = WINDOW_ROWS; j != 0; j--) {
				i = sbc_mul_q31(*u++, *window++);
				s0 = sbc_sadd(s0, i);
				i = sbc_mul_q31(*u++, *window++);
				s1 = sbc_sadd(s1, i);
				i = sbc_mul_q31(*u++, *window++);
				s2 = sbc_sadd(s2, i);
				i = sbc_mul_q31(*u++, *window++);
				s3 = sbc_sadd(s3, i);
				i = sbc_mul_q31(*u++, *window++);
				s4 = sbc_sadd(s4, i);
				i = sbc_mul_q31(*u++, *window++);
				s5 = sbc_sadd(s5, i);
				i = sbc_mul_q31(*u++, *window++);
				s6 = sbc_sadd(s6, i);
				i = sbc_mul_q31(*u++, *window++);
				s7 = sbc_sadd(s7, i);
			}

			state->X[0] = -(s0 << 2);
			state->X[1] = -(s1 << 2);
			state->X[2] = -(s2 << 2);
			state->X[3] = -(s3 << 2);
			state->X[4] = -(s4 << 2);
			state->X[5] = -(s5 << 2);
			state->X[6] = -(s6 << 2);
			state->X[7] = -(s7 << 2);

			window = state->X;
			for (i = 0; i < 8; i++) {
#ifdef IMPROVED
				s0 = PCM_EIGHT(*window++);
#else
				s0 = *window++ >> 14;
				s0 = s0 + 1;
				s0 = s0 >> 3;
#endif
				*out = s0;
				out += channels;
			}
		}
	}
}

int sbc_synthesize_audio(struct sbc_decoder_state *state, struct sbc_frame *frame, int16_t *pcm)
{
	int ch, blk;

	switch (frame->subbands) {
	case 4:
		sbc_synthesize_four(state, frame, ch, blk, pcm);
		return frame->blocks * 4;

	case 8:
		sbc_synthesize_eight(state, frame, ch, blk, pcm);
		return frame->blocks * 8;

	default:
		return -EIO;
	}
}

static void sbc_matrix_eight(struct sbc_decoder_state *state, int ch)
{
	int32_t d0, d1, d2, d3;
	int32_t a0, a1, a2, a3;
	int32_t e0, e1, f0, f1;
	int32_t t0, t1, t2, t3;
	int32_t *v;

	v = &state->V[ch][state->offset[ch]];

	d0 = state->S[0] - state->S[7];
	d1 = state->S[1] - state->S[6];
	d2 = state->S[2] - state->S[5];
	d3 = state->S[3] - state->S[4];
	a0 = state->S[0] + state->S[7];
	a1 = state->S[1] + state->S[6];
	a2 = state->S[2] + state->S[5];
	a3 = state->S[3] + state->S[4];

	e0 = a0 - a3;
	e1 = a1 - a2;
	f0 = a0 + a3;
	f1 = a1 + a2;

	t0 = f0 - f1;
	v[0] = sbc_mul_q15(t0, synmatrix8[0][0]);

	t0 = sbc_mul_q15(d0, synmatrix8[1][0]);
	t1 = sbc_mul_q15(d1, synmatrix8[1][1]);
	t2 = sbc_mul_q15(d2, synmatrix8[1][2]);
	t3 = sbc_mul_q15(d3, synmatrix8[1][3]);
	t0 += t1;
	t0 += t2;
	t0 += t3;
	v[1] = t0;

	t0 = sbc_mul_q15(e0, synmatrix8[2][0]);
	t1 = sbc_mul_q15(e1, synmatrix8[2][1]);
	t0 += t1;
	v[2] = t0;

	t0 = sbc_mul_q15(d0, synmatrix8[3][0]);
	t1 = sbc_mul_q15(d1, synmatrix8[3][1]);
	t2 = sbc_mul_q15(d2, synmatrix8[3][2]);
	t3 = sbc_mul_q15(d3, synmatrix8[3][3]);
	t0 += t1;
	t0 += t2;
	t0 += t3;
	v[3] = t0;

	v[4] = 0;
	v[5] = -v[3];
	v[6] = -v[2];
	v[7] = -v[1];
	v[8] = -v[0];

	t0 = sbc_mul_q15(d0, synmatrix8[9][0]);
	t1 = sbc_mul_q15(d1, synmatrix8[9][1]);
	t2 = sbc_mul_q15(d2, synmatrix8[9][2]);
	t3 = sbc_mul_q15(d3, synmatrix8[9][3]);
	t0 += t1;
	t0 += t2;
	t0 += t3;
	v[9] = t0;

	t0 = sbc_mul_q15(e0, synmatrix8[10][0]);
	t1 = sbc_mul_q15(e1, synmatrix8[10][1]);
	t0 += t1;
	v[10] = t0;

	t0 = sbc_mul_q15(d0, synmatrix8[11][0]);
	t1 = sbc_mul_q15(d1, synmatrix8[11][1]);
	t2 = sbc_mul_q15(d2, synmatrix8[11][2]);
	t3 = sbc_mul_q15(d3, synmatrix8[11][3]);
	t0 += t1;
	t0 += t2;
	t0 += t3;
	v[11] = t0;

	v[12] = -(sbc_add(f0, f1) << 8);
	v[13] = v[11];
	v[14] = v[10];
	v[15] = v[9];
}

static void sbc_matrix_four(struct sbc_decoder_state *state, int ch)
{
	int32_t e, f, t0, t1;
	int32_t *v;
	register const int32_t *cosine;
	register int32_t d0, d1, a0, a1;

	v = &state->V[ch][state->offset[ch]];
	cosine = sbc_synth_cos_4;

	d0 = state->S[0] - state->S[3];
	d1 = state->S[1] - state->S[2];
	a0 = state->S[0] + state->S[3];
	a1 = state->S[1] + state->S[2];

	t0 = sbc_mul_q15(d0, *cosine++);
	t1 = sbc_mul_q15(d1, *cosine++);
	t0 = t0 + t1;
	e = a0 - a1;
	f = a0 + a1;

	v[0] = sbc_mul_q15(e, *cosine++);
	v[2] = 0;
	v[1] = t0;
	t1 = sbc_mul_q15(d1, *cosine++);
	v[3] = -t0;
	v[4] = -v[0];
	t0 = sbc_mul_q15(d0, *cosine++);
	v[6] = -(f << 8);
	t0 = t0 + t1;
	v[5] = t0;
	v[7] = t0;
}
