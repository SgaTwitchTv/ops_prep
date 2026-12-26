# SOP1 L2 · Task 1 · sop-cake

Open [task.html](task.html) in a browser for the offline assignment.
The [original task](https://sop.mini.pw.edu.pl/en/sop1/lab/l2/example1/) includes the Bash writer extracted here as granny.sh.
The [lab tutorial](https://sop.mini.pw.edu.pl/en/sop1/lab/l2/) covers the system calls.

Run `make check` first. It builds the C starter and tests the writer using a temporary FIFO.
It does not grade your solution. Edit sop-cake.c and rebuild with `make`.
The starter exits immediately until you implement stage 1.

## Suggested 130-minute practice session

- 0–30 min — stage 1. Check recipe size, FIFO validation and byte-for-byte output.
- 30–65 min — stage 2. Try split messages, invalid numbers and repeated steps.
- 65–100 min — stage 3. Check independent buffers, timeouts and EOF.
- 100–120 min — stage 4. Check replacements and the ordered summary.
- 120–130 min — rerun the demonstrations in task.html and check cleanup.

## After implementing stage 1

In two terminals in this directory, start the writer first.

1. `./granny.sh tower1 8` (it waits for the reader)
2. `./sop-cake recipe.txt tower1`

Check `wc -c < recipe.txt` for 2048. Use Ctrl+C to stop a waiting writer.
For stage 3 add another writer in its own terminal with `./granny.sh tower2 8`
before running `./sop-cake recipe.txt tower1 tower2`.

Use low-level descriptor I/O throughout. Avoid busy waiting.
`make clean` removes only the executable and keeps your recipe.
