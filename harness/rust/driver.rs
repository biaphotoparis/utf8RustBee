//! The driver of ONE unit of the port: « driver [cases [answers]] » reads a file of cases (/cases/cases) and writes a
//! file of answers (/answers/answers), one answer per case (the judge's framing, the same as the reference's
//! driver). It is the project's own, never a candidate's. Each case is given to the unit in a block of its own, of
//! exactly its length; a panic ends the process at once (the build says `-C panic=abort`), and the answer's
//! length is held to what the reference's driver gives itself room for.
use std::io::Write;

extern crate port;

fn drive(cases_path: &str, answers_path: &str) -> Result<(), i32> {
    let cases = std::fs::read(cases_path).map_err(|_| 3)?;
    let mut output = std::io::BufWriter::new(std::fs::File::create(answers_path).map_err(|_| 3)?);
    let (mut at, mut index) = (0usize, 0u32);
    while at + 4 <= cases.len() {
        let length = u32::from_le_bytes([cases[at], cases[at + 1], cases[at + 2], cases[at + 3]]) as usize;
        at += 4;
        if length > cases.len() - at {
            return Err(3);
        }
        let given: Vec<u8> = cases[at..at + length].to_vec();
        let room = 80 * length + 4096;
        let mut head = [0u8; 9];
        head[..4].copy_from_slice(&index.to_le_bytes());
        match port::ANSWER(&given) {
            Ok(answer) => {
                if answer.len() > room {
                    return Err(4);
                }
                head[5..].copy_from_slice(&(answer.len() as u32).to_le_bytes());
                output.write_all(&head).map_err(|_| 3)?;
                output.write_all(&answer).map_err(|_| 3)?;
            }
            Err(()) => {
                head[4] = 1;
                output.write_all(&head).map_err(|_| 3)?;
            }
        }
        index += 1;
        at += length;
    }
    if at != cases.len() {
        return Err(3);
    }
    output.flush().map_err(|_| 3)
}

fn main() {
    let arguments: Vec<String> = std::env::args().collect();
    let cases = arguments.get(1).map(String::as_str).unwrap_or("/cases/cases");
    let answers = arguments.get(2).map(String::as_str).unwrap_or("/answers/answers");
    if let Err(code) = drive(cases, answers) {
        std::process::exit(code);
    }
}
