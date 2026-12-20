const LENGTHS: [usize; 32] = [
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 3, 3, 4, 0,
];
const MASKS: [u32; 5] = [0x00, 0x7f, 0x1f, 0x0f, 0x07];
const MINS: [u32; 5] = [4194304, 0, 128, 2048, 65536];
const SHIFTC: [u32; 5] = [0, 18, 12, 6, 0];
const SHIFTE: [u32; 5] = [0, 6, 4, 2, 0];

pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()> {
    // The original reads four bytes per step and the driver pads three zero bytes.
    let mut buf = input.to_vec();
    buf.extend_from_slice(&[0, 0, 0]);

    let end = input.len();
    let mut p = 0usize;
    let mut errors: u32 = 0;
    while p < end {
        let s0 = buf[p] as u32;
        let s1 = buf[p + 1] as u32;
        let s2 = buf[p + 2] as u32;
        let s3 = buf[p + 3] as u32;
        let len = LENGTHS[(s0 >> 3) as usize];
        let next = p + len + if len == 0 { 1 } else { 0 };

        let mut c = (s0 & MASKS[len]) << 18;
        c |= (s1 & 0x3f) << 12;
        c |= (s2 & 0x3f) << 6;
        c |= s3 & 0x3f;
        c >>= SHIFTC[len];

        let mut e: u32 = ((c < MINS[len]) as u32) << 6;
        e |= (((c >> 11) == 0x1b) as u32) << 7;
        e |= ((c > 0x10FFFF) as u32) << 8;
        e |= (s1 & 0xc0) >> 2;
        e |= (s2 & 0xc0) >> 4;
        e |= s3 >> 6;
        e ^= 0x2a;
        e >>= SHIFTE[len];

        errors |= e;
        p = next;
    }
    Ok(vec![if errors == 0 { 1 } else { 0 }])
}
