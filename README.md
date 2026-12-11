# Tap the Star

A tiny touch-first Godot 4 game used to validate a fully cloud-based, desktop-free game pipeline.

## Gameplay

Tap the glowing star as it moves around the screen. Score as many hits as possible in 30 seconds. Your best score is saved locally on the device.

## Outputs

- Android APK: `build/android/TapTheStar.apk`
- Offline-capable web PWA: `build/web/`

The PWA must be opened once online over HTTPS before offline use. Its service worker then caches the game files. Browser storage may eventually be evicted by the browser.

## Cloud build

GitHub Actions installs Godot, its export templates, Java and the Android SDK on a temporary Linux runner. It imports and validates the project, exports the Android APK and Godot PWA, then uploads both as workflow artifacts.

No desktop editor is required.
