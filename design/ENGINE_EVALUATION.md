# Tap the Star — Engine Evaluation

**Evaluation date:** 2026-12-11  
**Baseline repository:** `Fauxfrenzy82/game-test`  
**Baseline game:** Godot 4.5.1, Tap the Star  
**Scope requested:** Unreal Engine 5.8, Unreal Engine 5.9, and Unity.

## Executive result

This is a reproducible feasibility and pipeline evaluation, not a claim that all three engines have already produced installable builds. The existing Godot build is verified in GitHub Actions. Unreal and Unity cannot honestly be marked build-tested until their engine installations and required licensing/build environments are available to the CI runner.

| Engine | Android build | Browser/offline route | Build verification | Current verdict |
|---|---|---|---|---|
| Godot 4.5.1 baseline | APK export passed | Offline PWA export passed | GitHub Actions run 48749960840 succeeded | Proven baseline; phone install still needs device verification |
| Unreal 5.8 | Supported; Android SDK/NDK toolchain required | No supported built-in web target in this comparison | Not run: no installed UE 5.8 build environment/engine access on the runner | Technically viable for APK, poor fit for an offline PWA workflow |
| Unreal 5.9 | Supported; Android toolchain required | Experimental WebAssembly/WebGPU target | Not run: no installed UE 5.9 build environment/engine access on the runner | Most interesting Unreal route, but browser path is experimental and operationally heavy |
| Unity 6.3 LTS | Supported | WebGL; offline PWA needs a tested service-worker/cache wrapper | Not run: Unity Editor build and activated Personal/CI licence are not available to this run | Strong balanced alternative once CI licensing is configured |

## What was actually verified

### Godot baseline

GitHub Actions run [48749960840](https://github.com/Fauxfrenzy82/game-test/actions/runs/48749960840), commit `ed47a0abeefc16b8fc8aa52e21b7ff77c2b5019f`, completed successfully.

- Headless project import and script validation: passed.
- Android APK export and APK file identification: passed.
- Web export: HTML, WASM and service-worker outputs were present.
- Offline PWA ZIP: created successfully.
- Android APK artifact: 56,289,147 bytes (about 53.7 MiB).
- Offline PWA ZIP artifact: 9,547,949 bytes (about 9.1 MiB).
- Artifacts were retained by GitHub Actions for 30 days from the run.

This proves export and artifact creation, not installation or frame-rate behaviour on the user's physical Samsung phone.

A later feature-branch run, [48800532374](https://github.com/Fauxfrenzy82/game-test/actions/runs/48800532374), also passed import, Android export and web export, but failed while uploading the APK because the branch name `eclipse/production-blueprint` was inserted into an artifact name. GitHub artifact names reject `/`. This is a workflow naming defect, not a Godot export failure. I corrected the feature-branch workflow to use the unique GitHub run ID in artifact names (commit `b0d2ef5505b42b3cdef1500ce12a8c8a88366a84`). The verification rerun is [48804497719](https://github.com/Fauxfrenzy82/game-test/actions/runs/48804497719); it was still running when this report was updated.

## Engine-specific findings

### Unreal Engine 5.8

Epic's Android requirements list Android 8+, 64-bit ARM devices, SDK 35 (minimum compile SDK 34), NDK r27c, build-tools 35.0.1 and OpenJDK 21 for UE 5.8.

- Android packaging is a legitimate target.
- UE is materially heavier to install and automate than the existing Godot pipeline.
- Epic's Linux development guidance recommends a 32 GB RAM workstation and a discrete GPU with 8 GB+ VRAM for editor development. A standard lightweight hosted runner should not be treated as a reliable full Unreal build machine.
- No equivalent built-in WebAssembly/WebGPU target is available in UE 5.8, so it does not meet the same APK + offline browser-PWA output contract.

**Assessment:** Worth testing for native Android only if the intended game genuinely needs Unreal's renderer. Not a replacement for the Godot PWA route.

### Unreal Engine 5.9

UE 5.9 adds an experimental WebAssembly/WebGPU platform. Epic's current packaging guide requires:

- UE 5.9 installed or built from source.
- A C++ project (Blueprint-only projects need at least one C++ class).
- Emscripten SDK 6.0.10 exactly.
- The documented packaging workflow currently uses Windows.
- HTTPS hosting with cross-origin isolation headers, correct MIME types and byte-range support.

The web route is not equivalent to a simple static PWA export. Hosting and browser compatibility need their own validation. The experimental status also makes it unsuitable as the default offline delivery path until proven on the target phone and browser.

**Assessment:** The most promising Unreal version for comparing Android plus browser delivery, but the browser target is experimental. A dedicated Windows build runner or an appropriately provisioned source-build environment is required.

### Unity

Unity 6.3 LTS is the stable comparison target rather than a beta editor. Unity supports batch-mode command-line builds, including custom build scripts, Android and WebGL.

- Android and WebGL builds can be automated independently.
- A Unity Editor licence must be activated before a headless build.
- Unity Personal licensing is managed through Unity Hub; it cannot simply be activated using the same command-line serial workflow documented for Pro licences.
- Unity Build Automation is an alternative cloud route, but requires a Unity Dashboard project and build configuration.
- WebGL output can be wrapped for offline caching, but a service worker and cache policy must be tested; do not assume that a normal WebGL export is automatically a fully offline PWA.

**Assessment:** The strongest alternative to Godot for broad production use and 2D/2.5D development. It has a more straightforward mobile/web platform story than UE 5.8, but adds editor licensing, larger tooling and PWA-wrapper work.

## Why the three non-Godot builds are not marked passed

The connected GitHub workflow can build the existing Godot project because Godot and its export templates are publicly installable in the runner. It does not currently have:

1. An authenticated Unreal Engine distribution/build environment for both UE 5.8 and UE 5.9, including Android SDK/NDK integration.
2. A Unity Editor installation with an activated Unity licence for automated builds.

I have not fabricated APKs, claimed that an engine compiled, or treated documentation research as a successful runtime test. A build is only a pass when the engine actually compiles/packages the game and the output is inspected. Phone install/launch and touch/performance tests remain separate acceptance checks.

## Fair test protocol for the next build pass

Keep the gameplay contract identical in every port:

- 30-second round.
- One glowing star target; successful tap increments score and relocates the target.
- Misses do not increment score.
- Timer ends the round at zero.
- End screen displays score and permits restart.
- Best score persists after app restart.
- Touch input works on Android; mouse input works in browser/desktop.
- No network dependency during gameplay.

Record for each engine and target:

1. Clean build success/failure and exact engine/toolchain version.
2. Build duration and final APK/WebGL/PWA size.
3. Android package ABI, minimum SDK and target SDK.
4. Install, first launch, relaunch and save-data persistence on the actual phone.
5. 30-second play test: touch registration, missed taps, score correctness and timer drift.
6. Average frame rate, frame-time spikes, memory use and thermal behaviour on the same phone.
7. Browser first-load requirements, offline reload after cache warm-up, and touch support.

Do not compare frame rate from different phones or use editor preview as a substitute for device testing.

## Decision

- **Keep Godot as the default delivery engine** for phone-first, offline-capable small games. It is the only engine in this evaluation with an observed successful APK and PWA export in the existing pipeline.
- **Test Unity next** as the practical multi-platform alternative. Use Unity 6.3 LTS and build Android + WebGL; then verify the service-worker wrapper.
- **Test Unreal 5.8 for Android packaging**, then compare UE 5.9's experimental web target separately. Do not use Unreal for the default offline PWA pipeline unless the 5.9 browser build passes real-device tests.
- For ECLIPSE's more ambitious cinematic 2.5D direction, engine choice may differ from Tap the Star. A simple reflex game is useful for testing the delivery pipeline, but it is not a meaningful renderer-quality benchmark.

## Official technical references

- [UE 5.8/5.9 Linux development requirements](https://dev.epicgames.com/documentation/unreal-engine/linux-development-requirements-for-unreal-engine?lang=en-US)
- [UE Android development requirements](https://dev.epicgames.com/documentation/zh-cn/unreal-engine/android-development-requirements-for-unreal-engine)
- [UE 5.9 WebAssembly packaging](https://dev.epicgames.com/documentation/unreal-engine/packaging-your-project-for-webassembly?lang=en-US)
- [UE 5.9 release announcement](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available)
- [Unity command-line builds](https://docs.unity.com/en-us/engine/6000.0/manual/building-and-publishing/build-command-line)
- [Unity licence activation](https://docs.unity.com/en-us/engine/6000.0/manual/get-started/install-and-upgrade/licenses-and-activation/license-activation-methods)
- [Unity 6 release support](https://unity.com/releases/unity-6/support)
