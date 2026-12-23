// error: 's' is used after it was passed to 'sodium_free'
#include <sodium.h>
#include <stdlib.h>

struct secret { unsigned char key[crypto_secretbox_KEYBYTES]; };

int main(void) {
  if (sodium_init() < 0) return 1;
  struct secret *s = sodium_malloc(sizeof *s);
  if (!s) return 1;
  randombytes_buf(s->key, sizeof s->key);
  sodium_free(s);
  s->key[0] = 0;
  return 0;
}
