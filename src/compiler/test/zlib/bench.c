// bench deflate|inflate ROUNDS FILE, prints the compressed size
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zlib.h"

int main(int argc, char **argv) {
    const char *mode = argv[1];
    int rounds = atoi(argv[2]);
    FILE *in = fopen(argv[3], "rb");
    fseek(in, 0, SEEK_END);
    uLong size = (uLong)ftell(in);
    rewind(in);
    uLong bound = compressBound(size);
    Bytef *src = malloc(size), *packed = malloc(bound), *back = malloc(size);
    fread(src, 1, size, in);

    uLongf packed_size = bound, back_size = size;
    compress(packed, &packed_size, src, size);
    for (int i = 0; i < rounds; i++) {
        if (strcmp(mode, "deflate") == 0) {
            packed_size = bound;
            compress(packed, &packed_size, src, size);
        } else {
            back_size = size;
            uncompress(back, &back_size, packed, packed_size);
        }
    }
    back_size = size;
    if (uncompress(back, &back_size, packed, packed_size) != Z_OK || back_size != size || memcmp(src, back, size) != 0)
        return 1;
    printf("%lu\n", packed_size);
    return 0;
}
