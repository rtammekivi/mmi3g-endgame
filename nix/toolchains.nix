{ pkgs, openqnx }:
let
  lib = pkgs.lib;
  hostCflags = "-O1 -g0 -std=gnu89 -fcommon -fno-strict-aliasing -w -fpermissive -Wno-error=implicit-function-declaration -Wno-error=implicit-int -Wno-error=incompatible-pointer-types -Wno-error=int-conversion";
  patchDir = dir: prefix: map (p: dir + "/${p}")
    (lib.filter (lib.hasPrefix prefix) (builtins.attrNames (builtins.readDir dir)));
  gnu = path: sha256: pkgs.fetchurl { url = "mirror://gnu/${path}"; inherit sha256; };

  binutils = { ver, sha256, target ? "sh-unknown-nto-qnx6.3.0", products ? [ "all-gas" "all-ld" "all-binutils" ] }:
    pkgs.stdenv.mkDerivation {
      pname = "binutils-sh";
      version = ver;
      src = gnu "binutils/binutils-${ver}.tar.bz2" sha256;
      patches = patchDir ../patches/binutils "binutils-${ver}-";
      nativeBuildInputs = [ pkgs.flex pkgs.bison ];
      hardeningDisable = [ "all" ];
      dontConfigure = true;
      buildPhase = ''
        mkdir build && cd build
        CFLAGS="-D__QNXTARGET__ -O2 -std=gnu99 -fcommon -w -Wno-implicit-function-declaration -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-int" \
          ../configure --target=${target} --disable-nls --disable-werror
        make -j$NIX_BUILD_CORES ${lib.concatStringsSep " " products}
      '';
      installPhase = ''
        install -Dm755 gas/as-new $out/gas/as-new
        if [ -e ld/ld-new ]; then install -Dm755 ld/ld-new $out/ld/ld-new; cp -r ld/ldscripts $out/ld/ldscripts; fi
        for f in ar nm-new objcopy objdump readelf size strings strip-new; do
          if [ -e binutils/$f ]; then install -Dm755 binutils/$f $out/binutils/$f; fi
        done
      '';
    };

  gcc = { ver, srcs, patches, host ? "x86_64", triplet ? host, target ? "sh-elf", configureFlags ? "", cxx ? false, configureGcc ? false, preprocessor ? false, extraEnv ? "", postConfigure ? "" }:
    let stdenv = if host == "i686" then pkgs.pkgsi686Linux.stdenv else pkgs.stdenv;
    in stdenv.mkDerivation {
      pname = "gcc-sh";
      version = "${ver}${lib.optionalString (host != "x86_64") "-${host}"}";
      inherit srcs patches;
      nativeBuildInputs = [ pkgs.flex pkgs.bison ];
      unpackPhase = ''
        mkdir src
        for s in $srcs; do
          if [ -d $s ]; then cp -a $s/. src/ && chmod -R u+w src; else tar -xf $s -C src --strip-components=1; fi
        done
        cd src
      '';
      hardeningDisable = [ "all" ];
      dontConfigure = true;
      buildPhase = ''
        mkdir build && cd build
        ${extraEnv}
        CC=cc CFLAGS="${hostCflags}" ../configure --target=${target} --prefix=$out \
          --enable-languages=${if cxx then "c,c++" else "c"} --disable-nls --without-headers --with-newlib \
          --disable-shared --disable-threads --build=${triplet}-pc-linux-gnu --host=${triplet}-pc-linux-gnu${lib.optionalString (configureFlags != "") " ${configureFlags}"}
        make -j$NIX_BUILD_CORES all-libiberty CFLAGS="${hostCflags}"
        ${lib.optionalString configureGcc ''make configure-gcc CFLAGS="${hostCflags}"''}${lib.optionalString (postConfigure != "") "\n        ${postConfigure}"}
        make -C gcc -j$NIX_BUILD_CORES cc1 ${lib.optionalString preprocessor "cpp0"} xgcc CFLAGS="${hostCflags}"
        ${lib.optionalString cxx ''make -C gcc -j$NIX_BUILD_CORES cc1plus g++ CFLAGS="${hostCflags}" OUTPUT_OPTION='-o $@' ''}
      '';
      doCheck = true;
      checkPhase = ''
        printf 'int f(int a, int b) { return a * 3 + b; }\n' > smoke.c
        gcc/xgcc -Bgcc/ -m4 -ml -O2 -S -o smoke.s smoke.c
        grep -q 'mul\|shll\|add' smoke.s
      '';
      installPhase = ''
        mkdir -p $out/gcc
        for f in xgcc cc1 cc1plus cpp0 g++ specs; do
          if [ -e gcc/$f ]; then cp -a gcc/$f $out/gcc/; fi
        done
        if [ -d gcc/include ]; then cp -rL gcc/include $out/gcc/include; fi
        if [ -d ../gcc/ginclude ]; then cp -r ../gcc/ginclude $out/gcc/ginclude; fi
      '';
    };

  gcc295src = gnu "gcc/gcc-2.95.3/gcc-core-2.95.3.tar.gz" "56811ee60990b4660d54c2a66f5e0253a487e330ee53b499d8a565882ff16ef7";
  qnxBranch = ver: srcs: pkgs.runCommand "gcc-${ver}-qnx-branch" { nativeBuildInputs = [ pkgs.patch ]; } ''
    mkdir $out
    for s in ${lib.concatStringsSep " " srcs}; do tar -xf $s -C $out --strip-components=1; done
    cd $out
    patch -s -p1 < ${../patches/gcc/qnx-branch + "/gcc-${ver}.patch"}
    xargs rm -f < ${../patches/gcc/qnx-branch + "/gcc-${ver}.deleted"}
  '';
  gcc335src = [
    (gnu "gcc/gcc-3.3.5/gcc-core-3.3.5.tar.bz2" "3c3647a258b74a6a9a3b4f23a8c16c869d566fc9088a43920a98c63fdacdceeb")
    (gnu "gcc/gcc-3.3.5/gcc-g++-3.3.5.tar.bz2" "6bad5aed393ef086e90ba1b9bc1499eaa12bba344e687bffbda703c6ff56ca69")
  ];
  gcc34src = {
    "3.4.4" = [
      (gnu "gcc/gcc-3.4.4/gcc-core-3.4.4.tar.bz2" "a390ca6123fe71c665f4422e124ced31efbbe98dd08e8f8d171caeba892ab472")
      (gnu "gcc/gcc-3.4.4/gcc-g++-3.4.4.tar.bz2" "82168edea44b36e5f0fa7012733b2bc22b56a6a4c6575844de953cd2ee4a4628")
    ];
    "3.4.6" = [
      (gnu "gcc/gcc-3.4.6/gcc-core-3.4.6.tar.bz2" "3aab171d86e5a6c14cb9de35467a0472a7d5ef1d5b79a1df72ca533f8e82a133")
      (gnu "gcc/gcc-3.4.6/gcc-g++-3.4.6.tar.bz2" "f186937402752d25317adf2832b0b1d316334e158ae380471ab62509e4ea90b1")
    ];
  };
  gcc34 = ver: gcc {
    inherit ver;
    host = "i686";
    srcs = gcc34src.${ver};
    patches = patchDir ../patches/gcc "gcc-${ver}-";
    cxx = true;
    configureGcc = true;
    extraEnv = "export gcc_cv_as_leb128=yes";
  };
  sunJdkJars = { ver, dir, urls, sha256, packs, unpack }:
    pkgs.stdenv.mkDerivation {
      pname = "sun-jdk-jars";
      version = ver;
      src = pkgs.fetchurl { inherit urls sha256; };
      nativeBuildInputs = [ pkgs.unzip ];
      dontUnpack = true;
      dontFixup = true;
      buildPhase = ''
        unzip -q -o $src ${lib.concatMapStringsSep " " (f: "'${dir}/${f}.pack'") packs} '${dir}/lib/unpack' || true
      '';
      installPhase = ''
        for f in ${lib.concatStringsSep " " packs}; do
          mkdir -p $out/$(dirname $f)
          ${unpack} ${dir}/$f.pack $out/$f.jar
        done
      '';
    };
in
rec {
  gcc-2_95-qnx-src = qnxBranch "2.95.3" [
    gcc295src
    (gnu "gcc/gcc-2.95.3/gcc-g++-2.95.3.tar.gz" "f82baf09502b0e908851bb983847c4431c8029493038e4b375c8a98f0ec7e73f")
  ];
  gcc-3_3-qnx-src = qnxBranch "3.3.6" [
    (gnu "gcc/gcc-3.3.6/gcc-core-3.3.6.tar.bz2" "4f9bee8ac57711508d6b8031d5ecfefc16fcf37ec81568b3f8344ef5f4cdfeb6")
    (gnu "gcc/gcc-3.3.6/gcc-g++-3.3.6.tar.bz2" "7ee9fdf2771084c4933bb0a31d2fd9bfe8df746f9f47d76562b7a9e302a29d92")
  ];

  binutils-2_13_2_1 = binutils {
    ver = "2.13.2.1";
    sha256 = "4323db076b0098224ff8fa7d49bdfdb7ac505427eacbe4bca18f1e3b1731e5c4";
    target = "sh-elf";
    products = [ "all-gas" ];
  };
  binutils-2_15 = binutils { ver = "2.15"; sha256 = "7b99deeba79e362b724db923d5b7afd46a4d38e922ada4054eae99b80dc9aa93"; };
  binutils-2_16_1 = binutils { ver = "2.16.1"; sha256 = "d78a6ff982ab2f73721706e7bfd3285ac647804664e7ea4786e66d01f91c56c5"; };
  binutils-2_17 = binutils { ver = "2.17"; sha256 = "b8b6363121a99aaf0309d0a6f63a18c203ddbb34f53683c9a56d568be2b6a549"; };

  tic6x-binutils = pkgs.stdenv.mkDerivation {
    pname = "tic6x-elf-binutils";
    inherit (pkgs.binutils-unwrapped) version src;
    nativeBuildInputs = [ pkgs.texinfo pkgs.bison pkgs.flex pkgs.perl ];
    hardeningDisable = [ "all" ];
    configureFlags = [ "--target=tic6x-elf" "--disable-nls" "--disable-werror" "--disable-gdb" "--disable-gdbserver" "--disable-sim" ];
    enableParallelBuilding = true;
  };
  tic6x-gcc = pkgs.stdenv.mkDerivation {
    pname = "tic6x-elf-gcc";
    inherit (pkgs.gcc13.cc) version src;
    nativeBuildInputs = [ pkgs.texinfo pkgs.bison pkgs.flex pkgs.perl tic6x-binutils ];
    buildInputs = [ pkgs.gmp pkgs.mpfr pkgs.libmpc pkgs.zlib ];
    hardeningDisable = [ "all" ];
    enableParallelBuilding = true;
    preConfigure = "mkdir ../b; cd ../b; configureScript=$NIX_BUILD_TOP/$sourceRoot/configure";
    configureFlags = [
      "--target=tic6x-elf" "--enable-languages=c" "--without-headers" "--disable-nls" "--disable-shared"
      "--disable-threads" "--disable-libssp" "--with-as=${tic6x-binutils}/bin/tic6x-elf-as"
      "--with-ld=${tic6x-binutils}/bin/tic6x-elf-ld"
    ];
    buildFlags = [ "all-gcc" ];
    installTargets = [ "install-gcc" ];
    dontStrip = true;
  };

  gcc-2_95_3 = (gcc {
    ver = "2.95.3";
    srcs = [ gcc-2_95-qnx-src ];
    patches = [ ];
    host = "i686";
    target = "ntosh";
    configureFlags = "--enable-haifa";
    cxx = true;
    preprocessor = true;
  }).overrideAttrs (o: {
    pname = "gcc-sh-qnx";
    nativeBuildInputs = o.nativeBuildInputs ++ [ pkgs.makeWrapper ];
    dontUpdateAutotoolsGnuConfigScripts = true;
    QNX_HOST = "/var/empty";
    QNX_TARGET = "/var/empty";
    installPhase = o.installPhase + ''
      mv $out/gcc/xgcc $out/gcc/.xgcc-wrapped
      makeWrapper $out/gcc/.xgcc-wrapped $out/gcc/xgcc --set-default QNX_HOST /var/empty --set-default QNX_TARGET /var/empty
    '';
  });
  bison-1_875 = pkgs.pkgsi686Linux.stdenv.mkDerivation {
    pname = "bison";
    version = "1.875";
    src = gnu "bison/bison-1.875.tar.bz2" "ffe3a491d96daf7c9bad3e999a7470442519a35b129f8a6e30597cbab8146db4";
    nativeBuildInputs = [ pkgs.m4 ];
    hardeningDisable = [ "all" ];
    env.NIX_CFLAGS_COMPILE = "-std=gnu89 -w -fcommon -O0";
    doCheck = false;
  };
  gcc-3_3_qnx = (gcc {
    ver = "3.3.6";
    srcs = [ gcc-3_3-qnx-src ];
    patches = [ ../patches/gcc/qnx-nto/gcc-3.3.6-version-3.3.5.patch ];
    host = "i686";
    target = "sh-unknown-nto-qnx6.3.0";
    configureFlags = "--with-as=${binutils-2_16_1}/gas/as-new";
    cxx = true;
    postConfigure = "sed -i '/HAVE_AS_LEB128/d' gcc/auto-host.h";
  }).overrideAttrs (o: {
    pname = "gcc-sh-qnx";
    nativeBuildInputs = [ pkgs.flex bison-1_875 pkgs.makeWrapper ];
    dontUpdateAutotoolsGnuConfigScripts = true;
    QNX_HOST = "/var/empty";
    QNX_TARGET = "/var/empty";
    installPhase = ''
      QNX_TARGET=${qnx-target} make -C gcc stmp-int-hdrs crtbegin.o crtend.o
    '' + o.installPhase + ''
      cp gcc/crtbegin.o gcc/crtend.o $out/gcc/
      mv $out/gcc/xgcc $out/gcc/.xgcc-wrapped
      makeWrapper $out/gcc/.xgcc-wrapped $out/gcc/xgcc --set-default QNX_HOST /var/empty --set-default QNX_TARGET /var/empty
    '';
  });
  gcc-2_95_3-qnx-nto = (gcc {
    ver = "2.95.3";
    srcs = [ gcc295src ];
    patches = [
      ../patches/gcc/gcc-2.95.3-host-obstack-lvalue.patch
      ../patches/gcc/gcc-2.95.3-sh-qnx-init-section.patch
      ../patches/gcc/qnx-nto/gcc-2.95.3-version.patch
      ../patches/gcc/qnx-nto/gcc-2.95.3-sh-udivsi3-i4-clobber-r2.patch
    ];
    triplet = "i686";
    preprocessor = true;
  }).overrideAttrs { pname = "gcc-sh-qnx-nto"; };
  gcc-3_3_5 = gcc {
    ver = "3.3.5";
    srcs = gcc335src;
    patches = patchDir ../patches/gcc "gcc-3.3.5-";
    cxx = true;
  };
  gcc-3_4_4 = gcc34 "3.4.4";
  gcc-3_4_4-src = pkgs.runCommand "gcc-3.4.4-src" { } ''
    mkdir $out
    for s in ${lib.concatStringsSep " " gcc34src."3.4.4"}; do tar -xf $s -C $out --strip-components=1; done
  '';
  gcc-3_4_4-sjlj = (gcc34 "3.4.4").overrideAttrs (o: {
    pname = "gcc-sh-sjlj";
    patches = o.patches ++ [ ../patches/gcc/psp3/gcc-3.4.4-sh-qnx-bool-size.patch ];
    buildPhase = builtins.replaceStrings [ "--disable-threads" "gcc_cv_as_leb128=yes" ]
      [ "--disable-threads --enable-sjlj-exceptions" "gcc_cv_as_leb128=no" ] o.buildPhase;
  });
  gcc-3_4_6 = gcc34 "3.4.6";

  qnx-target = pkgs.runCommand "qnx-target" { } ''
    inc=$out/usr/include
    mkdir -p $inc
    cp -r --no-preserve=mode ${../qnx/include}/. $inc/
    while read dst src; do
      install -Dm644 ${gcc-3_3-qnx-src}/$src $inc/c++/3.3.5/$dst
    done < ${../qnx/libstdc++-headers.txt}
    install -Dm644 ${../qnx/boot/binary.boot} $out/shle/boot/sys/binary.boot
  '';



  qnx-slog = pkgs.runCommand "qnx-slog" { nativeBuildInputs = [ pkgs.patch ]; } ''
    mkdir -p $out
    cc() {
      ${gcc-2_95_3}/gcc/xgcc -B${gcc-2_95_3}/gcc/ -m4 -ml -fno-leading-underscore -nostdinc \
        -I${qnx-target}/usr/include -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ "$@"
    }
    cp ${openqnx}/trunk/lib/c/services/slog.c slog.c
    chmod u+w slog.c
    patch -p1 < ${../patches/openqnx/slog-6.3.patch}
    cc -O2 -fPIC -fdelayed-branch -msmallpools -S -o $out/slog.s slog.c
    cp slog.c $out/slog.c
    cp ${openqnx}/trunk/lib/c/services/slog.c slog.c
    chmod u+w slog.c
    patch -p1 < ${../patches/openqnx/slog-6.3-mux.patch}
    cc -O2 -fPIC -msmallpools -S -o $out/slog-mux.s slog.c
  '';

  qnx-hwi = pkgs.runCommand "qnx-hwi" { } ''
    mkdir -p $out
    for f in hwi_find_item hwi_find_tag hwi_off2tag; do
      ${gcc-2_95_3}/gcc/xgcc -B${gcc-2_95_3}/gcc/ -m4 -ml -fno-leading-underscore -nostdinc \
        -I${qnx-target}/usr/include -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fdelayed-branch -msmallpools -S -o $out/$f.s \
        ${openqnx}/trunk/lib/c/qnx/$f.c
    done
    for f in __hwi_base __hwi_find_string; do
      ${gcc-2_95_3}/gcc/xgcc -B${gcc-2_95_3}/gcc/ -m4 -ml -fno-leading-underscore -nostdinc \
        -I${qnx-target}/usr/include -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fdelayed-branch -msmallpools -fcall-used-pr -S -o $out/$f.s \
        ${openqnx}/trunk/lib/c/qnx/$f.c
    done
  '';

  mkxfs = pkgs.pkgsi686Linux.stdenv.mkDerivation {
    pname = "mkxfs";
    version = "6.4.0-openqnx";
    src = openqnx;
    nativeBuildInputs = [ pkgs.makeWrapper ];
    buildInputs = with pkgs.pkgsi686Linux; [ zlib lzo ucl ];
    patches = patchDir ../patches/mkxfs "";
    patchFlags = [ "-p1" "-d" "trunk/utils/m/mkxfs/mkxfs" ];
    env.NIX_CFLAGS_COMPILE = "-w -fcommon";
    buildPhase = ''
      runHook preBuild
      for f in trunk/utils/m/mkxfs/mkxfs/*.c trunk/lib/compat/linux/*.c; do
        $CC -std=gnu89 -O1 -c -D_LARGEFILE64_SOURCE -D__LINUX__ -Dlinux -D__X86__ -D__LITTLEENDIAN__ \
          -DELF_TARGET_ALL -DHAVE_F3S -DHAVE_F3S_V3 -D_NTO_HDR_DIR_=${qnx-target}/usr/include/ \
          -Itrunk/lib/compat/public -Itrunk/utils/m/mkxfs/mkxfs -Itrunk/utils/m/mkxfs \
          -I${pkgs.pkgsi686Linux.lzo.dev}/include/lzo -o $(basename $f .c).o $f
      done
      $CC -o mkxfs *.o -lz -llzo2 -lucl -lm
      runHook postBuild
    '';
    installPhase = ''
      runHook preInstall
      install -Dm755 mkxfs $out/libexec/mkxfs
      for t in mkifs mkefs; do
        makeWrapper $out/libexec/mkxfs $out/bin/$t --argv0 $t \
          --set-default QNX_TARGET ${qnx-target}
      done
      runHook postInstall
    '';
  };

  sun-jdk-1_4_2 = sunJdkJars {
    ver = "1.4.2_19";
    dir = "j2sdk1.4.2_19";
    urls = [
      "https://github.com/mcandre/oracle-jdk/raw/a76418dd6ef3c411bb0e16fdb983abb59ed1e23d/j2sdk-1_4_2_19-linux-i586.bin"
      "http://devel.gvsig.org/download/runtimes/jdks/j2sdk-1_4_2_19-linux-i586.bin"
    ];
    sha256 = "ce2a2be4ce97313626dd3dc093a7c594fa0f1ffb51e2e12dd341a8091b2c3369";
    packs = [ "lib/tools" "jre/lib/rt" ];
    unpack = "${pkgs.pkgsi686Linux.glibc}/lib/ld-linux.so.2 --library-path ${pkgs.pkgsi686Linux.glibc}/lib j2sdk1.4.2_19/lib/unpack";
  };
  ant-1_6_5-src = pkgs.runCommand "apache-ant-1.6.5-src" {
    src = pkgs.fetchurl {
      url = "https://archive.apache.org/dist/ant/source/apache-ant-1.6.5-src.tar.gz";
      sha256 = "ca311ad9c282a6d9a57d3deb776e87a41f87cdf3b7710b29a1806e1629d0cd57";
    };
  } ''
    mkdir -p $out
    tar xzf $src -C $out --strip-components=3 apache-ant-1.6.5/src/main
  '';
  commons-codec-1_3-src = pkgs.runCommand "commons-codec-1.3-src" {
    src = pkgs.fetchurl {
      url = "https://archive.apache.org/dist/commons/codec/source/commons-codec-1.3-src.tar.gz";
      sha256 = "12effcf3fea025bd34edbfec60a6216ca453fb27e781d8e5783caf75fd33d90e";
    };
  } ''
    mkdir -p $out
    tar xzf $src -C $out --strip-components=3 commons-codec-1.3/src/java
  '';
  sun-jdk-1_5_0 = pkgs.runCommand "sun-jdk-jars-1.5.0" {
    src = pkgs.fetchurl {
      url = "https://archive.org/download/jdk-1_5_0_22-windows-i586-p/jdk-1_5_0_22-windows-i586-p.exe";
      sha256 = "15c89a933977a2b6abff879a95562d48d4313699d93e7833a73c309522859a82";
    };
    nativeBuildInputs = [ pkgs.python3 pkgs.msitools pkgs.unzip pkgs.jdk8 ];
  } ''
    python3 -I ${./isx.py} $src setup
    mkdir msi
    (cd msi && msiextract "../setup/J2SE Development Kit 5.0 Update 22.msi" > /dev/null)
    unzip -q "msi/.:Common/Java/Update/Base Images/jdk1.5.0.b64/tools.zip" lib/tools.pack
    mkdir -p $out/lib
    unpack200 lib/tools.pack $out/lib/tools.jar
  '';
  fw-k0257 = pkgs.runCommand "k0257-6-update" {
    src = (pkgs.requireFile {
      name = "b8-0257_6.rar";
      sha256 = "bdc009cd4328a73dcb60c407f31471b71dfde72967436ab45a6942ae58b44145";
      message = ''
        The stock K0257_6 update is not in the store. Download "B8 firmware package to 0257_6.rar" from
        https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/
        and add it:
          nix store add --mode flat --name b8-0257_6.rar "B8 firmware package to 0257_6.rar"
      '';
    }).overrideAttrs (o: { meta = removeAttrs o.meta [ "license" ]; });
    nativeBuildInputs = [ pkgs.libarchive ];
    preferLocalBuild = true;
  } ''
    mkdir -p $out
    bsdtar -xf $src -C $out --strip-components 1 "0257_6 - 5th/metainfo2.txt" "0257_6 - 5th/MU9307" "0257_6 - 5th/MU9308"
    bsdtar -xf $src -C $out --strip-components 6 "0257_6 - 5th/3/MU9308/efs-persist/41/default/efs-persist.efs"
    mkdir -p $out/sss/general
    bsdtar -xf $src -C $out/sss/general --strip-components 6 "0257_6 - 5th/3/sss/general/0/default"
    (cd $out && sha256sum -c --quiet ${../layout/hnav.fw.sha256})
    echo "eb73578b9c7d6dd17c43b316abe5bc64f68f6ee335237a2f34b09e707a29571b  $out/efs-persist.efs" | sha256sum -c --quiet
  '';
  fw-k0260 = pkgs.runCommand "k0260-1-update" {
    src = (pkgs.requireFile {
      name = "bnav-k0260_1.zip";
      sha256 = "5f8f6999d90f20ab84bd252b421fcd22a7e8f350b2a4ccc144f49ea0a3ffbe77";
      message = ''
        The stock BNav_EU_K0260_1_D1 update is not in the store. Download "8R0906961DP (BNav_EU_K0260_1_D1).zip" from
        https://www.a5oc.com/threads/mmi-3g-basic-navigation-5-35-2-and-firmware-updates-currently-2022-2023.113473/
        and add it:
          nix store add --mode flat --name bnav-k0260_1.zip "8R0906961DP (BNav_EU_K0260_1_D1).zip"
      '';
    }).overrideAttrs (o: { meta = removeAttrs o.meta [ "license" ]; });
    nativeBuildInputs = [ pkgs.libarchive ];
    preferLocalBuild = true;
  } ''
    bsdtar -xf $src --strip-components 1 "8R0906961DP (BNav_EU_K0260_1_D1)/BNav_EU_K0260_1_D1_(A4-A5-Q5-Q7).rar"
    mkdir -p $out
    bsdtar -xf "BNav_EU_K0260_1_D1_(A4-A5-Q5-Q7).rar" -C $out metainfo2.txt MU9303 MU9304
    mkdir -p $out/sss/general
    bsdtar -xf "BNav_EU_K0260_1_D1_(A4-A5-Q5-Q7).rar" -C $out/sss/general --strip-components 5 2/sssGen/data/0/default
    (cd $out && sha256sum -c --quiet ${../layout/bnav.fw.sha256})
  '';
}
