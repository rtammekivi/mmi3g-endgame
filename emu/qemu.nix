{ pkgs }:
(pkgs.qemu.override {
  hostCpuTargets = [ "sh4-softmmu" ];
  guestAgentSupport = false;
  enableDocs = false;
  enableTools = false;
  spiceSupport = false;
  usbredirSupport = true;
  smartcardSupport = false;
  libiscsiSupport = false;
  tpmSupport = false;
  brlttySupport = false;
  jackSupport = false;
  pipewireSupport = false;
  fuseSupport = false;
}).overrideAttrs (old: {
  pname = "qemu-mmi3g";
  dontCheckForBrokenSymlinks = true;
  separateDebugInfo = false;
  buildInputs = old.buildInputs ++ [ pkgs.libusb1 pkgs.ffmpeg-headless ];
  hardeningDisable = [ "all" ];
  env = (old.env or { }) // {
    NIX_CFLAGS_COMPILE = "-ftrivial-auto-var-init=uninitialized -fzero-call-used-regs=skip";
  };
  configureFlags = old.configureFlags ++ [ "--enable-libusb" "--disable-stack-protector" ];
  patches = old.patches ++ [ ./qemu/mmi3g.patch ./qemu/fast.patch ];
  postPatch = old.postPatch + ''
    cp ${./qemu/hw/sh4}/*.[ch] hw/sh4/
    mkdir hw/sh4/c64x
    cp ${./qemu/hw/sh4}/c64x/*.[ch] hw/sh4/c64x/
    cp ${./qemu/include/hw/sh4}/*.h include/hw/sh4/
    cat >> hw/sh4/Kconfig <<EOF

    config MMI3G
        bool
        default y
        depends on SH4
        select SH_INTC
        select SH_TIMER
        select PCI
        select SERIAL_MM
        select IDE_MMIO
        select USB_OHCI_PCI
        select USB_EHCI_PCI
        select UNIMP
        select BITBANG_I2C
        select SD
    EOF
    files=$(cd ${./qemu/hw/sh4} && printf "'%s', " *.c c64x/*.c)
    sed -i "/^hw_arch/i sh4_ss.add(when: 'CONFIG_MMI3G', if_true: [files(''${files%, }), dependency('libavcodec'), dependency('libavutil')])" hw/sh4/meson.build
  '';
})
