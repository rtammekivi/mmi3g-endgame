{ pkgs }:
let
  python = pkgs.python3.withPackages (ps: [ ps.cryptography ]);
in
pkgs.writeShellScriptBin "emu-iphone" ''
  export PATH=${pkgs.lib.makeBinPath [ pkgs.iproute2 pkgs.ffmpeg-headless pkgs.util-linux ]}:$PATH
  export PYTHONDONTWRITEBYTECODE=1
  exec unshare -rn ${python}/bin/python3 ${./iphone}/iphone.py "$@"
''
