# YouTube Live Chat

A Geode mod for Geometry Dash that brings YouTube livestream chat into an in-game overlay.

## Planned features

- Movable and resizable chat overlay
- YouTube livestream URL input
- Live chat messages and author names
- Live connection status
- Pause/resume, clear chat, and auto-scroll controls
- Dark, black-and-red interface

## Supported platforms

- Windows
- macOS

## Requirements

- Geometry Dash **2.2091**
- Geode SDK compatible with the installed Geode loader
- A personal **YouTube Data API v3** key

The mod is designed to use each player's own API key. Do not publish or share your API key.

## YouTube API behavior

The first implementation will use YouTube Data API v3 to resolve a video URL to its active live chat ID, then poll the chat endpoint using the API-provided polling interval and page token. Public livestream chat can be accessed with an API key. Private, members-only, or otherwise restricted chat may require OAuth and is not part of the initial release.

## Build

Install the Geode SDK and set the `GEODE_SDK` environment variable, then run:

```sh
geode build
```

Or configure with CMake directly:

```sh
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Current status

The repository currently contains the initial Geode project scaffold. The in-game overlay and YouTube chat client are under development.
