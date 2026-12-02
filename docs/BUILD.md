# Build

## Automated build

GitHub Actions builds `NoNotify-NG.elf` when source/build files change on `main`, or when the workflow is started manually.

The workflow checks out the current PS5SDK source, builds its CRT, builds this payload, and uploads `NoNotify-NG.elf` as the `NoNotify-NG-diagnostic-ELF` artifact.

## Current payload scope

The first ELF is a loader smoke test only. It confirms that the payload entrypoint is reached and returns a status code. It does not inspect notification calls, suppress notifications, patch memory, or install hooks.

The workflow currently uses the PS5SDK default firmware build setting (0x403) for compilation. This is a build configuration, **not** a claim of runtime compatibility with firmware 4.03, 7.61, 10.01, or any other firmware. Runtime testing is still required.

## Download

Open the repository's **Actions** tab, select the successful **Build NoNotify-NG** run, and download the `NoNotify-NG-diagnostic-ELF` artifact.
