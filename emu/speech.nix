{ pkgs }:
pkgs.runCommand "mmi3g-speech" {
  src = (pkgs.requireFile {
    name = "b8-0257_6.rar";
    sha256 = "bdc009cd4328a73dcb60c407f31471b71dfde72967436ab45a6942ae58b44145";
    message = "The stock K0257_6 update is not in the store; see nix/toolchains.nix (fw-k0257).";
  }).overrideAttrs (o: { meta = removeAttrs o.meta [ "license" ]; });
  nativeBuildInputs = [ pkgs.libarchive pkgs.cdrkit ];
  preferLocalBuild = true;
} ''
  bsdtar -xf $src "0257_6 - 5th/3/sss"
  mkdir -p tree/tts tree/recog $out
  for d in "0257_6 - 5th/3/sss/"tts\ * "0257_6 - 5th/3/sss/"recog\ *; do
    k=''${d##*/}
    mv "$d/0/default" "tree/''${k%% *}/''${k#* }"
  done
  genisoimage -quiet -R -J -joliet-long -V SPEECH -o $out/speech.iso tree
''
