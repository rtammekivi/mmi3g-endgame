/* LibTomCrypt, modular cryptographic library -- Tom St Denis
 *
 * LibTomCrypt is a library that provides various cryptographic
 * algorithms in a highly modular and flexible manner.
 *
 * The library is free for all purposes without any express
 * gurantee it works.
 *
 * Tom St Denis, tomstdenis@iahu.ca, http://libtomcrypt.org
 */
#include "mycrypt.h"

extern int gn_random_get_random_bin(unsigned char *buf, unsigned long len);
extern int hash_data(const unsigned char *in, unsigned long inlen, unsigned char *out);

static const struct {
   unsigned char glen, g[1], plen, p[98];
} dh_params = {
   1, { 4 },
   98, {
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x0f,
   0xae, 0x5f }
};

int dh_make_key_ex(dh_key *key);

int dh_make_key(dh_key *key)
{
   return dh_make_key_ex(key);
}

int dh_make_key_ex(dh_key *key)
{
   unsigned char *buf;
   mp_int p, g;
   int err;

   buf = XMALLOC(96);
   if (buf == NULL) {
      return CRYPT_MEM;
   }

   /* make up random string */
   if ((err = gn_random_get_random_bin(buf, 96)) != 0) {
      goto error;
   }

   /* init parameters */
   if ((err = mp_init_multi(&g, &p, &key->x, &key->y, NULL, NULL, NULL, NULL)) != MP_OKAY) {
      XFREE(buf);
      return mpi_to_ltc_error(err);
   }
   if ((err = mp_read_unsigned_bin(&g, (unsigned char *)dh_params.g, dh_params.glen)) != MP_OKAY) { goto error; }
   if ((err = mp_read_unsigned_bin(&p, (unsigned char *)dh_params.p, dh_params.plen)) != MP_OKAY) { goto error; }

   /* load the x value */
   if ((err = mp_read_unsigned_bin(&key->x, buf, 96)) != MP_OKAY)          { goto error; }
   if ((err = mp_exptmod(&g, &key->x, &p, &key->y)) != MP_OKAY)            { goto error; }
   key->type = PK_PRIVATE;

   /* free up ram */
   err = CRYPT_OK;
   goto done;
error:
   err = mpi_to_ltc_error(err);
   mp_clear_multi(&key->x, &key->y, NULL, NULL, NULL, NULL, NULL, NULL);
done:
   mp_clear_multi(&p, &g, NULL, NULL, NULL, NULL, NULL, NULL);
   XFREE(buf);
   return err;
}

void dh_free(dh_key *key)
{
   _ARGCHK(key != NULL);
   mp_clear_multi(&key->x, &key->y, NULL, NULL, NULL, NULL, NULL, NULL);
}

#define OUTPUT_BIGNUM(num, out, y, z)                                                             \
{                                                                                                 \
      z = (unsigned long)mp_unsigned_bin_size(num);                                               \
      STORE32L(98, out+y);                                                                        \
      y += 4;                                                                                     \
      for (x = 0; x < 98 - z; x++) out[y++] = 0;                                                  \
      if ((err = mp_to_unsigned_bin(num, out+y)) != MP_OKAY) { return mpi_to_ltc_error(err); }    \
      y += z;                                                                                     \
}

int dh_export(unsigned char *out, unsigned long *outlen, int type, dh_key *key)
{
   unsigned long x, y, z;
   int err;

   _ARGCHK(out != NULL);
   _ARGCHK(outlen != NULL);
   _ARGCHK(key != NULL);

   /* can we store the static header?  */
   if (*outlen < (type == PK_PRIVATE ? 210 : 108)) {
      return CRYPT_BUFFER_OVERFLOW;
   }

   if (type == PK_PRIVATE && key->type != PK_PRIVATE) {
      return CRYPT_PK_NOT_PRIVATE;
   }

   /* header */
   y = PACKET_SIZE;

   /* header */
   out[y++] = type;
   out[y++] = (unsigned char)(96 / 8);

   /* export y */
   OUTPUT_BIGNUM(&key->y, out, y, z);

   if (type == PK_PRIVATE) {
      /* export x */
      OUTPUT_BIGNUM(&key->x, out, y, z);
   }

   /* store header */
   packet_store_header(out, PACKET_SECT_DH, PACKET_SUB_KEY);

   /* store len */
   *outlen = y;
   return CRYPT_OK;
}

#define INPUT_BIGNUM(num, in, x, y)                              \
{                                                                \
     /* load value */                                            \
     if ((y + 4) > inlen) {                                      \
        err = CRYPT_INVALID_PACKET;                              \
        goto error;                                              \
     }                                                           \
     LOAD32L(x, in+y);                                           \
     y += 4;                                                     \
                                                                 \
     /* sanity check... */                                       \
     if ((x+y) > inlen) {                                        \
        err = CRYPT_INVALID_PACKET;                              \
        goto error;                                              \
     }                                                           \
                                                                 \
     /* load it */                                               \
     if ((err = mp_read_unsigned_bin(num, (unsigned char *)in+y, (int)x)) != MP_OKAY) {\
        err = mpi_to_ltc_error(err);                             \
        goto error;                                              \
     }                                                           \
     y += x;                                                     \
}

int dh_import(const unsigned char *in, unsigned long inlen, dh_key *key)
{
   unsigned long x, y;
   int err;

   _ARGCHK(in != NULL);
   _ARGCHK(key != NULL);

   /* make sure valid length */
   if ((2+PACKET_SIZE) > inlen) {
      return CRYPT_INVALID_PACKET;
   }

   /* check type byte */
   if ((err = packet_valid_header((unsigned char *)in, PACKET_SECT_DH, PACKET_SUB_KEY)) != CRYPT_OK) {
      return err;
   }

   /* init */
   if ((err = mp_init_multi(&key->x, &key->y, NULL, NULL, NULL, NULL, NULL, NULL)) != MP_OKAY) {
      return mpi_to_ltc_error(err);
   }

   /* advance past packet header */
   y = PACKET_SIZE;

   /* key type, e.g. private, public */
   key->type = (int)in[y++];

   /* key size in bytes */
   y++;

   /* type check both values */
   if ((key->type != PK_PUBLIC) && (key->type != PK_PRIVATE))  {
      err = CRYPT_PK_TYPE_MISMATCH;
      goto error;
   }

   /* load public value g^x mod p*/
   INPUT_BIGNUM(&key->y, in, x, y);

   if (key->type == PK_PRIVATE) {
      INPUT_BIGNUM(&key->x, in, x, y);
   }

   /* eliminate private key if public */
   if (key->type == PK_PUBLIC) {
      mp_clear(&key->x);
   }

   return CRYPT_OK;
error:
   mp_clear_multi(&key->y, &key->x, NULL, NULL, NULL, NULL, NULL, NULL);
   return err;
}

int dh_shared_secret(dh_key *private_key, dh_key *public_key,
                     unsigned char *out, unsigned long *outlen)
{
   mp_int tmp, p;
   unsigned long x;
   int err;

   _ARGCHK(private_key != NULL);
   _ARGCHK(public_key  != NULL);
   _ARGCHK(out         != NULL);
   _ARGCHK(outlen      != NULL);

   /* types valid? */
   if (private_key->type != PK_PRIVATE) {
      return CRYPT_PK_NOT_PRIVATE;
   }

   /* compute y^x mod p */
   if ((err = mp_init_multi(&tmp, &p, NULL, NULL, NULL, NULL, NULL, NULL)) != MP_OKAY) {
      return mpi_to_ltc_error(err);
   }

   if ((err = mp_read_unsigned_bin(&p, (unsigned char *)dh_params.p, dh_params.plen)) != MP_OKAY) { goto error; }
   if ((err = mp_exptmod(&public_key->y, &private_key->x, &p, &tmp)) != MP_OKAY)           { goto error; }

   /* enough space for output? */
   x = (unsigned long)mp_unsigned_bin_size(&tmp);
   if (*outlen < x) {
      err = CRYPT_BUFFER_OVERFLOW;
      goto done;
   }
   if ((err = mp_to_unsigned_bin(&tmp, out)) != MP_OKAY)                                   { goto error; }
   *outlen = x;
   err = CRYPT_OK;
   goto done;
error:
   err = mpi_to_ltc_error(err);
done:
   mp_clear_multi(&p, &tmp, NULL, NULL, NULL, NULL, NULL, NULL);
   return err;
}

int dh_encrypt_key_ex(const unsigned char *inkey, unsigned long keylen,
                      unsigned char *out,  unsigned long *len, dh_key *key);

int dh_encrypt_key(const unsigned char *inkey, unsigned long keylen,
                   unsigned char *out,  unsigned long *len, dh_key *key)
{
    return dh_encrypt_key_ex(inkey, keylen, out, len, key);
}

int dh_encrypt_key_ex(const unsigned char *inkey, unsigned long keylen,
                      unsigned char *out,  unsigned long *len, dh_key *key)
{
    unsigned char *pub_expt, *dh_shared, *skey;
    dh_key pubkey;
    unsigned long pubkeysize, x, y;
    int err;

    _ARGCHK(inkey != NULL);
    _ARGCHK(out   != NULL);
    _ARGCHK(len   != NULL);
    _ARGCHK(key   != NULL);

    pub_expt  = XMALLOC(224);
    dh_shared = XMALLOC(100);
    skey      = XMALLOC(16);
    if (pub_expt == NULL || dh_shared == NULL || skey == NULL) {
       XFREE(pub_expt);
       XFREE(dh_shared);
       XFREE(skey);
       return CRYPT_MEM;
    }

    /* make a random key and export the public copy */
    if ((err = dh_make_key_ex(&pubkey)) != CRYPT_OK) {
       goto LBL_ERR;
    }

    pubkeysize = 224;
    if ((err = dh_export(pub_expt, &pubkeysize, PK_PUBLIC, &pubkey)) != CRYPT_OK) {
       goto LBL_FREE;
    }

    /* now check if the out buffer is big enough */
    if (*len < (9 + PACKET_SIZE + pubkeysize + keylen)) {
       err = CRYPT_BUFFER_OVERFLOW;
       goto LBL_FREE;
    }

    x = 100;
    if ((err = dh_shared_secret(&pubkey, key, dh_shared, &x)) != CRYPT_OK) {
       goto LBL_FREE;
    }

    hash_data(dh_shared, x, skey);

    /* store header */
    packet_store_header(out, PACKET_SECT_DH, PACKET_SUB_ENC_KEY);

    /* output header */
    y = PACKET_SIZE;

    /* size of hash name and the name itself */
    out[y++] = 3;

    /* length of DH pubkey and the key itself */
    STORE32L(pubkeysize, out+y);
    y += 4;
    memcpy(out+y, pub_expt, pubkeysize);
    y += pubkeysize;

    /* Store the encrypted key */
    STORE32L(keylen, out+y);
    y += 4;

    for (x = 0; x < keylen; x++, y++) {
      out[y] = skey[x] ^ inkey[x];
    }
    *len = y;

LBL_FREE:
    dh_free(&pubkey);
LBL_ERR:
    XFREE(skey);
    XFREE(dh_shared);
    XFREE(pub_expt);
    return err;
}

int dh_decrypt_key(const unsigned char *in, unsigned long inlen,
                         unsigned char *outkey, unsigned long *keylen,
                         dh_key *key)
{
   unsigned char *shared_secret, *skey;
   dh_key pubkey;
   unsigned long x, y, keysize;
   int err;

   _ARGCHK(in     != NULL);
   _ARGCHK(outkey != NULL);
   _ARGCHK(keylen != NULL);
   _ARGCHK(key    != NULL);

   shared_secret = XMALLOC(224);
   skey          = XMALLOC(16);
   if (shared_secret == NULL || skey == NULL) {
      XFREE(shared_secret);
      XFREE(skey);
      return CRYPT_MEM;
   }

   /* right key type? */
   if (key->type != PK_PRIVATE) {
      err = CRYPT_PK_NOT_PRIVATE;
      goto done;
   }

   /* check if initial header should fit */
   if (inlen < PACKET_SIZE+1+4+4) {
      err = CRYPT_INVALID_PACKET;
      goto done;
   } else {
      inlen -= PACKET_SIZE+1+4+4;
   }

   /* is header correct? */
   if ((err = packet_valid_header((unsigned char *)in, PACKET_SECT_DH, PACKET_SUB_ENC_KEY)) != CRYPT_OK)  {
      goto done;
   }

   /* now lets get the hash name */
   y = PACKET_SIZE;
   y++;

   /* get public key */
   LOAD32L(x, in+y);

   /* now check if the imported key will fit */
   if (inlen < x) {
      err = CRYPT_INVALID_PACKET;
      goto done;
   } else {
      inlen -= x;
   }

   y += 4;
   if ((err = dh_import(in+y, x, &pubkey)) != CRYPT_OK) {
      goto done;
   }
   y += x;

   /* make shared key */
   x = 224;
   if ((err = dh_shared_secret(key, &pubkey, shared_secret, &x)) != CRYPT_OK) {
      dh_free(&pubkey);
      goto done;
   }
   dh_free(&pubkey);

   hash_data(shared_secret, x, skey);

   /* load in the encrypted key */
   LOAD32L(keysize, in+y);

   /* will the outkey fit as part of the input */
   if (inlen < keysize) {
      err = CRYPT_INVALID_PACKET;
      goto done;
   } else {
      inlen -= keysize;
   }

   if (keysize > *keylen) {
       err = CRYPT_BUFFER_OVERFLOW;
       goto done;
   }
   y += 4;

   *keylen = keysize;

   for (x = 0; x < keysize; x++, y++) {
      outkey[x] = skey[x] ^ in[y];
   }

   err = CRYPT_OK;
done:
   XFREE(shared_secret);
   XFREE(skey);
   return err;
}
