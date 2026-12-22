// error: passing array 'key' (which has 16 elements)
#include <sodium.h>

int main(void) {
  unsigned char msg[5] = {0}, nonce[crypto_secretbox_NONCEBYTES] = {0};
  unsigned char key[16] = {0}; // needs crypto_secretbox_KEYBYTES, 32
  unsigned char box[sizeof msg + crypto_secretbox_MACBYTES];
  return crypto_secretbox_easy(box, msg, sizeof msg, nonce, key);
}
