# External (Tape) Merge Sort Simulator

## 1. Project Overview

This C11 project simulates external sorting using files and sequential streams. It continues the first-round external merge sort implementation.

- **Classical K-way Merge** creates sorted runs in memory and merges up to K runs using a min-heap.
- **Polyphase Merge** currently merges two runs at a time using three simulated tapes. It distributes runs using consecutive Fibonacci numbers, adds dummy runs when needed, and rotates tape roles.
- **Benchmarking** compares both algorithms on the same input with K = 2, recording logical I/O bytes, elapsed time, CPU time, and run or phase counts.

The I/O counters describe bytes processed by the program. They do not measure physical disk transfers. The configurable block size controls C stream buffering through `setvbuf()`.

## 2. Project Structure

```text
src/
  kway_sort.c / .h        Classical K-way implementation
  polyphase_sort.c / .h   Polyphase scheduling and merging
  polyphase_tape.c / .h   Run boundaries on tapes
  tape.c / .h             Stream buffering and logical I/O counters
  benchmark.c / .h        Timing, verification, and CSV output
  stress_test_week4.c     K-way test and command-line driver
tests/
  test_tape_buffer.c
  test_polyphase.c
  test_kway_passes.c
tools/
  run_benchmark.c         Comparative benchmark driver
  generate_dataset.c      Repeatable integer data generator
Week1/Weekly_Report.md
Week2/Weekly_Report.md
Week3/Weekly_Report.md
Week4/Weekly_Report.md
evidence/week-1/
evidence/week-2/
evidence/week-3/
evidence/week-4/
```

## 3. Weekly Reports

| Week | Content |
|---|---|
| [Week 1](Week1/Weekly_Report.md) | Problem analysis, hand trace, and plan |
| [Week 2](Week2/Weekly_Report.md) | Tape I/O, K-way checks, and run boundaries |
| [Week 3](Week3/Weekly_Report.md) | Polyphase, benchmark results, and comparison with Knuth |
| [Week 4](Week4/Weekly_Report.md) | Block I/O, repeated measurements, and final evaluation |

## 4. Build and Test

Run the following commands from the repository root in PowerShell with MSYS2 UCRT64 GCC installed.

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;' + $env:Path
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\src\stress_test_week4.c .\src\kway_sort.c .\src\tape.c -o .\external_sort_ucrt.exe
if ($LASTEXITCODE -eq 0) { .\external_sort_ucrt.exe --test }
```

Build and run the Polyphase tests.

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tests\test_polyphase.c .\src\polyphase_sort.c .\src\polyphase_tape.c .\src\tape.c -o .\test_polyphase.exe
if ($LASTEXITCODE -eq 0) { .\test_polyphase.exe }
```

Some tests deliberately supply invalid input and print error messages. Check the PASS/FAIL summary.

To sort a text file of whitespace-separated integers with K-way, pass the input, output, memory capacity in integers, and K.

```powershell
.\external_sort_ucrt.exe .\input.txt .\sorted.txt 10000 2
```

## 5. Benchmark

Build the comparative benchmark.

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\run_benchmark.c .\src\benchmark.c .\src\kway_sort.c .\src\polyphase_sort.c .\src\polyphase_tape.c .\src\tape.c -o .\benchmark.exe
```

Build the generator, then create a local data directory and a small input.

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\generate_dataset.c -o .\generate_dataset.exe
New-Item -ItemType Directory -Force .\data | Out-Null
.\generate_dataset.exe .\data\input_small.txt 1000000
```

The generator refuses to overwrite an existing file. Use a new path or reuse an existing input.

Run both algorithms with the same input, memory capacity M, and stream buffer size in bytes. The benchmark fixes K = 2. Choose distinct input, output, and CSV paths.

```powershell
.\benchmark.exe .\data\input_small.txt .\data\bench_kway_small.txt .\data\bench_poly_small.txt 10000 4096 .\evidence\week-3\benchmark-small-new.csv
```

CSV rows are appended on each run. The benchmark verifies output order, record count, and a sum/XOR digest. The digest is a lightweight check and can miss some changes to the multiset.

### 1 GB input

Check free disk space, including the system temporary directory, before generating or sorting large files. Large runs may take several minutes or longer. Keep generated data and sorted outputs outside Git.

```powershell
Get-PSDrive C,D
[System.IO.Path]::GetTempPath()
.\generate_dataset.exe .\data\input_1gb.txt 1000000000
.\benchmark.exe .\data\input_1gb.txt .\data\bench_kway_new.txt .\data\bench_poly_new.txt 1000000 65536 .\evidence\week-3\benchmark-1gb-new.csv
```

Skip generation if the input already exists. Use fresh output paths to preserve earlier results.

### Trace Polyphase phases

Set the environment variable to print the number of values merged in each phase.

```powershell
$env:POLYPHASE_TRACE = '1'
.\benchmark.exe .\data\fibonacci-21-runs.txt .\data\trace_kway_new.txt .\data\trace_poly_new.txt 2 4096 .\evidence\week-3\benchmark-trace-new.csv
Remove-Item Env:POLYPHASE_TRACE
```

For the 21-run example, create the input with `42..1 | Set-Content .\data\fibonacci-21-runs.txt -Encoding ascii` if it does not already exist.

### Week 4 block I/O test

Build and run the stream block-counting test from the repository root.

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tests\test_tape_block_io.c .\src\tape.c -o .\test_tape_block_io.exe
if ($LASTEXITCODE -eq 0) { .\test_tape_block_io.exe }
```

Block counts are logical stream accesses. They do not measure physical disk transfers.

## 6. Evidence

Week 3 CSV files and logs are in [evidence/week-3](evidence/week-3/). Week 4 CSV files, logs, and screenshots are in [evidence/week-4](evidence/week-4/). The report distinguishes K-way merge passes from Polyphase phases and explains the limits of the I/O measurements.

## 7. Team Members

| Name | Student ID |
|---|---|
| Trịnh Chí Bảo | 25110009 |
| Lê Thanh Liêm | 25110035 |

## 8. References

- [Team repository](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator)
- [Round 1 source repository](https://github.com/Dango-cpu/External-Tape-Merge-Sort-Simulator)
- Donald E. Knuth, *The Art of Computer Programming*, Volume 3, Section 5.4, External Sorting.
