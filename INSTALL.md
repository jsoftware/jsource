# Building J from source

These notes provide an offline starting point for building the J engine. The
examples assume that the source is in `~/gitdev/jsource` and that build output
goes in `~/jbld`. The source directory may be anywhere; on platforms other than
Windows, the build directory may also be anywhere. The Windows build directory
path is hardwired.

Start with the latest `jsource` sources:

```sh
cd ~
git clone https://github.com/jsoftware/jsource.git
cd jsource
```

## Create the local version header

`jsrc/jversion.h` is not checked in. Copy the tracked template and edit the
local copy as appropriate:

```sh
cp jsrc/jversion-x.h jsrc/jversion.h
```

The definitions in `jversion.h` correspond to the result of `9!:14''`.

Read `license.txt`. The `jsource` directory may be used under either a
Jsoftware commercial license or GPL version 3.

## Platform instructions

Before changing source or adding a new platform, make sure you can perform a
clean build on a supported platform.

- All platforms except Windows and Android: read `make2/make.txt`.
- Windows command line: read `makemsvc/makemsvc.txt`.
- Windows Visual Studio 2019 IDE: read `makevs/makevs.txt`.
- Android: read `android/readme`.

Currently supported platforms are Windows, Linux, Darwin, Raspberry Pi, and
Android.
