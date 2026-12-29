# Creators Trigger Engine — repaired build skeleton

## Build
This project follows the current Geode example-mod CMake layout:
- CMake 3.25+
- C++23
- `GEODE_SDK` points to the Geode SDK directory
- source files are compiled from `src/`
- `setup_geode_mod()` links/packages the mod

## Current state
This revision fixes the missing CMake target/setup and removes unverified hooks
and calls from the previous source (`PlayLayer::activateTrigger`,
`m_level->getObjectByID`, and the custom `LevelEditorLayer::createObject`
override). The editor button is a build-safe entry point.

The beige node class is only a visual prototype. A real custom Geometry Dash
editor object needs proper object registration/serialization and a runtime
activation path; those cannot be safely inferred from the previous files alone.
