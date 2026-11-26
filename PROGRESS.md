# Implementation and evaluation log

The server implements visits, flood fill, permanent flags, auto exploration, and
victory/failure accounting. The client uses clue subtraction, component model
counting, and global mine-count weighting. Enumeration has a node limit; incomplete
searches supply heuristic probabilities, never logical certainties.

Local validation: five server regressions pass; all five advanced single maps win.
The supplied 50-game batches score 1.0000, 1.0000, 0.9942, 0.9927, and 0.9775 after
discarding the lowest five games. Each batch takes less than 0.2 seconds locally.
Public basic input files exist, but their advertised expected-output files do not.

## Submissions (shared limit: 17)

| Attempt | Problem | Submission | Result |
| --- | --- | --- | --- |
| 1 | 2876 | 879378 | Compile error: API treated Git URL as literal C++ source |
| 2 | 2876 | 879382 | Accepted, 100/100; all 20 test points passed |
| 3 | 2877 | 879383 | 141378.06 points; exceeds Baseline2 (136481) |

Final usage: 3 of 17 attempts, 14 remaining. No aborted submissions.
The advanced result is labeled `wrong_answer` because some games require guesses;
all 15 groups received scores, with no compilation or resource-limit failures.
The score exceeds the documented threshold for the full advanced performance tier.
Maximum advanced group runtime was 1923 ms and peak memory was 4386816 bytes.
Both submissions used the implementation from commit `a29016f`; the direct-source
submission support was added in `53dd7fd`.

The submission client now supports `--source-file` for these header-only tasks.
Source changes are committed and pushed before submission; remote HEAD is checked
with `git ls-remote`. No repository edits or pushes occur while judging is active.

## Local commands

```sh
g++ -std=c++17 -O2 -Isrc/include src/basic.cpp -o /tmp/mines-basic
python3 tests/basic.py /tmp/mines-basic
g++ -std=c++17 -O2 -Isrc/include tests/batch.cpp -o /tmp/mines-batch
/tmp/mines-batch < /workspace/data/006/advanced/batch5.in
```
