#ifdef __USAGE
%C MLB network library

Syntax:
  io-net -d mlb [option[,option ...]] ... &

Options:
  mac=XXXXXXXXXXXX   Fixed MAC address for most network device. The default
    or mac=XXXX      is 0x100+NPR, and can change dynamically.
  rxMod              Receiver module of the MLB driver to use
  txMod              Transmitter module of the MLB driver to use
  filter             Filter library which will be used to pre-select data packets in the MLB driver
  delay              Transmission delay between data packets
  verbose            Be verbose.

Examples:
  mount -T io-net -o mac=0110 devn-mlb.so

This io-net device driver module connects to the MLB Low Level driver
to provide network protocols over MOST.
#endif
