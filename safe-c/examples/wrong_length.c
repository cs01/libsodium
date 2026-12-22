// stops: Bounds check failed
// The length comes from the input, so this one is caught when it runs.
#include <sodium.h>

int main(int argc, char *_Nullable *_Nonnull argv) {
  unsigned char msg[5] = {0}, hash[32];
  unsigned long long claimed = 200ULL + (unsigned long long)argc;
  return crypto_generichash(hash, sizeof hash, msg, claimed, 0, 0);
}
