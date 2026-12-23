# libsodium with Safe C

A demo: [Safe C](https://github.com/safe-c-project/safe-c) checks code that calls libsodium, and libsodium's own
headers and sources are unchanged. Everything added is in this folder.

`include/sodium.h` includes the real `sodium.h`, then declares 48 common functions again with the size of each
buffer, and with `sodium_free` named as what frees `sodium_malloc` memory. Only programs built with Safe C read it.

An existing program changes only its build command:

```sh
cc app.c -lsodium                          # before
safecc -I safe-c/include app.c -lsodium    # after
```

```c
unsigned char key[crypto_secretbox_KEYBYTES], nonce[crypto_secretbox_NONCEBYTES];
crypto_secretbox_easy(box, msg, sizeof msg, key, nonce);   // swapped
```

```text
error: passing array 'nonce' (which has 24 elements) to parameter 'k' ... with count value of 32 always fails
```

| Example | Result |
|---|---|
| [`short_key.c`](examples/short_key.c) | compile error |
| [`swapped_key_nonce.c`](examples/swapped_key_nonce.c) | compile error |
| [`no_room_for_mac.c`](examples/no_room_for_mac.c) | compile error |
| [`short_signature.c`](examples/short_signature.c) | compile error |
| [`wrong_free.c`](examples/wrong_free.c): `free` on `sodium_malloc` memory | compile error |
| [`leak.c`](examples/leak.c): a missing `sodium_free` | compile error |
| [`use_after_free.c`](examples/use_after_free.c) | compile error |
| [`wrong_length.c`](examples/wrong_length.c) | stops when it runs, before reading past the buffer |
| [`ok.c`](examples/ok.c) | encrypts, signs and hashes; also builds with any C compiler |
| [`guarded_ok.c`](examples/guarded_ok.c) | keeps a key in `sodium_malloc` memory and frees it |

Clang with `-Wall -Wextra` accepts the first seven without a warning.

To run them, with libsodium and Safe C 0.5.27 installed:

```sh
SAFECC=safecc PREFIX=/usr/local safe-c/check.sh
```

Not covered: the other functions, including `sodium_allocarray`.
libsodium's own `.c` files aren't checked here. The sizes were written with AI help and checked against the headers.

This is not part of libsodium and isn't endorsed by its author.
