/*
This code was taken from the SPHINCS reference implementation and is public domain.
*/

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#include <stdlib.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

#include "randombytes.h"

#ifndef _WIN32
static int fd = -1;
#endif

void _randombytes(unsigned char *x, unsigned long long xlen)
{
#ifdef _WIN32
    while (xlen > 0) {
        ULONG chunk = xlen < 1048576 ? (ULONG)xlen : 1048576;
        NTSTATUS status = BCryptGenRandom(NULL, x, chunk, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        if (!BCRYPT_SUCCESS(status)) {
            abort();
        }
        x += chunk;
        xlen -= chunk;
    }
#else
    int i;

    if (fd == -1) {
        for (;;) {
            fd = open("/dev/urandom", O_RDONLY);
            if (fd != -1) {
                break;
            }
            sleep(1);
        }
    }

    while (xlen > 0) {
        if (xlen < 1048576) {
            i = xlen;
        }
        else {
            i = 1048576;
        }

        i = read(fd, x, i);
        if (i < 1) {
            sleep(1);
            continue;
        }

        x += i;
        xlen -= i;
    }
#endif
}
