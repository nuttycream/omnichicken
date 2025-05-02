{
  description = "A Nix-flake-based C/C++ development environment with cross-compilation";

  inputs.nixpkgs.url = "https://flakehub.com/f/NixOS/nixpkgs/0.1.*.tar.gz";

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";

    pkgs = import nixpkgs {
      inherit system;
    };

    pkgsCross = import nixpkgs {
      localSystem = system;
      crossSystem = {
        config = "aarch64-unknown-linux-musl";
        system = "aarch64-linux";
        libc = "musl";
      };
    };
  in {
    devShells.${system} = {
      default = pkgs.mkShell {
        strictDeps = true;

        packages = with pkgs; [
          clang-tools
          cmake
          valgrind
          gdb
          bear
          fritzing
          rpi-imager
          act
        ];

        nativeBuildInputs = [
          pkgsCross.stdenv.cc
          pkgs.pkg-config
        ];

        shellHook = ''
          export TARGET_CC=${pkgsCross.stdenv.cc}/bin/aarch64-unknown-linux-musl-gcc
        '';
      };
    };
  };
}
