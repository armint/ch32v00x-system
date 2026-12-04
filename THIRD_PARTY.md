# Third-party files

ch32v00x-system uses the MIT license (see [LICENSE](LICENSE)). The MIT license
applies to the files that Armin van der Togt wrote. It does not apply to the
files in this list. Each of these files keeps its own copyright. A file has a
license only if the file or this list states one.

## WCH device files

Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd. (WCH).
The files come from the WCH example packages (EVT) in the
[openwch](https://github.com/openwch) repositories.

The openwch repositories have no `LICENSE` file. Only one file in this list
states a license. It is `src/families/ch32v00x/system_ch32v00X.c`, which has
`SPDX-License-Identifier: Apache-2.0` in its header. The MIT license of this
repository does not apply to it.

The other files in this list have the WCH copyright notice and the WCH
"Attention" notice in their headers. The "Attention" notice says that the
software, modified or not, is for microcontrollers made by WCH. WCH states
no license for these files. They are not covered by the MIT license of this
repository. Ask WCH for the terms before you use them in another way.

Each file has a `Modified:` line in its header. The line records the changes
to the file. Apache License 2.0, section 4(b), requires it for
`system_ch32v00X.c`. The other files have it for the same purpose. All files
were reformatted with clang-format. The files marked "adapted" have more
changes. The list of changes comes from the Git history.

| File | Change |
|------|--------|
| `src/core_riscv.h` | Adapted. `__WFI` is one `wfi` instruction. `cpuInit` moved into this header. Tick and delay API renamed. Comments changed. |
| `src/core_riscv.c` | Reformatted only. |
| `src/families/ch32v00x/ch32v00X.h` | Adapted. Added the unique ID (UID) address macro for `hw::Uid`. |
| `src/families/ch32v00x/ch32v003/ch32v00x.h` | Adapted. Added the UID address macro for `hw::Uid`. |
| `src/families/ch32v00x/system_ch32v00X.c` | Adapted. Device macro guard, `wch_device.h` include, and the 48 MHz clock call changed. |
| `src/families/ch32v20x/ch32v20x.h` | Adapted. Added the UID address macro, `SYSTICK_64BIT`, `FLASH_STATR_WRBSY` and `RCC_SPI2EN`. |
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

The file headers hold the license notice of each file.

## Files without a license statement

The files in `svd/vendor/` come from WCH (MounRiver Studio V182). The files in
`svd/fixed/` are changed copies of them. These files have no license header.
The MIT license of this repository does not apply to them.
