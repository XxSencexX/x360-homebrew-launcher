# X360 Homebrew Launcher

An original, open-source starter launcher for cataloging Xbox 360 homebrew `.xex` executables.

This project does not include copyrighted game clients, platform exploits, DRM circumvention, or code that impersonates a commercial service. It is intended for original homebrew software and legally owned development builds.

## Current status

Version 0.1 is a portable catalog prototype. It recursively scans a `games/` directory, finds `.xex` files, sorts them by title, and prints a clean catalog. The platform-specific execution adapter is deliberately separate so it can be implemented for a permitted homebrew environment and toolchain.

## Build on a desktop

```sh
cmake -S . -B build
cmake --build build
./build/x360-launcher games
```

On Windows, run `build\\Debug\\x360-launcher.exe games` for a Debug build.

## Preparing a catalog

```text
games/
  MyHomebrewGame/default.xex
  AnotherProject/game.xex
```

Then run the executable with `games` as its first argument.

## Xbox 360 development

The repository intentionally does not claim compatibility with an Xbox 360 toolchain out of the box. To target a console, add a small platform adapter for a lawful homebrew setup and keep it isolated from the portable catalog code. Test only with original homebrew executables and hardware/software you are authorized to use.

## Roadmap

- Controller-friendly menu abstraction
- Metadata files for cover art and descriptions
- Pluggable platform adapter for an approved homebrew SDK
- Unit tests for catalog scanning and sorting

## License

MIT. See [LICENSE](LICENSE).
