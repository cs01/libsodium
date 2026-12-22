// error: passing array 'nonce' (which has 24 elements)
#include <sodium.h>

int main(void) {
  unsigned char msg[5] = {0}, nonce[crypto_secretbox_NONCEBYTES] = {0};
  unsigned char key[crypto_secretbox_KEYBYTES] = {0};
  unsigned char box[sizeof msg + crypto_secretbox_MACBYTES];
  return crypto_secretbox_easy(box, msg, sizeof msg, key, nonce); // swapped
}
