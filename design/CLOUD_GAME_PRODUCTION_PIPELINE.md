# ECLIPSE — Cloud Game Production and Delivery Pipeline

## Existing validated foundation

Repository: `Fauxfrenzy82/game-test`  
Engine: Godot 4.5.1  
Build: GitHub Actions on Ubuntu  
Android: Java 17 + Android SDK + NDK + Godot export templates  
Targets: Android APK (armeabi-v7a and arm64-v8a) and Godot Web export  
Delivery: GitHub Actions artifacts; Vercel-hosted HTTPS PWA  
Working prototype currently in repository: Tap the Star

The user works from Android and must not be required to use desktop Godot, Android Studio or manual local compilation. GitHub remains the source of truth.

## Branch safety

- Keep the known-good Tap the Star baseline recoverable.
- Develop ECLIPSE in a dedicated branch until the vertical slice passes acceptance.
- Build APK and web artifacts on the ECLIPSE branch for validation.
- Publish web files to the Vercel production source directory only from the production branch.
- Never let a feature-branch build push generated web files to `main`.
- Keep APK and PWA exports generated from the same commit.

## Build stages

1. **Source validation:** checkout, verify project files and asset manifest.
2. **Engine setup:** install Godot 4.5.1 and matching export templates.
3. **Android setup:** Java 17, Android SDK, build tools and NDK.
4. **Import:** run Godot headless editor import.
5. **Static validation:** fail on parse/import errors; validate expected scenes and resources.
6. **Headless smoke test:** launch the main scene briefly and run automated test scenes/scripts.
7. **Android export:** create a debug APK with both `armeabi-v7a` and `arm64-v8a`.
8. **Web export:** create Godot Web output and verify HTML, WASM and service worker.
9. **Artifact packaging:** upload APK and offline PWA ZIP with commit SHA and build metadata.
10. **Production publication:** only on the approved production branch, copy web export to the Vercel-connected PWA directory and publish.
11. **Device acceptance:** user tests APK installation, touch controls, audio, orientation, frame pacing and offline PWA behavior on the Android device.

## Current workflow constraints to fix before ECLIPSE branch builds

The existing workflow is designed around Tap the Star:
- Workflow currently triggers on `main` and manual dispatch.
- APK filename and artifact names are Tap the Star-specific.
- The web publish step commits generated `pwa-site` files back to `main`.

Before enabling feature-branch builds:
- Add the ECLIPSE development branch to the workflow trigger.
- Make the Vercel publish step conditional on `github.ref == 'refs/heads/main'`.
- Keep APK and web artifact upload enabled on feature branches.
- Make artifact names include project identity and commit SHA.
- Ensure a workflow-generated commit does not create an infinite build loop; use a guarded commit message or skip condition.
- Preserve the existing dual-ABI APK configuration.
- Keep the Compatibility renderer as the baseline until device profiling proves another renderer safe.

## Automated test layers

### Import and parse
- Project imports without missing resources.
- GDScript parse errors fail the build.
- All required scenes and resources exist.

### Gameplay smoke tests
- Main scene instantiates.
- Player can move, jump and land.
- Layer shift changes the expected world state.
- Attack hitboxes activate only during authored windows.
- Enemy telegraphs and damage resolve.
- Pause/resume and scene transitions work.
- Save data survives app restart.

### Export tests
- APK exists and is non-empty.
- APK contains both required Android ABIs.
- Web export includes index.html, WASM, PCK (if generated) and service worker.
- No missing asset references.
- Offline PWA can start after one successful HTTPS load.

### Performance tests
Profile on a real low-end Android device:
- Frame pacing during idle, traversal, combat and effects.
- Peak memory while loading the vertical slice.
- Scene transition and first-load time.
- Thermal behavior after a sustained play session.
- Touch input latency and viewport scaling.

Set targets after measuring the actual device. Do not claim performance success from a desktop/headless export alone.

## PWA installation and offline behavior

The PWA must be served over HTTPS. The user must open it online once and allow the initial load/service worker installation to finish before testing offline. Then use Chrome's Install app / Add to Home screen flow. Downloading a PWA URL does not create a native APK installer. Offline behavior depends on browser storage and may be affected by browser storage eviction.

## Android package identity

The current test app uses `com.fauxfrenzy.tapthestar`. ECLIPSE must receive a distinct stable package ID before public distribution, e.g. `com.fauxfrenzy.eclipse`, and a new app name/icon. Never reuse a package ID if it would cause an unwanted upgrade/downgrade collision with the test app.

## Release discipline

- Development builds are debug-signed and for testing only.
- A public release requires a separately managed release-signing process; never commit keystores or passwords.
- Version code must increase for each Android update.
- Preserve reproducible build metadata: commit SHA, Godot version, export preset, workflow run URL and artifact checksum.
- Never report a successful build as a successful device test. Record each separately.

## Definition of done for the first vertical slice

- Art and gameplay pillars are represented in a playable 5–8 minute slice.
- No pixel art or generic placeholder sprite presentation.
- Main character, environment, enemy and layer shift have final-quality art direction.
- Controls are comfortable on the user's Android device.
- Core game works offline in both APK and installed PWA.
- Headless validation and exports pass.
- Device-specific installation and gameplay are confirmed by the user.
