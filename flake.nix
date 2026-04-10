{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?rev=28b0c9a726c808030179c680756f9840172dc9d7";
  };

  outputs = { self, nixpkgs }:
    let
      pkgs = import nixpkgs {
        system = "x86_64-linux";
      };
      #pkgsCross = pkgs.pkgsCross.arm-embedded-nano;
      pkgsCross = import nixpkgs {
        #config = "aarch64-unknown-linux-gnu";
        system = "x86_64-linux";
        #hostPlatform = "arch64-none";
        crossSystem = {
          config = "arm-none-eabi";
          #libc = "newlib";
        };
        config.allowUnsupportedSystem = true;
      };
      stdenv = (pkgsCross.clangStdenv.override  {
      });
    in {
      devShells.x86_64-linux = {
        default = (pkgs.mkShell.override {
          #inherit stdenv;
        } ) {
          buildInputs = [
            pkgs.gcc-arm-embedded
            #pkgsCross.buildPackages.gcc9
            #pkgsCross.buildPackages.gcc9.cc
            pkgs.teensy-loader-cli
          ];
        };
        linux = pkgs.mkShell {
          nativeBuildInputs = [
            pkgs.pkg-config
          ];
          buildInputs = [
            pkgs.gcc
            pkgs.alsa-lib
          ];
        };
      };
    };
}