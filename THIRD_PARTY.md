# Third-party files

ch32v00x-system uses the MIT license (see [LICENSE](LICENSE)). The MIT license
applies to the files that Armin van der Togt wrote. It does not apply to the
files in this list. Each of these files keeps its own copyright and license.

## WCH device files (Apache-2.0)

Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd. (WCH).
The files come from the WCH example packages (EVT) in the
[openwch](https://github.com/openwch) repositories.

WCH states `SPDX-License-Identifier: Apache-2.0` in `system_ch32v00X.c` and in
other files of the same packages. The WCH repositories have no `LICENSE` file.
The older versions of the other files in the list have only the WCH copyright
notice and an "Attention" notice. This repository treats all files in the list
as Apache-2.0. It added the `SPDX-License-Identifier: Apache-2.0` line to
their headers. The "Attention" notice of WCH stays in the headers where it
was. It says that the software is for microcontrollers made by WCH.

Apache License 2.0, section 4(b), requires a notice for each changed file.
Each header has a `Modified:` line for this purpose. All files were
reformatted with clang-format. The files marked "adapted" have more changes.
The list of changes comes from the Git history.

| File | Change |
|------|--------|
| `src/core_riscv.h` | Adapted. `__WFI` is one `wfi` instruction. `cpuInit` moved into this header. Tick and delay API renamed. Comments changed. |
| `src/core_riscv.c` | Reformatted only. |
| `src/families/ch32v00x/ch32v00X.h` | Adapted. Added the unique ID (UID) address macro for `hw::Uid`. |
| `src/families/ch32v00x/ch32v003/ch32v00x.h` | Adapted. Added the UID address macro for `hw::Uid`. |
| `src/families/ch32v00x/system_ch32v00X.c` | Adapted. Device macro guard, `wch_device.h` include, and the 48 MHz clock call changed. |
| `src/families/ch32v20x/ch32v20x.h` | Adapted. Added the UID address macro and `SYSTICK_64BIT`. |
| `src/families/ch32v20x/system_ch32v20x.h` | Adapted. `SetSysClockTo*` functions renamed. |
| `src/families/ch32v20x/system_ch32v20x.c` | Adapted. `SetSysClockTo*` functions renamed. The 48 MHz clock call changed. |
| `src/families/ch32v30x/ch32v30x.h` | Adapted. No `ch32v30x_conf.h`. Added `SYSTICK_64BIT`, the UID address macro and register definitions for the drivers. |
| `src/families/ch32v30x/ch32v30x_usb.h` | Reformatted only. |

The header comments of these files sit between `// clang-format off` and
`// clang-format on`. This stops clang-format from reflowing them.

## Other third-party files

| File | Copyright holder | License |
|------|------------------|---------|
| `src/bare-metal/startup.cpp` | Liviu Ionescu (µOS++) | MIT |
| `src/families/*/vectors_*.c` | Liviu Ionescu (µOS++) | MIT |
| `src/initialize-hardware.cpp` | Liviu Ionescu (µOS++) | MIT |
| `src/startup-hooks.h` | Liviu Ionescu (µOS++) | MIT |
| `cmake/ClangFormat.cmake` | Tomas Zeman | Boost Software License 1.0 |
| `svd/CMSIS-SVD.xsd` | Arm Limited | Apache-2.0 |

The file headers hold the full license text of each file.

## Files without a license statement

The files in `svd/vendor/` come from WCH (MounRiver Studio V182). The files in
`svd/fixed/` are changed copies of them. These files have no license header.
The MIT license of this repository does not apply to them.
