{ pkgs }:
(pkgs.qemu.override {
  hostCpuTargets = [ "sh4-softmmu" ];
  guestAgentSupport = false;
  enableDocs = false;
  enableTools = false;
  spiceSupport = false;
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
  buildInputs = old.buildInputs ++ [ pkgs.libusb1 ];
  configureFlags = old.configureFlags ++ [ "--enable-libusb" ];
  patches = old.patches ++ [ ./qemu/mmi3g.patch ];
  postPatch = old.postPatch + ''
    cp ${./qemu/hw/sh4}/*.[ch] hw/sh4/
    cp ${./qemu/include/hw/sh4}/*.h include/hw/sh4/
  '';
})
