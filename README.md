# 718M Client

**718M Client v1.0.0** is a modular Geometry Dash client built with Geode. This first release focuses on a small group of implemented, configurable gameplay and visual options rather than listing inactive placeholder switches.

## Included modules

| Module | What it does | When it applies |
|---|---|---|
| Auto Practice | Starts newly opened levels in Practice Mode. | On level start |
| Player Coordinates HUD | Displays the player's live X/Y position in the top-left corner. | Live; can be toggled during a level |
| Hide Background Effects | Hides the level background effect layer. | On level start |
| Hide Ghost Effect | Disables the player's ghost/trail effect. | On level start |
| Hide Player 2 | Hides the second player's sprite in dual sections without changing its physics. | Live |

Open **Geode → Mods → 718M Client → Settings** to configure the modules. The main-menu 718M button also displays a quick information popup.

The visual options are client-side. They do not modify level files or submit altered records. Use Practice Mode when experimenting with gameplay changes.

## Build with GitHub Actions

1. Create a GitHub repository and upload the contents of this folder to its root. Keep the `.github` folder.
2. Open the repository's **Actions** tab.
3. Push to `main` (or `master`) or run **Build 718M Client** manually.
4. Download `718MClient-Windows` from the completed workflow run's **Artifacts** section.

The workflow uses the official `geode-sdk/build-geode-mod` action and reads the Geode SDK version from `mod.json`.

## Create a v1.0.0 GitHub Release

After the first successful build, create and push a version tag:

```bash
git tag v1.0.0
git push origin v1.0.0
```

The workflow builds the mod and attaches the `.geode` file to a GitHub Release.

## Compatibility

- Geode SDK: `v6.1.0`
- Geometry Dash: Windows `2.2091`
- Build target: Windows 64-bit

## Project layout

```text
718m-client/
├── .github/workflows/build.yml
├── src/main.cpp
├── mod.json
├── CMakeLists.txt
├── README.md
├── about.md
├── changelog.md
├── support.md
└── logo.png
```

## Roadmap

The longer-term plan is to grow the client into a larger module collection. Only the modules listed above are implemented in v1.0.0; future ideas will be added after each feature is implemented and tested.
