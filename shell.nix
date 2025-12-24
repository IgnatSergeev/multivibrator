with import <nixpkgs> {};
pkgs.mkShell {
    name = "multivibrator";
    packages = [ 
      # Lsp, treesitter-parsers and debugger
      pkgs.clang-tools 
      pkgs.vimPlugins.nvim-treesitter-parsers.cmake 
      pkgs.vimPlugins.nvim-treesitter-parsers.cpp
      pkgs.vimPlugins.nvim-treesitter-parsers.c 
      pkgs.vimPlugins.nvim-treesitter-parsers.markdown
      pkgs.vimPlugins.nvim-treesitter-parsers.markdown_inline
      pkgs.vimPlugins.nvim-treesitter-parsers.nix
      pkgs.gdb

      # Build tools
      pkgs.clang
      pkgs.cmake
      pkgs.ninja
      pkgs.protobuf
      pkgs.grpc
      pkgs.openssl
    ];
    shellHook = ''
      export CMAKE_GENERATOR=Ninja
      export CXX=clang++
      export CMAKE_EXPORT_COMPILE_COMMANDS=ON
    '';
}
