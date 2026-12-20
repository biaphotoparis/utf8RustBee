//! The project's blank unit: what stands in a unit's place when the judge tries the project's own build and driver
//! (its control). It builds, and panics if it is ever called. No candidate writes this file.

pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()> {
    let _ = input;
    panic!("the blank unit answers nothing")
}
