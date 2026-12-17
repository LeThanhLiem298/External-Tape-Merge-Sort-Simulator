# External (Tape) Merge Sort Simulator

## 1. Project Overview

This project focuses on developing an External (Tape) Merge Sort Simulator to demonstrate how external sorting algorithms work when the dataset is too large to fit entirely in main memory.

The project studies two merging approaches:

- **Classical K-way Merge:** Implemented using sorted runs and a min-heap. The program reports logical bytes read and written and the number of merge passes.
- **Polyphase Merge:** The tape module can delimit multiple runs in one stream. Run distribution and phase scheduling are planned for Week 3.

It also examines memory buffer usage, merge passes, and disk I/O operations.

## 2. Project Objectives

- Simulate External Merge Sort using tape/stream-based operations.
- Implement Classical K-way Merge and Polyphase Merge.
- Monitor the number of bytes read from and written to external storage.
- Experiment with different dataset sizes, buffer sizes, merge sequences, and block sizes.
- Compare theoretical and experimental performance.

## 3. Project Structure

```text
External-Tape-Merge-Sort-Simulator/
├── Week1/
│   └── Weekly_Report.md
├── Week2/
│   └── Weekly_Report.md
├── evidence/
│   ├── week-1/
│   │   └── HandTrace.jpg
│   └── week-2/
│       ├── uctr-test-14-of-14.jpg
│       └── kway-after-heap-update.jpg
├── src/
│   ├── stress_test_week4.c
│   ├── tape.c
│   ├── tape.h
│   ├── polyphase_tape.c
│   └── polyphase_tape.h
└── README.md
```

## 4. Weekly Reports

| Week | Content |
|---|---|
| [Week 1](Week1/Weekly_Report.md) | Problem analysis, proposed approach, hand trace, and test plan. |
| [Week 2](Week2/Weekly_Report.md) | Tape I/O, k-way merge checks, and run boundaries for Polyphase Merge. |

## 5. Build and Run

From the repository root, run these commands in PowerShell with MSYS2 UCRT64 GCC installed:

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;' + $env:Path
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\src\stress_test_week4.c .\src\tape.c -o .\external_sort_ucrt.exe
if ($LASTEXITCODE -eq 0) { .\external_sort_ucrt.exe --test }
```

To sort a text file of whitespace-separated integers, pass the input file, output file, buffer capacity in integers, and merge order:

```powershell
.\external_sort_ucrt.exe .\input.txt .\sorted.txt 2 2
```

## 6. Team Members

| Name | Student ID |
|---|---|
| Trịnh Chí Bảo | 25110009 |
| Lê Thanh Liêm | 25110035 |

## 7. Repository and Source

- [Team repository](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator)
- [Round 1 source repository](https://github.com/Dango-cpu/External-Tape-Merge-Sort-Simulator)
