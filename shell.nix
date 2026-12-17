{ pkgs ? import <nixpkgs> { } }:

pkgs.mkShell {
	name = "rat";

	packages = [
		pkgs.gcc
		pkgs.mimalloc
		pkgs.clang-tools
		pkgs.python3
		pkgs.gdb
		pkgs.perf
	];
}
