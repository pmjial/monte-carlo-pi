B := "build"
buildtype := "debug" # one of {plain, debug, debugoptimized, release, minsize, custom} https://mesonbuild.com/Builtin-options.html

default: build test

build:
    meson setup --reconfigure --buildtype={{buildtype}} "{{B}}"
    meson compile -C "{{B}}"

test:
    meson test -C "{{B}}"

clean:
  rm -rf "{{B}}"
