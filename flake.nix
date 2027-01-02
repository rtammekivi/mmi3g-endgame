{
  description = "MMI 3G High: rebuilding firmware components, toward an upgraded OS";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  inputs.openqnx = {
    url = "github:vocho/openqnx/cc95df3543a1c481d4f8ad387e29f0d1ff0c87fe";
    flake = false;
  };

  outputs = { self, nixpkgs, openqnx }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      packages = nixpkgs.lib.genAttrs [ "x86_64-linux" ]
        (system: import ./nix/toolchains.nix { pkgs = nixpkgs.legacyPackages.${system}; inherit openqnx; }
          // { qemu-mmi3g = import ./emu/qemu.nix { pkgs = nixpkgs.legacyPackages.${system}; };
               emu-panel = import ./emu/panel.nix { pkgs = nixpkgs.legacyPackages.${system}; };
               emu-iphone = import ./emu/iphone.nix { pkgs = nixpkgs.legacyPackages.${system}; }; });

      devShells = forAllSystems (pkgs:
        let
          tc = self.packages.${pkgs.stdenv.hostPlatform.system} or null;
          toolchainEnv = nixpkgs.lib.optionalAttrs (tc != null) {
            BINUTILS_2_13_2_1 = tc.binutils-2_13_2_1;
            BINUTILS_2_15 = tc.binutils-2_15;
            BINUTILS_2_16_1 = tc.binutils-2_16_1;
            BINUTILS_2_17 = tc.binutils-2_17;
            BINUTILS_TIC6X = tc.binutils-tic6x;
            GCC_2_95_3 = tc.gcc-2_95_3;
            GCC_2_95_3_QNX_NTO = tc.gcc-2_95_3-qnx-nto;
            GCC_2_95_QNX_SRC = tc.gcc-2_95-qnx-src;
            GCC_3_3_QNX = tc.gcc-3_3_qnx;
            GCC_3_3_QNX_SRC = tc.gcc-3_3-qnx-src;
            GCC_3_4_4 = tc.gcc-3_4_4;
            GCC_3_4_4_SJLJ = tc.gcc-3_4_4-sjlj;
            GCC_3_4_4_SRC = tc.gcc-3_4_4-src;
            GCC_TIC6X = tc.gcc-tic6x;
            TI_CGT_C6000 = builtins.unsafeDiscardStringContext "${tc.ti-cgt-c6000.src} ${tc.ti-cgt-c6000}";
            TI_CGT_C6000_4_32 = builtins.unsafeDiscardStringContext "${tc.ti-cgt-c6000-4-32.src} ${tc.ti-cgt-c6000-4-32}";
            QNX_INCLUDE = "${tc.qnx-target}/usr/include";
            QNX_SLOG = tc.qnx-slog;
            OPENQNX = openqnx;
            QNX_HWI = tc.qnx-hwi;
            SUN_JDK_1_4_2 = tc.sun-jdk-1_4_2;
            SUN_JDK_1_5_0 = tc.sun-jdk-1_5_0;
            ANT_1_6_5_SRC = tc.ant-1_6_5-src;
            COMMONS_CODEC_1_3_SRC = tc.commons-codec-1_3-src;
          };
        in
        {
          default = pkgs.mkShell (toolchainEnv // {
            hardeningDisable = [ "all" ];
            shellHook = ''
              if [ -n "''${QNX_INCLUDE:-}" ]; then
                mkdir -p .cache && ln -sfn "''${QNX_INCLUDE%/usr/include}" .cache/qnx-target
              fi
            '';
            packages = with pkgs; [
              pkgsCross.sh4.buildPackages.binutilsNoLibc
              patch
              gcc
              gnumake
              ninja
              gnutar
              curl
              (python3.withPackages (p: [ p.python-lzo p.pefile p.unicorn p.pillow p.numpy p.fonttools ]))
              mksh
              jdk8
              cfr
              procyon
              zip
              unzip
              libarchive
              cdrkit
              git
            ] ++ nixpkgs.lib.optionals (tc != null) [ tc.mkxfs tc.binutils-tic6x tc.gcc-tic6x ];
          });
        });
    };
}
