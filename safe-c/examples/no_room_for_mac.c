// error: passing array 'box' (which has 5 elements)
#include <sodium.h>

int main(void) {
  unsigned char msg[5] = {0}, nonce[crypto_secretbox_NONCEBYTES] = {0};
  unsigned char key[crypto_secretbox_KEYBYTES] = {0};
  unsigned char box[sizeof msg]; // no room for the MAC
  return crypto_secretbox_easy(box, msg, sizeof msg, nonce, key);
}
