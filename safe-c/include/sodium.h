/* Buffer sizes of the common libsodium functions, for Safe C.
 * Includes the real sodium.h, which is unchanged, and declares each function
 * again with the size of every buffer. Only the Safe C compiler reads this. */
#include_next <sodium.h>
#pragma clang safe_c types

/* core */
int sodium_init(void);

/* secretbox */
void crypto_secretbox_keygen(unsigned char *__counted_by(crypto_secretbox_KEYBYTES) k);
int crypto_secretbox_easy(
    unsigned char *__counted_by(mlen + crypto_secretbox_MACBYTES) c,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_secretbox_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_secretbox_KEYBYTES) k);
int crypto_secretbox_open_easy(
    unsigned char *_Nullable __counted_by_or_null((clen - crypto_secretbox_MACBYTES) * (clen >= crypto_secretbox_MACBYTES)) m,
    const unsigned char *__counted_by(clen) c,
    unsigned long long clen,
    const unsigned char *__counted_by(crypto_secretbox_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_secretbox_KEYBYTES) k);
int crypto_secretbox_detached(
    unsigned char *__counted_by(mlen) c,
    unsigned char *__counted_by(crypto_secretbox_MACBYTES) mac,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_secretbox_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_secretbox_KEYBYTES) k);
int crypto_secretbox_open_detached(
    unsigned char *_Nullable __counted_by_or_null(clen) m,
    const unsigned char *__counted_by(clen) c,
    const unsigned char *__counted_by(crypto_secretbox_MACBYTES) mac,
    unsigned long long clen,
    const unsigned char *__counted_by(crypto_secretbox_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_secretbox_KEYBYTES) k);

/* box */
int crypto_box_keypair(
    unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk,
    unsigned char *__counted_by(crypto_box_SECRETKEYBYTES) sk);
int crypto_box_seed_keypair(
    unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk,
    unsigned char *__counted_by(crypto_box_SECRETKEYBYTES) sk,
    const unsigned char *__counted_by(crypto_box_SEEDBYTES) seed);
int crypto_box_easy(
    unsigned char *__counted_by(mlen + crypto_box_MACBYTES) c,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_box_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk,
    const unsigned char *__counted_by(crypto_box_SECRETKEYBYTES) sk);
int crypto_box_open_easy(
    unsigned char *_Nullable __counted_by_or_null((clen - crypto_box_MACBYTES) * (clen >= crypto_box_MACBYTES)) m,
    const unsigned char *__counted_by(clen) c,
    unsigned long long clen,
    const unsigned char *__counted_by(crypto_box_NONCEBYTES) n,
    const unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk,
    const unsigned char *__counted_by(crypto_box_SECRETKEYBYTES) sk);
int crypto_box_seal(
    unsigned char *__counted_by(mlen + crypto_box_SEALBYTES) c,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk);
int crypto_box_seal_open(
    unsigned char *_Nullable __counted_by_or_null((clen - crypto_box_SEALBYTES) * (clen >= crypto_box_SEALBYTES)) m,
    const unsigned char *__counted_by(clen) c,
    unsigned long long clen,
    const unsigned char *__counted_by(crypto_box_PUBLICKEYBYTES) pk,
    const unsigned char *__counted_by(crypto_box_SECRETKEYBYTES) sk);

/* sign */
int crypto_sign_keypair(
    unsigned char *__counted_by(crypto_sign_PUBLICKEYBYTES) pk,
    unsigned char *__counted_by(crypto_sign_SECRETKEYBYTES) sk);
int crypto_sign_seed_keypair(
    unsigned char *__counted_by(crypto_sign_PUBLICKEYBYTES) pk,
    unsigned char *__counted_by(crypto_sign_SECRETKEYBYTES) sk,
    const unsigned char *__counted_by(crypto_sign_SEEDBYTES) seed);
int crypto_sign_detached(
    unsigned char *__counted_by(crypto_sign_BYTES) sig,
    unsigned long long *_Nullable siglen_p,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_sign_SECRETKEYBYTES) sk);
int crypto_sign_verify_detached(
    const unsigned char *__counted_by(crypto_sign_BYTES) sig,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_sign_PUBLICKEYBYTES) pk);
int crypto_sign(
    unsigned char *__counted_by(mlen + crypto_sign_BYTES) sm,
    unsigned long long *_Nullable smlen_p,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *__counted_by(crypto_sign_SECRETKEYBYTES) sk);
int crypto_sign_open(
    unsigned char *_Nullable __counted_by_or_null((smlen - crypto_sign_BYTES) * (smlen >= crypto_sign_BYTES)) m,
    unsigned long long *_Nullable mlen_p,
    const unsigned char *__counted_by(smlen) sm,
    unsigned long long smlen,
    const unsigned char *__counted_by(crypto_sign_PUBLICKEYBYTES) pk);

/* aead */
void crypto_aead_xchacha20poly1305_ietf_keygen(unsigned char *__counted_by(crypto_aead_xchacha20poly1305_ietf_KEYBYTES) k);
int crypto_aead_xchacha20poly1305_ietf_encrypt(
    unsigned char *__counted_by(mlen + crypto_aead_xchacha20poly1305_ietf_ABYTES) c,
    unsigned long long *_Nullable clen_p,
    const unsigned char *_Nullable __counted_by(mlen) m,
    unsigned long long mlen,
    const unsigned char *_Nullable __counted_by(adlen) ad,
    unsigned long long adlen,
    const unsigned char *_Nullable nsec,
    const unsigned char *__counted_by(crypto_aead_xchacha20poly1305_ietf_NPUBBYTES) npub,
    const unsigned char *__counted_by(crypto_aead_xchacha20poly1305_ietf_KEYBYTES) k);
int crypto_aead_xchacha20poly1305_ietf_decrypt(
    unsigned char *_Nullable __counted_by_or_null((clen - crypto_aead_xchacha20poly1305_ietf_ABYTES) * (clen >= crypto_aead_xchacha20poly1305_ietf_ABYTES)) m,
    unsigned long long *_Nullable mlen_p,
    unsigned char *_Nullable nsec,
    const unsigned char *__counted_by(clen) c,
    unsigned long long clen,
    const unsigned char *_Nullable __counted_by(adlen) ad,
    unsigned long long adlen,
    const unsigned char *__counted_by(crypto_aead_xchacha20poly1305_ietf_NPUBBYTES) npub,
    const unsigned char *__counted_by(crypto_aead_xchacha20poly1305_ietf_KEYBYTES) k);

/* hashing */
int crypto_generichash(
    unsigned char *__counted_by(outlen) out,
    size_t outlen,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen,
    const unsigned char *_Nullable __counted_by(keylen) key,
    size_t keylen);
int crypto_generichash_init(
    crypto_generichash_state *state,
    const unsigned char *_Nullable __counted_by(keylen) key,
    const size_t keylen,
    const size_t outlen);
int crypto_generichash_update(
    crypto_generichash_state *state,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen);
int crypto_generichash_final(
    crypto_generichash_state *state,
    unsigned char *__counted_by(outlen) out,
    const size_t outlen);
int crypto_hash_sha256(
    unsigned char *__counted_by(crypto_hash_sha256_BYTES) out,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen);
int crypto_hash_sha512(
    unsigned char *__counted_by(crypto_hash_sha512_BYTES) out,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen);
int crypto_shorthash(
    unsigned char *__counted_by(crypto_shorthash_BYTES) out,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen,
    const unsigned char *__counted_by(crypto_shorthash_KEYBYTES) k);

/* auth */
void crypto_auth_keygen(unsigned char *__counted_by(crypto_auth_KEYBYTES) k);
int crypto_auth(
    unsigned char *__counted_by(crypto_auth_BYTES) out,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen,
    const unsigned char *__counted_by(crypto_auth_KEYBYTES) k);
int crypto_auth_verify(
    const unsigned char *__counted_by(crypto_auth_BYTES) h,
    const unsigned char *_Nullable __counted_by(inlen) in,
    unsigned long long inlen,
    const unsigned char *__counted_by(crypto_auth_KEYBYTES) k);

/* key exchange */
int crypto_kx_keypair(
    unsigned char *__counted_by(crypto_kx_PUBLICKEYBYTES) pk,
    unsigned char *__counted_by(crypto_kx_SECRETKEYBYTES) sk);
int crypto_kx_client_session_keys(
    unsigned char *_Nullable __counted_by_or_null(crypto_kx_SESSIONKEYBYTES) rx,
    unsigned char *_Nullable __counted_by_or_null(crypto_kx_SESSIONKEYBYTES) tx,
    const unsigned char *__counted_by(crypto_kx_PUBLICKEYBYTES) client_pk,
    const unsigned char *__counted_by(crypto_kx_SECRETKEYBYTES) client_sk,
    const unsigned char *__counted_by(crypto_kx_PUBLICKEYBYTES) server_pk);
int crypto_kx_server_session_keys(
    unsigned char *_Nullable __counted_by_or_null(crypto_kx_SESSIONKEYBYTES) rx,
    unsigned char *_Nullable __counted_by_or_null(crypto_kx_SESSIONKEYBYTES) tx,
    const unsigned char *__counted_by(crypto_kx_PUBLICKEYBYTES) server_pk,
    const unsigned char *__counted_by(crypto_kx_SECRETKEYBYTES) server_sk,
    const unsigned char *__counted_by(crypto_kx_PUBLICKEYBYTES) client_pk);
int crypto_scalarmult_base(
    unsigned char *__counted_by(crypto_scalarmult_BYTES) q,
    const unsigned char *__counted_by(crypto_scalarmult_SCALARBYTES) n);
int crypto_scalarmult(
    unsigned char *__counted_by(crypto_scalarmult_BYTES) q,
    const unsigned char *__counted_by(crypto_scalarmult_SCALARBYTES) n,
    const unsigned char *__counted_by(crypto_scalarmult_BYTES) p);

/* key derivation and passwords */
int crypto_kdf_derive_from_key(
    unsigned char *__counted_by(subkey_len) subkey,
    size_t subkey_len,
    uint64_t subkey_id,
    const char *__counted_by(crypto_kdf_CONTEXTBYTES) ctx,
    const unsigned char *__counted_by(crypto_kdf_KEYBYTES) key);
void crypto_kdf_keygen(unsigned char *__counted_by(crypto_kdf_KEYBYTES) k);
int crypto_pwhash(
    unsigned char *const __counted_by(outlen) out,
    unsigned long long outlen,
    const char *const __counted_by(passwdlen) passwd,
    unsigned long long passwdlen,
    const unsigned char *const __counted_by(crypto_pwhash_SALTBYTES) salt,
    unsigned long long opslimit,
    size_t memlimit,
    int alg);

/* random bytes and utilities */
void randombytes_buf(
    void *const __sized_by(size) buf,
    const size_t size);
uint32_t randombytes_random(void);
uint32_t randombytes_uniform(const uint32_t upper_bound);
void sodium_memzero(
    void *const __sized_by(len) pnt,
    const size_t len);
int sodium_memcmp(
    const void *const __sized_by(len) b1_,
    const void *const __sized_by(len) b2_,
    size_t len);
void sodium_increment(
    unsigned char *__counted_by(nlen) n,
    const size_t nlen);
int sodium_is_zero(
    const unsigned char *__counted_by(nlen) n,
    const size_t nlen);
