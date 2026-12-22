// Encrypts, signs and hashes with the real libsodium.
#include <sodium.h>

int main(void) {
  if (sodium_init() < 0) return 1;
  unsigned char msg[5] = {'h', 'e', 'l', 'l', 'o'};

  unsigned char key[crypto_secretbox_KEYBYTES], nonce[crypto_secretbox_NONCEBYTES];
  unsigned char box[sizeof msg + crypto_secretbox_MACBYTES], back[sizeof msg];
  crypto_secretbox_keygen(key);
  randombytes_buf(nonce, sizeof nonce);
  if (crypto_secretbox_easy(box, msg, sizeof msg, nonce, key) != 0) return 2;
  if (crypto_secretbox_open_easy(back, box, sizeof box, nonce, key) != 0) return 3;
  if (sodium_memcmp(back, msg, sizeof msg) != 0) return 4;

  // Too short to be a box: refused by libsodium as usual.
  if (crypto_secretbox_open_easy(back, box, 3, nonce, key) != -1) return 5;

  unsigned char pk[crypto_sign_PUBLICKEYBYTES], sk[crypto_sign_SECRETKEYBYTES];
  unsigned char sig[crypto_sign_BYTES], hash[32];
  if (crypto_sign_keypair(pk, sk) != 0) return 6;
  if (crypto_sign_detached(sig, 0, msg, sizeof msg, sk) != 0) return 7;
  if (crypto_sign_verify_detached(sig, msg, sizeof msg, pk) != 0) return 8;
  if (crypto_generichash(hash, sizeof hash, msg, sizeof msg, 0, 0) != 0) return 9;
  return 0;
}
