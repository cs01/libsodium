// error: passing array 'sig' (which has 32 elements)
#include <sodium.h>

int main(void) {
  unsigned char pk[crypto_sign_PUBLICKEYBYTES] = {0}, msg[5] = {0};
  unsigned char sig[32] = {0}; // needs crypto_sign_BYTES, 64
  return crypto_sign_verify_detached(sig, msg, sizeof msg, pk);
}
