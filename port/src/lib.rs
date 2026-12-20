//! The port: the original's UTF-8 decoder (branchless-utf8's `utf8.h`) rewritten in Rust, one module for each unit.
//!
//! This file is the project's own (a candidate cannot change it). A unit is one file, `src/<unit>.rs`, and one
//! function, `answer`: the bytes it is given, and the bytes it answers, or `Err(())`, a refusal. What each unit
//! answers is said in `port/LEAVES.md`. A unit may use `std` and what it allocates (`String`, `Vec`), and no
//! `unsafe`; a few words are kept for the project's driver (bee/reference/build-unit says which).
//!
//! One unit is built at a time (`--cfg unit="<unit>"`, bee/reference/build-unit): a unit's binary holds that unit
//! and nothing of the others.
#![forbid(unsafe_code)]

/// What every unit is: bytes in, bytes out or a refusal.
pub type Unit = fn(&[u8]) -> Result<Vec<u8>, ()>;

#[cfg(unit = "validate")]
pub mod validate;
#[cfg(unit = "validate")]
pub const ANSWER: Unit = validate::answer;

#[cfg(unit = "decode")]
pub mod decode;
#[cfg(unit = "decode")]
pub const ANSWER: Unit = decode::answer;

#[cfg(unit = "decode_all")]
pub mod decode_all;
#[cfg(unit = "decode_all")]
pub const ANSWER: Unit = decode_all::answer;
