# MMI 3G+ compared with the 3G High

How much of the 3G High firmware (3GH, HNav_EU_K0257_6_D1, MU9308) is in the 3G+ firmware (3GP), and what that means
for a port. 3GP here is HN+R_EU_AU_K0942_4 (8R0906961FB), main unit MU9411, hardware 41. It is not the
HN+_EU_AU3G_K0942_3 of the README, which was not compared.

In short: the same platform with mostly different application code. About 42% of 3GH's native code is in 3GP, where it
makes up about 31%. The 3G Basic, measured the same way, has 92% of 3GH's.

## Platform

| | 3GH (MU9308) | 3GP (MU9411) |
|---|---|---|
| Processor | SH7785 | SH7785 (same `pci-sh7785`) |
| Graphics | NV18, PCI 10DE:0187, 800x480 | the same, with single and dual display configs |
| FPGA | PCI 10EE:9308 | PCI 10EE:9411, other interrupts, added `WlanEnable`, `GsmUmtsSel`, `AudioCtrl` |
| Kernel (ifs-root `procnto-instr`) | | identical code |
| Java VM (J9 2.3) | | mostly identical; `libj9prt23` and `libjclfoun10_23` differ |
| Network stack | `io-net`, `npm-tcpip-v4` | `io-pkt-v4-hc`, with `pf`, `pppd`, `dhcpd` and a WLAN driver (`devnp-mv8688uap`) |
| Layer manager | `layermanager` | `layermanagerV2` |
| MOST network driver | `devn-mlb.so` | `devnp-mlb.so` |

## Native code

The 317 SH-4 ELF files of 3GP's ifs-root and efs-system, by the share of their code that is in the 3GH file of the same
name:

| In 3GH | Files | Size |
|---|---:|---:|
| practically identical (98.5% or more) | 80 | 6.4 MB |
| 75% or more | 25 | 4.2 MB |
| 30 to 75% | 61 | 19.4 MB |
| under 30% | 36 | 6.7 MB |
| no 3GH file of that name | 115 | 53.3 MB |

The identical ones are mostly QNX tools, J9 and small Harman tools and drivers.

| 3GH component | Its code found in 3GP | In 3GP |
|---|---:|---|
| `MMI3GApplication` | 32% (40% with offsets and immediates masked) | split into `MMI3GApplication`, `MMI3GMedia`, `MMI3GMisc`, `MMI3GNavigation`, `MMI3GTelephone` and `NavCore`; 64% of its strings remain |
| `mme-becker` | 39% | 2.0 MB to 1.3 MB; Gracenote is in `gracenote_srvr` |
| `io-media-nvidia` | 39% | `iom.cfg` configures an `a2dp_player` module |
| `PSSBSSProcess` | 24% at most in one library | a 42 KB launcher and service libraries in `efs-system/pss/pssbss/usr/lib` |
| `SSSProcess` | 11% at most in one library | a 49 KB launcher and service libraries in `usr/lib` |
| `libscp_core.so` | 22% at most in one library | nearest is `libgcf_core.so` |
| `libtools.so` | 73% | `libtools_common.so` |
| `libhybrid.so` | 11% | 308 KB to 1.1 MB |
| `libsse.so` | 39% | |

## Java (`lsd.jxe`)

3GH has 3,980 classes, 3GP 6,038; 2,851 names are in both.

| Package | 3GH methods | Same class, name, signature and code in 3GP |
|---|---:|---:|
| `java`, `com/ibm` | 7,537 | 100% |
| `org/dsi` | 3,620 | 91% |
| `com/harmanbecker` | 4,803 | 88% |
| `de/audi/atip` | 3,739 | 55% |
| `de/audi/tghu` | 29,535 | 18% |

Part of the low `de/audi` share is 3GP's obfuscated class files (`JAVA-BYTE-MATCH.md`).

## For a port

Conclusions from the comparison; nothing was run on a 3G+.

- The address map that retargets `MMI3GApplication` to the 3G Basic (`SOURCE.md`) does not carry over: the HMI, Bluetooth and
  media binaries are different builds.
- Candidates to carry over with adaptation: standalone programs (`aad`, `adblink`) and Java that uses only the DSI
  interfaces.
- To redo: HMI hooks, display layers, audio routing and update packaging.
- The 3G+ already has Bluetooth audio and video file playback, which leaves Android Auto as the main feature.
- First step: check USB, video output and audio for `aad` on 3GP.

## Method

- Files pair by path, then by name. Code is compared as the share of 8-instruction windows of the executable segments found
  in the other file, with words that point into the image and `bra`/`bsr` targets masked.
- Recompiled code with other registers or structure offsets counts as different, so shares can be too low. Unrelated
  binaries share up to about 10% with `MMI3GApplication`, so small shares mean little.
- The 42% and 31% are over the distinct windows of all ELF files in ifs-root and efs-system.
- `NvDspCodecs.elf` is left out of the tables: the comparison does not fit its code.
- Java method bodies are compared without constant pool operands.
