# Unreal Tap the Star export test

This folder contains a small native C++ Unreal project used only to verify Android packaging in Unreal Engine 5.8 and 5.9. It is intentionally isolated from the Godot project at the repository root.

## Gameplay contract

- 30-second round.
- Tap/click the star to score.
- A successful hit relocates the star.
- Misses do not increase score.
- Round ends at zero and a tap restarts it.
- ARM64 Android target, ETC2 texture package, minimum Android API 26.

## Cloud build

Workflow: `.github/workflows/unreal-export.yml`

It runs two sequential matrix builds on one self-hosted Linux x64 runner labelled `unreal-builder`. This avoids paying for two build machines. Install both engine distributions on that machine and set runner environment variables:

- `UE_ROOT_58`: installed UE 5.8 root.
- `UE_ROOT_59`: installed UE 5.9 root.

Each runner must have the matching Android SDK/NDK/JDK toolchain installed and `ANDROID_HOME` or `ANDROID_SDK_ROOT` configured. Use Epic Turnkey to install the toolchain for the exact engine version, or install the documented matching toolchain in advance. The runner should have at least 32 GB RAM and roughly 200 GB free disk for both engine installations, Android toolchains, caches and packaged output. Epic's Linux development guidance recommends a discrete GPU with 8 GB VRAM for general engine development; headless packaging should be validated on the chosen runner rather than assuming GPU availability is irrelevant.

The workflow validates the engine version before calling Unreal Automation Tool (RunUAT) to build, cook, stage, package and archive an Android APK. It then checks APK ZIP integrity and runs Android package/signature inspection tools when available.

## Current verification boundary

Creating this project and workflow does not itself prove an Unreal build. The two jobs will remain queued until matching self-hosted runners are registered and online. A successful job proves a packaged APK was produced and structurally inspected; physical installation and gameplay on the Samsung Android device must still be checked separately.

## References

- [UE Android support](https://dev.epicgames.com/documentation/unreal-engine/android-support-for-unreal-engine?lang=en-US)
- [UE automated Android SDK/NDK/JDK setup](https://dev.epicgames.com/documentation/unreal-engine/automated-android-sdk-ndk-and-jdk-setup-in-unreal-engine)
- [UE Linux development quickstart](https://dev.epicgames.com/documentation/en-us/unreal-engine/linux-development-quickstart-for-unreal-engine)
