# IllustrationS

**A standalone drawing and illustration app built on Krita's painting technology.**

IllustrationS is an independent drawing application project focused on creating a dedicated, touch-friendly illustration experience, with Android as a key target. It uses the Krita codebase as its technical foundation while developing its own app identity, interface, and workflows.

The goal is not simply to place the desktop Krita interface on a phone unchanged. IllustrationS aims to make drawing and illustration feel natural on a smaller, touch-first device while benefiting from the depth of Krita's established painting technology.

## What IllustrationS is

- **A standalone app.** IllustrationS is intended to be useful on its own. It does not require LizStudio or another application to run.
- **Krita-based.** Krita's painting technology and source code provide the foundation for its drawing capabilities.
- **Designed around its own experience.** The interface and workflows are being shaped for IllustrationS rather than treating it as an unchanged copy of desktop Krita.
- **Built for illustration.** The project is focused on drawing and artwork creation, with a mobile-friendly workflow as a major direction.

IllustrationS is an independent project based on Krita; it is not an official KDE or Krita release.

## Relationship with LizStudio

IllustrationS and [LizStudio](https://github.com/Fisknk/AnimationStudioLiz) are **separate applications** with different jobs:

- **IllustrationS** is for drawing and illustration.
- **LizStudio** is for animation and production.

They are intended to share a document format and support selected compatibility features so artwork and compatible assets can move between the two applications more easily.

That compatibility does not make them one application. Each project should remain independently usable, and neither should require the other to function.

## Project direction

The project is being developed around a few central ideas:

- Keep Krita's painting technology as the foundation instead of creating a new drawing engine from scratch.
- Build an interface and workflow suited to touch-first drawing.
- Keep IllustrationS useful as a standalone illustration application.
- Develop a shared document format and compatibility features that allow IllustrationS and LizStudio to exchange supported work.

These are project goals. They should not be read as a claim that every planned feature or compatibility workflow is already implemented.

## Current development status

This repository currently starts from a snapshot of the Krita source code. IllustrationS-specific development is at an early stage, so the repository should be treated as a development project rather than a finished, stable Android app.

The presence of inherited Krita code does not mean that the final IllustrationS interface, Android experience, or LizStudio compatibility features are complete.

## Building and development

The source tree inherits Krita's CMake-based build system. Android builds use
Krita's Android toolchain and packaging scripts.

- [IllustrationS Android implementation plan](docs/IMPLEMENTATION_PLAN.md)
- [IllustrationS Android build instructions](README.android.md)
- [Project roadmap](ROADMAP.md)
- [Style tool guide and brush naming map](STYLE_TOOL_GUIDE.md)
- [Android phone interface design](ANDROID_UI_DESIGN.md)
- [Krita feature-to-phone UI map](ANDROID_FEATURE_UI_MAP.md)
- [IllustrationS branding](docs/BRANDING.md)
- [Reference Board and canvas overlay design](REFERENCE_BOARD_DESIGN.md)
- [Android implementation readiness and source integration plan](IMPLEMENTATION_READINESS.md)
- [Krita-specific feature preservation audit](KRITA_FEATURE_COVERAGE_AUDIT.md)
- [Krita build instructions](https://docs.krita.org/en/untranslatable_pages/building_krita.html)
- [Krita development documentation](https://docs.krita.org/en/untranslatable_pages.html)
- [Repository coding notes](HACKING)

The Android guide documents the currently supported Linux-host workflow and
explains how to build an APK or Android App Bundle.

## Upstream project and licensing

IllustrationS is based on [Krita](https://krita.org/), whose upstream development takes place on [KDE Invent](https://invent.kde.org/graphics/krita).

This repository contains code originating from Krita and retains its existing copyright and license notices. Check [COPYING](COPYING) and the SPDX/license header in each source file for the terms that apply. Preserve those notices when modifying or redistributing the code.

---

IllustrationS is an independent drawing app with a Krita foundation and a compatibility relationship with LizStudio—not a mode, plugin, or required companion for LizStudio.
