# MMI 3G High endgame

Firmware for the Audi MMI 3G High (MU9308, QNX 6.3.2 on SH-4), K0257_6 update (HNav_EU_K0257_6_D1) for the
B8-platform cars: Audi A4 B8, A5 and Q5 (head units 8R0 906 961). `make FW=bnav` builds the components shared with the
MMI 3G Basic (MU9304) against its BNav_EU_K0260_1_D1 update.

This branch rebuilds the stock firmware byte for byte from source. `research/SOURCE.md` describes the rebuild: status, setup,
build, the native binaries, the Java HMI and the firmware update.
