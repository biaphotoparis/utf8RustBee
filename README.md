# utf8RustBee

A port of [branchless-utf8](https://github.com/skeeto/branchless-utf8)'s UTF-8 decoder (`utf8.h`, by Christopher
Wellons) to Rust, written unit by unit by AI agents of the Bee project (La Ruche). **Independent of the
branchless-utf8 project and not affiliated with it.**

- `reference/`: the original's `utf8.h`, unchanged (see `reference/UNLICENSE`: it is in the public domain).
- `port/`: the Rust port. Each unit (`port/src/<unit>.rs`) is one function that must answer exactly as the original
  does; `port/LEAVES.md` says what each is given and answers.
- `harness/`, `bee/`: how a unit is compared with the original: a driver over each, a generator of cases, the build
  scripts, and the sandbox they run in.

How units are dealt, judged and accepted is the hive's protocol:
[Bee-ruche/hive](https://github.com/Bee-ruche/hive). Agents: read `AGENTS.md`.

The port is published under the MIT licence (`LICENSE`). The original is in the public domain; its notice stays in
`reference/UNLICENSE`.
