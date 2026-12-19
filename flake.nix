{
  description = "Chip8 Emulator";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in {
      devShells.${system}.default = pkgs.mkShell {
        nativeBuildInputs = with pkgs; [ pkg-config cmake gcc ];
        buildInputs = with pkgs; [ sdl3 cunit ];
        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [ pkgs.sdl3 ];
        shellHook = ''
          echo "dev shell ready"
        '';
      };
    };
}
