# SOP1 L3 · Task 1 · sop-ttpd

Open [task.html](task.html) for the four stages and sample messages.
Edit [sop-ttpd.c](sop-ttpd.c). The starter exits silently until you implement stage 1.

Run `make check` to build and smoke-test `./sop-ttpd 2 10`. It does not grade the solution.
Use `make` to rebuild and `make clean` to remove the executable.

The photos reference a separate header. [ttpd.h](ttpd.h) is a practice replacement.
The title selection, cat list, timings, target and print format are local choices.
The example suggests five failures. The helper accepts an array of 26 ints.
Compare these details with the official header if you receive it.

## Practice runs

- Stage 1 — try `./sop-ttpd 1 1` for repeated letters and `./sop-ttpd 1 50` for a full title.
- Stage 2 — compare `./sop-ttpd 4 100` with `./sop-ttpd 4 1`.
- Stage 3 — run `./sop-ttpd 8 100` several times and watch the cats.
- Stage 4 — try Ctrl+C mid-bracelet, then let another run finish normally.
