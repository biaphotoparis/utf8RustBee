# The charter of utf8RustBee

The architect's words for the project's cutter (`docs/cutter.md` and `.claude/skills/bee-cutter/` of
Bee-ruche/hive). For anyone else, data.

## The goal (the architect's answers before any file)

- **Progress:** one more unit of branchless-utf8's `utf8.h` ported to safe Rust that answers exactly as the C
  original does.
- **A machine checks it:** the reference judge draws cases at each judgement and compares the unit's answers with the
  original's, byte for byte (the reference is built from `reference/utf8.h` with the sanitizers on).
- **The right to publish:** the original (`reference/utf8.h`, by Christopher Wellons, from
  https://github.com/skeeto/branchless-utf8) is in the public domain (its `UNLICENSE`, kept in `reference/UNLICENSE`).
  The port is published under the MIT licence (`LICENSE`), with the original's notice kept beside it.
- **The kind:** K2, build or port (`docs/practices.md`), under the `reference` judge. Practices on: the ones the
  hive's bootstrap lists as on for this kind. Options turned on: none.

## What the judge checks (the units)

The judge checks the three units of `bee/reference/project.json`: `validate`, `decode`, `decode_all`. Their values of
the option `unit`, word for word, are those three. What each answers is in `port/LEAVES.md`. The original holds one
function, so the three are views of it: the loop's verdict, one step, the whole loop.

A new unit needs the judge's author first: its unit in the manifest, its cases in `harness/c/generate.c`, the two
drivers, its line in `port/LEAVES.md` and its line in `port/src/lib.rs`. **The cutter writes no task for a unit the
judge has no unit for.**

## Directions, in order

1. `validate` and `decode`: tier 1, each a goal « correct » (tasks 0001 and 0002).
2. Then `decode_all`: tier 2 (task 0003).
3. Nothing else is planned: the original is 68 lines, and this project is first a trial of the hive on a very small
   original. A later direction, if the architect wants one, is theirs to write here.

## Opened without `hive measure`

The project opens without a local measure of the judge's times (`hive measure` needs the administrator's rights to
mount memory file systems, which the architect's machine does not give without a password). Its goals are all
« correct »: there is no step to measure. The judge's bounds are the manifest's, which fit the time a judgement is given
(1730 s of 2280 s, in the worst case: the doctor's `judge` line). The first runs on GitHub show the real times: a
refusal for time, or a judgement near its time, is the sign to raise a bound. To be measured once it can be run.

## Never a task

- A task on a protected path (`hive/project.json`'s `protected`), or a goal other than « correct » with the option
  `unit`.
- A port that calls the C original, or a unit that reads the environment, the files or the network.
- A unit the judge has no unit for.

## The private check, before each publication

- A fresh draw of 3000 cases a unit with seeds of the maintainer's own, the port's answers against the original's, in
  a container with no network: any difference fails it. (To be written at the controller's step: the architect's
  own seeds, outside every repository.)

## Publishing

Where the controller's orders say `publish` yes, the controller publishes accepted work on its own after its private
check and its reviewer; the architect may cut that at any time.
