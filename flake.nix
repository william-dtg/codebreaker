{
  description = "A basic development flake";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};

      clangdConfig = pkgs.writeText ".clangd" ''
        CompileFlags:
          Compiler: ${pkgs.gcc}/bin/g++
      '';
    in {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          gcc
          gnumake
          cmake
          clang-tools
          pkg-config
        ];

        shellHook = ''
          ln -sf ${clangdConfig} .clangd
        '';
      };
    };
}
