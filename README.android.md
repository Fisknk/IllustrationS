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

## Prerequisites and pinned Android toolchains

The native CMake/dependency build and the Gradle APK packaging step have
separate Android toolchain configuration. Do not replace one version with
the other.

| Part | Current repository / CI setting |
|---|---|
| Host | Linux x86_64; CI image `krita-android-sdk36-2204` |
| Java | JDK 17 |
| Python | Python 3.10+ |
| CMake | 3.31.10 (dependency recipes require at least 3.29) |
| Meson | 1.12.1 (dependency recipes require at least 1.1.0) |
| Android NDK (native build and Gradle packaging) | NDK r27d (27.3.13750724) |
| Gradle wrapper | Gradle 8.13 |
| Android Gradle Plugin | 8.12.0 |
| Gradle packaging Build Tools | 36.0.0 |
| Android target SDK | 36 |
| Android minimum SDK in Gradle | 24 |
| Primary ABI | `arm64-v8a` |

The CI image is named `krita-android-sdk36-2204`. The Gradle project reads
`compileSdk` from `androidCompileSdkVersion`, which is not declared directly
in the checked-in `build.gradle`; it is supplied by the generated Android
packaging project/tooling. Confirm that generated value in
`_build/krita_build_apk` during a real packaging run before changing the
compile SDK.

The native CMake build and generated Gradle package both use NDK
27.3.13750724 (r27d) in the current Android build configuration. Install this
one NDK revision and keep `KDECI_ANDROID_NDK_ROOT` pointed at it for both
stages. The Gradle project also uses Build Tools 36.0.0, target SDK 36 and
minimum SDK 24. Older NDK r22b guidance from older Krita builds does not match
the current Android CI/dependency setup used here.

The Gradle wrapper in `packaging/android/apk` downloads Gradle 8.13, so a
separate system Gradle installation is not needed. The Android build also
needs Krita's Qt/Android dependency set. Fetch and prepare it through
`krita-deps-management` and `krita-ci-utilities`; do not substitute an
arbitrary desktop Qt installation.

## 1. Set up the Android SDK and NDK

Install the host build tools as well as the Android command-line tools.
Ubuntu 22.04's packaged CMake is too old for the current dependency recipes,
so install the pinned CMake and Meson versions used by CI:

~~~bash
python3 -m pip install "cmake==3.31.10" "meson==1.12.1"
cmake --version
meson --version
~~~

Install the Android command-line tools and SDK components using Google's
official Android Studio / command-line-tools downloads. Keep the SDK location
consistent for every build:

~~~bash
export ANDROID_ROOT="$HOME/Android"
export KDECI_ANDROID_SDK_ROOT="$ANDROID_ROOT/sdk"
export ANDROID_HOME="$KDECI_ANDROID_SDK_ROOT"
export PATH="$KDECI_ANDROID_SDK_ROOT/platform-tools:$KDECI_ANDROID_SDK_ROOT/cmdline-tools/latest/bin:$PATH"
~~~

Install the SDK platform and packaging tools used by the current CI/Gradle
configuration, plus the NDK revision used by both native compilation and
Gradle packaging:

~~~bash
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" --licenses
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" platform-tools
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "platforms;android-36"
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "build-tools;36.0.0"
sdkmanager --sdk_root="$KDECI_ANDROID_SDK_ROOT" "ndk;27.3.13750724"
~~~

For both the native CMake/dependency stage and Gradle packaging, set
`KDECI_ANDROID_NDK_ROOT` to the SDK side-by-side installation at
`$KDECI_ANDROID_SDK_ROOT/ndk/27.3.13750724`. The GitHub Actions workflow
exports this same path before compilation and packaging.

The checked-in Android manifest declares an OpenGL ES 3.0 minimum and the
Gradle package configuration currently declares `minSdkVersion 24`. Do not
use the old NDK r18b / Android API 21 commands from the former README. When
the CI image, dependency-management manifest or Gradle packaging project
changes, update this matrix from the generated configuration and CI rather
than copying versions from an unrelated Krita release or the online manual.

## 2. Fetch the Android build dependencies

Set the source and working directories. `REPO` must point to this
IllustrationS repository:

~~~bash
export REPO="$HOME/src/IllustrationS"
export WORKDIR="$HOME/IllustrationS-android-work"
mkdir -p "$WORKDIR/krita"
export KDECI_WORKDIR_PATH="$WORKDIR"
export KDECI_SHARED_INSTALL_PATH="$KDECI_WORKDIR_PATH/krita/_install"
~~~

Fetch the official KDE GitHub mirrors alongside the source. Explicitly use
the `master` branches: the mirrors may have a different default branch.

~~~bash
git clone --depth 1 --branch master https://github.com/KDE/krita-deps-management.git "$REPO/krita-deps-management"
git clone --depth 1 --branch master https://github.com/KDE/krita-ci-utilities.git "$REPO/krita-deps-management/ci-utilities"
~~~

Create a Python environment and install the dependency tooling:

~~~
python3 -m venv "$WORKDIR/PythonEnv"
source "$WORKDIR/PythonEnv/bin/activate"
python -m pip install --upgrade pip
python -m pip install -r "$REPO/krita-deps-management/requirements.txt"
~~~

Choose the target ABI and prepare a shared install prefix. This build route
compiles the dependencies from their source recipes instead of downloading
prebuilt packages from KDE's GitLab package registry. It is slower, but does
not require access to that registry.

~~~
export KDECI_ANDROID_ABI=arm64-v8a
cd "$REPO"

python krita-deps-management/tools/setup-env.py \
    -v "$WORKDIR/PythonEnv" \
    --android-abi "$KDECI_ANDROID_ABI" \
    --root "$WORKDIR" \
    --shared-install "$KDECI_SHARED_INSTALL_PATH"

set +u
source "$WORKDIR/base-env"
unset KDECI_GLOBAL_CONFIG_OVERRIDE_PATH

python krita-deps-management/tools/generate-deps-file.py \
    -s krita-deps-management/latest/krita-deps.yml \
    -o .kde-ci.yml

# Both flags are required to bypass Package.Registry initialization.
# --only-env by itself still attempts to contact KDE's GitLab package registry.
python krita-deps-management/ci-utilities/run-ci-build.py \
    --project krita \
    --branch master \
    --platform "Android/$KDECI_ANDROID_ABI" \
    --only-env --only-build --skip-dependencies-fetch --env "$REPO/env"

# Qt source compatibility note:
# The pinned KDE ext_qt recipe references invent.kde.org/szaman/qt5.git,
# which returns HTTP 403 from GitHub-hosted runners. The Android workflow
# redirects it to the public qt/qt5 GitHub superproject at Qt 5.15.19
# (dc2ac680fa9d0ef7b0d9520859593d13951bedea), and keeps the required
# NDK ranlib, 16 KB alignment and QtDeclarative patches. Apply the same
# ext_qt recipe and patch-file adjustments before this manual seeding step.
export CMAKE_TOOLCHAIN_FILE="$REPO/krita-deps-management/tools/android-toolchain.cmake"
python krita-deps-management/tools/concatenate-files.py \
    -i krita-deps-management/latest/deps-build-tools.yml \
    -i krita-deps-management/latest/krita-deps.yml \
    -o krita-deps-management/all-deps-to-build.yml

cd "$REPO/krita-deps-management"

# Use the dependency manager's stage-aware aggregate targets. This prevents
# ExternalProject recipes from installing directly into the shared prefix
# during the build phase and lets the CI helper capture their files via DESTDIR.
export KDECI_BUILD_TARGET=ext_build
export KDECI_INSTALL_TARGET=ext_install
python ci-utilities/seed-package-registry.py \
    --platform "Android/$KDECI_ANDROID_ABI" \
    --seed-file all-deps-to-build.yml \
    --skip-dependencies-fetch
unset KDECI_BUILD_TARGET KDECI_INSTALL_TARGET

unset CMAKE_TOOLCHAIN_FILE
cd "$REPO"
source "$REPO/env"
~~~

The dependency build downloads upstream source archives and compiles them
locally into `$KDECI_SHARED_INSTALL_PATH`, outside the source checkout. Keep
`$WORKDIR/cache/downloads` between runs to avoid downloading the same source
archives again. The generated `$REPO/env` supplies the paths needed by the
IllustrationS CMake build and APK packaging step.

## 3. Configure and compile IllustrationS

Keep the Android build and install directories outside the source checkout.
KDE's Android CI does this because Qt's `androiddeployqt` can skip QML modules
when the shared `_install` prefix is beside the source tree. The package script
uses `KDECI_WORKDIR_PATH` and `KDECI_SHARED_INSTALL_PATH` to find these
external directories.

~~~bash
mkdir -p "$KDECI_WORKDIR_PATH/krita/_build"
cd "$KDECI_WORKDIR_PATH/krita/_build"

cmake -DCMAKE_BUILD_TYPE=Debug \
    -DHIDE_SAFE_ASSERTS=OFF \
    -DBUILD_TESTING=OFF \
    -DCMAKE_INSTALL_PREFIX="$KDECI_SHARED_INSTALL_PATH" \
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
cd "$KDECI_WORKDIR_PATH/krita/_build"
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
bash packaging/android/profile-memory-pressure.sh com.fisknk.illustrations

# Debug build:
bash packaging/android/profile-memory-pressure.sh com.fisknk.illustrations.debug
~~~

The helper captures `dumpsys meminfo` at baseline and after synthetic
`RUNNING_LOW`, `RUNNING_CRITICAL`, `HIDDEN`, and `BACKGROUND` notifications.
It pauses before each notification so you can inspect the canvas and continue
when ready. It writes the snapshots to a timestamped text file in the current
directory. Nightly builds use `com.fisknk.illustrations.next`; pass that ID instead.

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

## Release APK signing

Debug APKs use Gradle's standard debug signing and need no extra setup. Release
APKs are signed with your own upload key; the workflow stops before compilation
if the signing key is missing instead of producing an unsigned release APK.

Create a keystore locally with the JDK's `keytool`:

~~~powershell
keytool -genkeypair -v -storetype PKCS12 -keystore illustrations-release.p12 -alias illustrations-release -keyalg RSA -keysize 2048 -validity 10000
[Convert]::ToBase64String([System.IO.File]::ReadAllBytes(".\illustrations-release.p12")) | Set-Clipboard
~~~

In GitHub, open **Settings → Secrets and variables → Actions** and add these
repository secrets:

- `ANDROID_KEYSTORE_BASE64`: the Base64 text copied by the PowerShell command.
- `ANDROID_KEYSTORE_PASSWORD`: the keystore password.
- `ANDROID_KEY_ALIAS`: `illustrations-release` (or the alias you chose).
- `ANDROID_KEY_PASSWORD`: the key password.

Keep the `.p12` file and its passwords private, back up the keystore securely,
and never commit it to the repository. Losing the signing key can prevent
updating installations signed with it.

The Release application ID is `com.fisknk.illustrations`; Debug uses
`com.fisknk.illustrations.debug`. They install side-by-side and use different
signing keys.

## GitHub Actions build

Run **IllustrationS Android Build** from the Actions tab and choose **Run workflow**.
**Debug is the default and is the recommended option for installing and testing
the app on a device**; it uses Android's standard debug signing and needs no
repository secrets. Choose Release only after configuring all four signing
secrets above. Release uses the persistent keystore so future updates can be
signed with the same key. The APK is uploaded as an artifact, and a successful
signed Release build on `main` is also attached to the requested GitHub
release tag.


