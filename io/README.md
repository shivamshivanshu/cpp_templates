# Local I/O

- `input.txt` is the input for `just run`. The runner creates an empty file
  if it is missing.
- `output.txt` receives stdout from the run. Debug output stays on stderr.
- `samples/01.in` and `samples/01.out` are an example sample pair. Add a
  matching `.out` for each `.in`, then run `just test`. Sample comparison
  is exact, including whitespace.

These files are local scratch. Override their locations with `INPUT`,
`OUTPUT`, or `SAMPLES`.
