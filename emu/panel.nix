{ pkgs }:
let
  python = pkgs.python3.withPackages (ps: [ ps.pygobject3 ps.pycairo ]);
  typelibs = with pkgs; [ gtk3 gdk-pixbuf pango.out harfbuzz at-spi2-core glib.out gobject-introspection ];
in
pkgs.writeShellScriptBin "emu-panel" ''
  export GI_TYPELIB_PATH=${pkgs.lib.makeSearchPath "lib/girepository-1.0" typelibs}
  unset LD_LIBRARY_PATH
  export PYTHONDONTWRITEBYTECODE=1
  exec ${python}/bin/python3 ${pkgs.runCommand "emu-panel-src" { } ''
    mkdir $out
    cp ${./panel.py} $out/panel.py
    cp ${./ioc-key.py} $out/ioc-key.py
  ''}/panel.py "$@"
''
