# 718M Client

A Geode-based Geometry Dash client framework with a 240-slot module catalogue.

## Current starter contents

- Geode mod project configured for Geode v6.1.0 and Geometry Dash 2.2091 (Windows).
- Main-menu entry button for 718M Client.
- 240 saved module setting switches across six categories.
- `modules.json`, a structured catalogue for implementing modules incrementally.
- GitHub Actions workflow that compiles a Windows `.geode` file and uploads it as an Actions artifact.
- Tag-based GitHub Releases: push a tag such as `v0.1.0` to publish the built `.geode` file.

## Important: starter framework, not 240 finished hacks

The 240 switches currently store preferences only. They do not change gameplay yet. Each catalogue entry is marked `implemented: false` in `modules.json`. The next development step is to implement selected modules in C++ and connect them to their settings. This avoids presenting unfinished toggles as working features.

## Upload to GitHub

1. Create a new empty GitHub repository named `718M-Client`.
2. Extract this ZIP.
3. Upload the contents of the `718m-client` folder to the repository root. Make sure `.github/workflows/build.yml` is included.
4. Open the repository's **Actions** tab. The first build starts after the files are pushed. If Actions are disabled, enable them in the repository settings.
5. When the workflow finishes, open its run and download the `718MClient-Windows` artifact. It contains the `.geode` file.

## Make a release

After the first successful build, create and push a version tag from your local repository:

```bash
git tag v0.1.0
git push origin v0.1.0
```

GitHub Actions will build the mod and create a GitHub Release containing the `.geode` file.

## Compatibility

This starter targets Windows and Geometry Dash 2.2091 using Geode v6.1.0. If your installed Geometry Dash version is different, update the `gd` entry in `mod.json` to match the version you are building for and use a matching Geode SDK release.

## Project layout

```text
.github/workflows/build.yml  GitHub Actions build + release workflow
src/main.cpp                Main-menu entry button
CMakeLists.txt              Geode/CMake project
mod.json                    Geode metadata and 240 module settings
modules.json                Full module catalogue
logo.png                    Client icon
about.md                    Mod description
changelog.md                Version history
```
