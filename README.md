# FreeMiNT GCC ABI comparison

A small, source-based m68k-atari-mint regression suite for comparing GCC 13 and GCC 15.2.0, including calling conventions and integer/floating conversions. Historical data below concern GCC 15.2.0; this package makes no claim that GCC 13 has already been tested. Toolchain, libc and libgcc versions, multilib, CPU, FPU and compiler flags must be recorded with each run.

## Build and run

Use compatible MiNT cross toolchains and SDKs with matching runtime libraries, and an Atari or emulator configured for the chosen CPU. From this directory:

```sh
CC=/path/to/gcc13/bin/m68k-atari-mint-gcc OUT=build/gcc13 ./run-build.sh
CC=/path/to/gcc15/bin/m68k-atari-mint-gcc OUT=build/gcc15 ./run-build.sh
```

Set `FLAGS` for the CPU and matching float ABI, for example `FLAGS='-m68030 -mhard-float -O2'` on a 68030 with an FPU. The test suite requires MiNT-compatible cdecl/fastcall attributes and matching runtimes. Record the floating-point environment and `LDBL_MANT_DIG` when comparing results. The matrix compiles the same code at O0/O1/O2/O3/Os; ABI-001 and ABI-002 check data model and calls in separate translation units. Transfer each PRG to a compatible system, run it, record output and exit status, and compare. `matrix` prints checks/failures per optimization; `trace` prints failed conversions. Do not mix hard/soft or fastcall runtimes inadvertently. For more rigorous caller/callee interoperability, separately compile each ABI-002 unit with each compiler and link in both combinations using compatible runtimes. `tests/probe.c` requires a hardware FPU and is a separate diagnostic.

## Historical evidence and limits

`results/REGRESSION-RESULTS.tsv` preserves the previously recorded GCC 15.2 matrix; its paths identify original lab evidence and are not present here. D02: 104/144 checks before patch 0002 and 144/144 after; D03: 1160/1620 before and 1620/1620 after. Broader hard-float regressions and JIT-specific failures remained. Results came from ARAnyM 1.1.0/2.1.0, JIT on/off; they are not results for GCC 13 or new runs. Original backend revision: `469d819674d33020cdfc3d3f3fb34b59b88b8ee5`.

`patches/0002` changes the backend libcall floating return convention; it is not MiNT-only and needs cross-target review. `0003` is an experimental MiNT/fastcall/FPU libgcc rounding change requiring rebuilt helper objects, not just a replacement compiler. Do not treat either as an upstream-approved production fix. Full historical lab reproduction depended on external SDKs, disk images and launchers that are not included.

## Licensing and provenance

See [LICENSING.md](LICENSING.md). This is a preliminary source release for independent comparison; no newly built binaries are included.
