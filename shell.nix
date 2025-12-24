with import <nixpkgs> {};
pkgs.mkShell {
    name = "smm/core";
    packages = [ 
      # Lsp, treesitter-parsers and debugger
      pkgs.clang-tools 
      pkgs.vimPlugins.nvim-treesitter-parsers.cmake 
      pkgs.vimPlugins.nvim-treesitter-parsers.cpp
      pkgs.vimPlugins.nvim-treesitter-parsers.c 
      pkgs.vimPlugins.nvim-treesitter-parsers.yaml
      pkgs.vimPlugins.nvim-treesitter-parsers.jsonc
      pkgs.vimPlugins.nvim-treesitter-parsers.markdown
      pkgs.vimPlugins.nvim-treesitter-parsers.markdown_inline
      pkgs.vimPlugins.nvim-treesitter-parsers.nix
      pkgs.gdb

      # Build tools
      pkgs.clang
      pkgs.cmake
      pkgs.ninja
      pkgs.dpkg 
      pkgs.pkg-config 
      pkgs.protobuf
      pkgs.grpc
      pkgs.openssl

      # Dependencies
      pkgs.boost
      pkgs.gtest
      pkgs.nlohmann_json
      pkgs.fmt

      pkgs.cmake-format
      pkgs.lcov 
      pkgs.libllvm
      pkgs.gcovr
    ];
    shellHook = ''
      export CMAKE_GENERATOR=Ninja
      export CXX=clang++
      export CMAKE_EXPORT_COMPILE_COMMANDS=ON
    '';
}
