{
  description = "The boeba project";

  outputs = { self, nixpkgs }:
    let
      system = "aarch64-linux";
      pkgs = import nixpkgs {
        inherit system;
        config = {
          allowUnfree = true;
        };
      };
    in {
      devShells.${system}.default = pkgs.mkShell {
        buildInputs = [
          pkgs.libgcc
          pkgs.cmake
          pkgs.gnuplot
        ];
        shellHook = ''
          echo "devshell ready (gcc, cmake available)"
        '';
      };
    };
}

