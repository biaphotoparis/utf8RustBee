/* The generator of cases: « generate <unit> <count> [cases] », the seed (hexadecimal) on its input; writes
   /cases/cases (the judge's framing: « <u32 length><bytes> »…). Units: validate, decode, decode_all.
   - FIXED cases, at every draw: the edges of UTF-8 (the first and last code point of each length, the surrogates'
     edges, the first value out of range), every kind of overlong form, a lone continuation byte, a lead byte whose
     sequence is cut short, bytes no sequence can start with (0xC0, 0xC1, 0xF5 to 0xFF), and zero bytes among data.
   - DRAWN cases: a run of valid characters of every length, each with a chance of a fault (a byte changed to any
     value, a byte dropped, a continuation byte put in the wrong place, the run cut inside a character), runs of
     bytes of any value, and, for « decode », a first byte of every value followed by tail bytes taken from the
     values that matter (0x80, 0xBF, 0x00, 0x7F, 0xC0, 0xFF…).
   The order is drawn too. A wrong unit that is accepted names a path these cases do not reach: add the case here.
   « decode » refuses the empty input (the original needs a byte of data before its three of padding): the empty case
   is always drawn for it. The manifest's bounds: 64 bytes for validate and decode_all, 8 for decode. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LONGEST = 64 };

static unsigned long long state[2];

static unsigned long long next(void)
{
    unsigned long long a = state[0], b = state[1];
    state[0] = b;
    a ^= a << 23;
    state[1] = a ^ b ^ (a >> 17) ^ (b >> 26);
    return state[1] + b;
}

static size_t below(size_t n) { return (size_t)(next() % n); }

typedef struct { unsigned char bytes[LONGEST + 8]; size_t length; size_t most; } text;

static void put(text *t, int byte) { if (t->length < t->most) t->bytes[t->length++] = (unsigned char)byte; }

/* One character of the code point c, in the canonical form (the original's encoder's own). */
static void encode(text *t, unsigned long c)
{
    if (c >= 0x10000UL) {
        put(t, 0xf0 | (int)(c >> 18)); put(t, 0x80 | (int)((c >> 12) & 0x3f));
        put(t, 0x80 | (int)((c >> 6) & 0x3f)); put(t, 0x80 | (int)(c & 0x3f));
    } else if (c >= 0x800UL) {
        put(t, 0xe0 | (int)(c >> 12)); put(t, 0x80 | (int)((c >> 6) & 0x3f)); put(t, 0x80 | (int)(c & 0x3f));
    } else if (c >= 0x80UL) {
        put(t, 0xc0 | (int)(c >> 6)); put(t, 0x80 | (int)(c & 0x3f));
    } else
        put(t, (int)c);
}

static unsigned long code_point(void)
{
    switch (below(10)) {
    case 0: case 1: return below(0x80);
    case 2: case 3: return 0x80 + below(0x800 - 0x80);
    case 4: case 5: return 0x800 + below(0x10000 - 0x800);          /* includes the surrogates: errors */
    case 6: case 7: return 0x10000 + below(0x110000 - 0x10000);
    case 8: {
        static const unsigned long edges[] = {0x7f, 0x80, 0x7ff, 0x800, 0xd7ff, 0xd800, 0xdbff, 0xdc00, 0xdfff, 0xe000,
                                              0xfffd, 0xffff, 0x10000, 0x10ffff, 0x110000, 0x1fffff, 0};
        return edges[below(sizeof edges / sizeof *edges)];
    }
    default: return below(0x200000);                                 /* up to 21 bits: past 0x10ffff, errors */
    }
}

static int any_byte(void)
{
    static const unsigned char special[] = {0x00, 0x7f, 0x80, 0xbf, 0xc0, 0xc1, 0xc2, 0xdf, 0xe0, 0xed, 0xef, 0xf0, 0xf4,
                                            0xf5, 0xf7, 0xf8, 0xfb, 0xfc, 0xfe, 0xff, 0xa0, 0x9f, 0x8f, 0x90};
    return below(3) ? (int)below(256) : special[below(sizeof special)];
}

/* A run of characters, some of them faulty, cut at the manifest's bound. */
static void run(text *t)
{
    size_t chars = below(below(3) ? 8 : 24);
    t->length = 0;
    while (chars-- && t->length < t->most) {
        size_t before = t->length;
        encode(t, code_point());
        if (below(6) == 0 && t->length > before) {
            size_t at = before + below(t->length - before);
            switch (below(4)) {
            case 0: t->bytes[at] = (unsigned char)any_byte(); break;                   /* a byte changed */
            case 1: memmove(t->bytes + at, t->bytes + at + 1, t->length - at - 1); t->length--; break;   /* dropped */
            case 2: put(t, 0x80 | (int)below(64)); break;                              /* a stray continuation byte */
            default: t->length = at; break;                                            /* cut inside the character */
            }
        }
    }
    if (below(12) == 0) t->length = below(t->length + 1);                              /* cut anywhere */
}

static void noise(text *t)
{
    size_t n = below(t->most + 1);
    t->length = 0;
    while (n--) put(t, any_byte());
}

/* « decode »: a first byte of any value, then up to seven bytes, the first three of which are the ones that count. */
static void first(text *t)
{
    size_t n = 1 + below(t->most);
    t->length = 0;
    put(t, (int)below(256));
    while (--n) put(t, below(4) ? (below(2) ? 0x80 + (int)below(64) : any_byte()) : (int)below(256));
}

static void out_case(FILE *f, const unsigned char *bytes, size_t n)
{
    fputc((int)(n & 255), f); fputc((int)((n >> 8) & 255), f); fputc((int)((n >> 16) & 255), f); fputc((int)((n >> 24) & 255), f);
    fwrite(bytes, 1, n, f);
}

#define S(...) { (const unsigned char[]){__VA_ARGS__}, sizeof((const unsigned char[]){__VA_ARGS__}) }
typedef struct { const unsigned char *bytes; size_t length; } fixed_case;

static const fixed_case fixed[] = {
    S(0x00), S(0x61), S(0x7f), S(0xc2, 0x80), S(0xdf, 0xbf), S(0xe0, 0xa0, 0x80), S(0xed, 0x9f, 0xbf),
    S(0xee, 0x80, 0x80), S(0xef, 0xbf, 0xbf), S(0xf0, 0x90, 0x80, 0x80), S(0xf4, 0x8f, 0xbf, 0xbf),
    S(0xf4, 0x90, 0x80, 0x80),                                              /* 0x110000: out of range */
    S(0xf7, 0xbf, 0xbf, 0xbf),                                              /* 0x1fffff */
    S(0xed, 0xa0, 0x80), S(0xed, 0xbf, 0xbf),                              /* the surrogates' edges */
    S(0xc0, 0x80), S(0xc0, 0xaf), S(0xc1, 0xbf),                          /* overlong, two bytes */
    S(0xe0, 0x80, 0x80), S(0xe0, 0x80, 0xaf), S(0xe0, 0x9f, 0xbf),        /* overlong, three bytes */
    S(0xf0, 0x80, 0x80, 0x80), S(0xf0, 0x8f, 0xbf, 0xbf),                  /* overlong, four bytes */
    S(0x80), S(0xbf), S(0x80, 0x80), S(0xbf, 0x61),                         /* a lone continuation byte */
    S(0xc3), S(0xe2, 0x82), S(0xf0, 0x9f, 0x98), S(0xe2), S(0xf0), S(0xf0, 0x9f),   /* cut short */
    S(0xc3, 0x28), S(0xe2, 0x28, 0xa1), S(0xe2, 0x82, 0x28), S(0xf0, 0x28, 0x8c, 0xbc), S(0xf0, 0x9f, 0x28, 0xbc),
    S(0xf5, 0x80, 0x80, 0x80), S(0xf8, 0x88, 0x80, 0x80, 0x80), S(0xfc, 0x84, 0x80, 0x80, 0x80, 0x80),
    S(0xfe), S(0xff), S(0xfe, 0xff), S(0xc2, 0x00), S(0xe2, 0x82, 0x00), S(0x61, 0x00, 0x62),
    S(0x68, 0xc3, 0xa9, 0x6c, 0x6c, 0x6f, 0x20, 0xe4, 0xb8, 0x96, 0xe7, 0x95, 0x8c, 0x21, 0xf0, 0x9f, 0x98, 0x80),
    S(0xef, 0xbb, 0xbf, 0x61)                                              /* a byte order mark */
};

int main(int argc, char **argv)
{
    char seed[256];
    unsigned long long h0 = 1469598103934665603ULL, h1 = 1099511628211ULL;
    unsigned long count, i, written = 0;
    const size_t nfixed = sizeof fixed / sizeof *fixed;
    size_t k;
    FILE *out;
    const char *unit;
    int is_decode;
    static text t;
    if (argc < 3 || argc > 4)
        return 2;
    unit = argv[1];
    is_decode = !strcmp(unit, "decode");
    if (!is_decode && strcmp(unit, "validate") && strcmp(unit, "decode_all"))
        return 2;
    count = strtoul(argv[2], NULL, 10);
    if (!fgets(seed, sizeof seed, stdin))
        return 2;
    for (k = 0; seed[k] && seed[k] != '\n'; k++) {
        h0 = (h0 ^ (unsigned char)seed[k]) * 1099511628211ULL;
        h1 = (h1 + (unsigned char)seed[k] + 0x9e3779b97f4a7c15ULL) * 6364136223846793005ULL;
    }
    state[0] = h0 | 1; state[1] = h1 ^ 0x2545f4914f6cdd1dULL;
    for (k = 0; k < 20; k++) next();
    out = fopen(argc > 3 ? argv[3] : "/cases/cases", "wb");
    if (!out)
        return 3;
    t.most = is_decode ? 8 : LONGEST;
    /* « decode » refuses the empty input; the others answer it (a loop that does not run): always drawn */
    out_case(out, t.bytes, 0); written++;
    for (k = 0; k < nfixed && written < count; k++) {
        size_t n = fixed[k].length > t.most ? t.most : fixed[k].length;
        out_case(out, fixed[k].bytes, n); written++;
    }
    for (i = written; i < count; i++) {
        if (is_decode)
            first(&t);
        else if (below(8) == 0)
            noise(&t);
        else
            run(&t);
        out_case(out, t.bytes, t.length);
    }
    return fclose(out) == 0 ? 0 : 3;
}
