// bench fast|hc|decompress ROUNDS FILE, prints the compressed size
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lz4.h"
#include "lz4hc.h"

int main(int argc, char **argv) {
    const char *mode = argv[1];
    int rounds = atoi(argv[2]);
    FILE *in = fopen(argv[3], "rb");
    fseek(in, 0, SEEK_END);
    int size = (int)ftell(in);
    rewind(in);
    int bound = LZ4_compressBound(size);
    char *src = malloc(size), *packed = malloc(bound), *back = malloc(size);
    fread(src, 1, size, in);

    int packed_size = LZ4_compress_HC(src, packed, size, bound, LZ4HC_CLEVEL_DEFAULT);
    for (int i = 0; i < rounds; i++) {
        if (strcmp(mode, "fast") == 0)
            packed_size = LZ4_compress_default(src, packed, size, bound);
        else if (strcmp(mode, "hc") == 0)
            packed_size = LZ4_compress_HC(src, packed, size, bound, LZ4HC_CLEVEL_DEFAULT);
        else
            LZ4_decompress_safe(packed, back, packed_size, size);
    }
    if (LZ4_decompress_safe(packed, back, packed_size, size) != size || memcmp(src, back, size) != 0)
        return 1;
    printf("%d\n", packed_size);
    return 0;
}
