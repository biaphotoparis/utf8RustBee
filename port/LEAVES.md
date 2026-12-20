# The units of the port

The reference is branchless-utf8's `utf8.h` (`reference/utf8.h`, unchanged; public domain, `reference/UNLICENSE`). It
holds one function, `utf8_decode`: read it, it is the specification, quirks included. A unit is one file,
`port/src/<unit>.rs`, with one public function:

```rust
pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()>
```

It answers exactly as the reference does on every input the judge draws: the same bytes, or `Err(())` where the
reference refuses. Nothing else is measured.

What a unit may hold: `std` and what it allocates (`String`, `Vec`…), safe Rust only, rustc 1.75, edition 2021,
no other crate. It may not hold these words: `static unsafe extern macro_rules include include_str include_bytes env
option_env concat_idents asm global_asm mod fs io net process thread ffi os path libc OnceLock OnceCell LazyLock
thread_local lazy_static abort exit`, nor an attribute (`#[`, `#!`) except `#[derive(...)]` or `#[inline]` alone on a
line. Nothing is kept from one call to the next: each answer depends on its input alone.

## How the original is called

The original reads four bytes at each step, whatever the length of the character, and asks for three bytes of zero
padding after the data. The reference's driver gives it each input in a block of exactly the input's length plus
three zero bytes. So a unit reads a byte past the end of its input as **zero**, up to three of them: a character cut
short by the end of the input is decoded as if zero bytes followed it, and that is an error.

Every integer below is four bytes, low byte first. `e` is the original's error word (a non-zero value when the
character is wrong; the exact value matters, it is part of the answer): read `utf8_decode`, in particular how it
combines the three tests (non-canonical, surrogate half, out of range) with the check of the tail bytes, and how
the result is shifted by the length.

## `validate`
The input is any bytes (up to 64). The answer is one byte: 1 when no step of the README's loop reports an error
(`p = utf8_decode(p, &c, &e)` while `p < end`, the errors `e` combined with `|`), else 0. The empty input answers 1.

## `decode`
The input is any bytes, one at least (up to 8); the empty input is refused (`Err(())`). The answer is twelve bytes:
the code point `c` the original decodes from the start of the input, then `e`, then the number of bytes the
original's returned pointer has moved (`next - buf`), each four bytes. The bytes after the first character do not
count, but the ones the original reads do (`s[1]`, `s[2]`, `s[3]`, a zero byte when they lie past the input's end).

## `decode_all`
The input is any bytes (up to 64). The answer is the README's loop over the whole input: first the combined errors
(`e` values combined with `|`, four bytes), then each code point `c` the loop decoded, in order, four bytes each,
whatever its error. The loop stops when its pointer reaches or passes the end of the input; an erroneous character
still moves the pointer by the amount the original gives. The empty input answers four zero bytes.
