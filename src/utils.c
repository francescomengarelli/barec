#include "utils.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

long flen(FILE *f);

int readfile(const char *path, char **out_buf) {

    FILE *f   = NULL;
    char *buf = NULL;

    f = fopen(path, "rb");

    if (!f)
        goto cleanup;

    long len = flen(f);

    if (len < 0)
        goto cleanup;

    buf = malloc(len + 1);

    if (!buf)
        goto cleanup;

    buf[len]    = '\0';
    size_t read = fread(buf, 1, len, f);

    if ((long) read != len)
        goto cleanup;

    fclose(f);
    *out_buf = buf;

    return 0;

cleanup:
    if (f)
        fclose(f);
    if (buf)
        free(buf);

    return 1;
}

long flen(FILE *f) {
    if (fseek(f, 0, SEEK_END) != 0)
        return -1;

    long len = ftell(f);

    rewind(f);

    return len;
}
