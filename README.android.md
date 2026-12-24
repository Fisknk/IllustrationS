# Building IllustrationS for Android

IllustrationS inherits Krita's CMake-based Android build. This is a native Qt/C++
Android application build, not an Android Studio-only project.

The instructions below follow the current upstream Krita Android build workflow
and this repository's `build-tools/ci-scripts/android.yml`. The old
`packaging/android/androidbuild.sh` instructions do not apply to this checkout:
that script is not present here.

## Supported build host and target

- **Host:** Linux x86_64. The upstream Krita Android build is documented for
  Linux; native Windows and macOS builds are not currently supported by that
  workflow.
- **Phone/tablet:** use `arm64-v8a` for most modern Android devices.
- **Legacy 32-bit ARM:** `armeabi-v7a`.
- **Android emulator:** `x86_64`.

Use a separate build directory for each ABI. The examples below build
`arm64-v8a`.

## Prerequisites

Install or prepare:

- JDK 17.
- Python 3.10 or newer.
- Git, CMake, Ninja or Make, and the usual Linux build utilities.
- Android command-line tools / SDK.
- The Android NDK version selected by the current Krita Android toolchain.
  The upstream Android manual currently documents NDK r22b; check the
  dependency-management toolchain and CI configuration before changing it.
- Android SDK Platform 33, Platform Tools, and Build Tools 30.0.3 and 34.0.0.

The Gradle wrapper in `packaging/android/apk` downloads the Gradle version
required by this source tree; a separate system Gradle installation is not
needed.

The Android build also needs Krita's Android dependency set, including its Qt
Android build. Fetch and prepare those dependencies through
`krita-deps-management` and `krita-ci-utilities`; do not substitute an
arbitrary desktop Qt installation.

## 1. Set up the Android SDK and NDK

Install the Android command-line tools and the NDK using Google's official
Android Studio / command-line-tools downloads. Keep the SDK and NDK paths
consistent for every build. For example:

~~~bash
export ANDROID_ROOT="$HOME/Android"
export KDECI_ANDROID_SDK_ROOT="$ANDROID_ROOT/sdk"
export KDECI_ANDROID_NDK_ROOT="$ANDROID_ROOT/android-ndk-r22b"
export ANDROID_HOME="$KDECI_ANDROID_SDK_ROOT"
export PATH="$KDECI_ANDROID_SDK_ROOT/platform-tools:$KDECI_ANDROID_SDK_ROOT/cmdline-tools/latest/bin:$PATH"
~~~

Adjust the NDK directory if you extracted it somewhere else. Install the SDK
components and accept their licenses:

~~~bash
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" --licenses
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" platform-tools
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "platforms;android-33"
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "build-tools;30.0.3"
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "build-tools;34.0.0"
~~~

Do not use the NDK r18b / API 21 commands from the former README. The Android
minimum API level in the current Krita build documentation is 23. When the
upstream CI image or dependency manifest changes its pinned SDK/NDK versions,
follow those versions rather than mixing toolchains.

## 2. Fetch the Android build dependencies

Set the source and working directories. `REPO` must point to this
IllustrationS repository:

~~~bash
export REPO="$HOME/src/IllustrationS"
export WORKDIR="$HOME/IllustrationS-android-work"
mkdir -p "$WORKDIR"
~~~

Fetch the KDE dependency-management repositories alongside the source:

~~~bash
git clone https://invent.kde.org/packaging/krita-deps-management.git "$REPO/krita-deps-management"
git clone https://invent.kde.org/packaging/krita-ci-utilities.git "$REPO/krita-deps-management/ci-utilities"
~~~

Create a Python environment and install the dependency tooling:

~~~bash
python3 -m venv "$WORKDIR/PythonEnv"
source "$WORKDIR/PythonEnv/bin/activate"
python -m pip install --upgrade pip
python -m pip install -r "$REPO/krita-deps-management/requirements.txt"
~~~

Choose the target ABI, prepare the build environment, and fetch the matching
prebuilt dependency packages:

~~~bash
export KDECI_ANDROID_ABI=arm64-v8a

cd "$REPO"
python krita-deps-management/tools/setup-env.py \
    -v "$WORKDIR/PythonEnv" \
    --android-abi "$KDECI_ANDROID_ABI" \
    --root "$WORKDIR"

source "$WORKDIR/base-env"

python krita-deps-management/tools/generate-deps-file.py \
    -s krita-deps-management/latest/krita-deps.yml \
    -o .kde-ci.yml

python krita-deps-management/ci-utilities/run-ci-build.py \
    --project krita \
    --branch master \
    --platform "Android/$KDECI_ANDROID_ABI" \
    --only-env

source "$REPO/env"
~~~

The generated environment supplies the dependency paths and Android toolchain
settings expected by the build. Re-source `"$WORKDIR/base-env"` and
`"$REPO/env"` in a new terminal before continuing an existing build.

## 3. Configure and compile IllustrationS

Keep `_build` and `_install` directly inside the repository root. The APK
packaging scripts expect this layout.

~~~bash
mkdir -p "$REPO/_build"
cd "$REPO/_build"

cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DHIDE_SAFE_ASSERTS=OFF \
    -DBUILD_TESTING=OFF \
    -DCMAKE_INSTALL_PREFIX="$REPO/_install" \
    -DCMAKE_TOOLCHAIN_FILE="$REPO/krita-deps-management/tools/android-toolchain-krita.cmake" \
    -DANDROID_ENABLE_STDIO_FORWARDING=ON \
    "$REPO"

cmake --build . --target install --parallel 8
~~~

The custom toolchain reads the SDK/NDK environment variables prepared above.
The install prefix must match the location used by the Android dependency
environment. If your generated environment uses a different shared install
path, use that same path for `CMAKE_INSTALL_PREFIX` and packaging.

## 4. Build and install the APK

Build the Android package from the repository root:

~~~bash
cd "$REPO"
python build-tools/ci-scripts/build-android-package.py
~~~

The generated APK is placed in `_packaging/`. Connect an Android device with
USB debugging enabled, then install the generated APK:

~~~bash
adb devices
APK="$(find _packaging -maxdepth 1 -type f -name '*.apk' -print -quit)"
test -n "$APK" || { echo "No APK found in _packaging"; exit 1; }
adb install -r "$APK"
~~~

For an Android App Bundle (AAB), package the reusable artifacts first:

~~~bash
python build-tools/ci-scripts/build-android-package.py --archive-artifacts
python build-tools/ci-scripts/build-android-appbundle.py
~~~

The AAB is also placed in `_packaging/`.

## 5. Rebuild after source changes

With the environment variables loaded, rebuild and repackage:

~~~bash
cd "$REPO/_build"
cmake --build . --target install --parallel 8

cd "$REPO"
python build-tools/ci-scripts/build-android-package.py
~~~

Install the newly generated APK with `adb install -r`.

## Android memory defaults

Android builds use a more conservative starting profile than desktop builds:

- The tile-store memory budget defaults to 20% of physical system RAM instead
  of the desktop default of 50%. This is a tile-store budget, not a hard limit
  on the entire application process.
- Animation rendering defaults to one image clone to avoid multiplying
  document memory during parallel frame rendering.
- Automatic idle-time animation-cache generation is disabled by default.
  Animation playback and explicit rendering remain available; background
  cache generation can be enabled in Performance settings.

These are initial mobile defaults, not benchmarked guarantees for every device.
The Performance settings can still override the defaults, and Android may
terminate a process under system memory pressure before the tile-store limit
is reached.

## Android memory-pressure response and profiling

IllustrationS forwards Android low-memory notifications to the native tile
store. The request is handled by the tile-swapper worker rather than performing
the swap on Android's UI thread:

- A normal trim asks the tile store to move cold tile data toward 75% of its
  configured hard-limit target.
- A severe trim asks it to move cold tile data toward 50% of that target.
- The app does not close the document or intentionally discard layer or undo
  data. Tiles moved to the existing swap file are loaded again when needed.
- A trim can reclaim less than the requested amount when tiles are actively
  in use or the swap file cannot accept more data. This does not guarantee
  that Android will keep the process alive.

### Capture a device profile

Build and install an APK, connect the device with USB debugging enabled, and
open a representative drawing in IllustrationS. Keep that same document open
during the test. From the repository root, run the profiling helper in a
Linux/WSL shell:

~~~bash
# Release build:
bash packaging/android/profile-memory-pressure.sh org.krita

# Debug build:
bash packaging/android/profile-memory-pressure.sh org.krita.debug
~~~

The helper captures `dumpsys meminfo` at baseline and after synthetic
`RUNNING_LOW`, `RUNNING_CRITICAL`, `HIDDEN`, and `BACKGROUND` notifications.
It pauses before each notification so you can inspect the canvas and continue
when ready. It writes the snapshots to a timestamped text file in the current
directory. Nightly builds use `org.krita.next`; pass that ID instead.

Compare **TOTAL PSS**, **Native Heap**, and **Graphics** in each snapshot.
After each trim, verify that the open document still displays correctly and
that painting, undo/redo, panning, and zooming still work. Memory may rise
again as swapped tiles are needed by the canvas; that is expected. Repeat with
a small document first, then a larger multi-layer document. Synthetic
notifications are useful for exercising the callback, but they do not replace
testing under genuine device memory pressure.

The trim-level callbacks and their availability vary across Android versions.
See the [Android ComponentCallbacks2 reference](https://developer.android.com/reference/android/content/ComponentCallbacks2)
for the platform's current callback semantics.

## Debugging

Capture Android logs while launching the app:

~~~bash
adb logcat -c
adb logcat
~~~

Filter the output for `krita`, `Qt`, or `AndroidRuntime` when investigating
native crashes or Java-side exceptions. The build enables
`ANDROID_ENABLE_STDIO_FORWARDING` so native stdout/stderr can reach logcat.

## Sources of truth

This guide is adapted for IllustrationS from the current upstream Krita
Android build documentation and CI configuration:

- [Krita: Building for Android](https://docs.krita.org/en/untranslatable_pages/building/build_krita_for_android.html)
- [Krita Android CI configuration](https://github.com/KDE/krita/blob/master/build-tools/ci-scripts/android.yml)
- [Krita Android packaging script](https://github.com/KDE/krita/blob/master/build-tools/ci-scripts/build-android-package.py)
- [Krita dependency-management repository](https://invent.kde.org/packaging/krita-deps-management)

When a command here conflicts with the current `android.yml` or the
dependency-management toolchain, the CI configuration and toolchain are the
authoritative references.
