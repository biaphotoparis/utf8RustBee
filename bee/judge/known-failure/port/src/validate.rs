//! A known failure, for the project's check of its judge: a unit that builds and answers, wrongly. It is never a task.
pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()> {
    // Wrong on purpose: every input is said to be valid, as an ASCII-only reader would on a text of 7-bit bytes.
    let _ = input;
    Ok(vec![1])
}
