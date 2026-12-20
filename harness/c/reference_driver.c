/* The reference's driver: « reference <unit> [cases [answers]] » reads a file of cases (/cases/cases) and writes a
   file of answers (/answers/answers), one answer per case. Framing (the judge's, little-endian): cases
   « <u32 length><bytes> »…, answers « <u32 index><u8 status><u32 length><bytes> »…; status 0 with the answer, or
   1, a refusal, with nothing (only `decode` refuses, and only an empty input: the original needs one byte of data
   before its three of padding).

   It holds the original's utf8.h, unchanged (reference/utf8.h: branchless-utf8 by Christopher Wellons, public
   domain). The original reads four bytes at each step and asks for three bytes of zero padding after the data: each
   case is given to it in a block of exactly its length plus those three zero bytes, so that the sanitizers stop the
   reference at once on a read beyond them.

   Units (port/LEAVES.md says the same to who writes one):
   - validate:   the README's loop over the whole input:             <u8: 1 when no step reported an error, else 0>
   - decode:     the first character of the input, decoded once:     <u32 c><u32 e><u32 consumed>
   - decode_all: the README's loop, over the whole input:            <u32 errors OR'd><u32 c>… */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../reference/utf8.h"

static unsigned long u32_at(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) | ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static void put_u32(FILE *f, unsigned long v)
{
    fputc((int)(v & 255), f); fputc((int)((v >> 8) & 255), f); fputc((int)((v >> 16) & 255), f); fputc((int)((v >> 24) & 255), f);
}

static void set_u32(unsigned char *p, uint32_t v)
{
    p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); p[2] = (unsigned char)(v >> 16); p[3] = (unsigned char)(v >> 24);
}

/* The answer of one unit to one case, in `out` (room for 4 + 4 × n bytes at least); its length in *len. */
static void answer(int unit, unsigned char *block, size_t n, unsigned char *out, size_t *len)
{
    if (unit == 0) {                                   /* validate: 1 when no step of the loop reports an error */
        unsigned char *p = block, *end = block + n;
        int errors = 0;
        while (p < end) {
            uint32_t c;
            int e;
            p = utf8_decode(p, &c, &e);
            errors |= e;
        }
        out[0] = errors == 0;
        *len = 1;
    } else if (unit == 1) {                            /* decode: the first character, whatever the input's length */
        uint32_t c;
        int e;
        unsigned char *next = utf8_decode(block, &c, &e);
        set_u32(out, c);
        set_u32(out + 4, (uint32_t)e);
        set_u32(out + 8, (uint32_t)(next - block));
        *len = 12;
    } else {                                           /* decode_all */
        unsigned char *p = block, *end = block + n;
        int errors = 0;
        size_t at = 4;
        while (p < end) {
            uint32_t c;
            int e;
            p = utf8_decode(p, &c, &e);
            errors |= e;
            set_u32(out + at, c);
            at += 4;
        }
        set_u32(out, (uint32_t)errors);
        *len = at;
    }
}

int main(int argc, char **argv)
{
    static const char *const units[] = {"validate", "decode", "decode_all"};
    FILE *in, *out;
    unsigned char *cases;
    long size;
    size_t at = 0;
    unsigned long index = 0;
    int unit;
    if (argc < 2 || argc > 4)
        return 2;
    for (unit = 0; unit < 3 && strcmp(argv[1], units[unit]); unit++)
        ;
    if (unit == 3)
        return 2;
    in = fopen(argc > 2 ? argv[2] : "/cases/cases", "rb");
    if (!in || fseek(in, 0, SEEK_END) || (size = ftell(in)) < 0 || fseek(in, 0, SEEK_SET))
        return 3;
    cases = malloc((size_t)size + 1);
    if (!cases || fread(cases, 1, (size_t)size, in) != (size_t)size)
        return 3;
    fclose(in);
    out = fopen(argc > 3 ? argv[3] : "/answers/answers", "wb");
    if (!out)
        return 3;
    while (at + 4 <= (size_t)size) {
        unsigned long n = u32_at(cases + at);
        unsigned char *block, *buffer;
        size_t len = 0;
        at += 4;
        if (n > (size_t)size - at)
            return 3;
        /* exactly the case's bytes and the three bytes of zero padding the original asks for, in a block of their own */
        block = calloc(n + 3, 1);
        buffer = calloc(4 * n + 16, 1);
        if (!block || !buffer)
            return 3;
        memcpy(block, cases + at, n);
        if (unit == 1 && n == 0) {
            put_u32(out, index++);
            fputc(1, out);
            put_u32(out, 0);
        } else {
            answer(unit, block, n, buffer, &len);
            put_u32(out, index++);
            fputc(0, out);
            put_u32(out, len);
            fwrite(buffer, 1, len, out);
        }
        free(block);
        free(buffer);
        at += n;
    }
    free(cases);
    return (at == (size_t)size && fclose(out) == 0) ? 0 : 3;
}
