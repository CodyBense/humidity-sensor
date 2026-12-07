{
  pkgs,
  lib,
  config,
  inputs,
  ...
}:

{
  # https://devenv.sh/basics/
  env.GREET = "devenv";

  # https://devenv.sh/packages/
  packages = with pkgs; [ 
     arduino-language-server
     arduino-ide
  ];

  # https://devenv.sh/scripts/
  enterShell = ''
    echo "Hello from devenv!"
  '';
}
