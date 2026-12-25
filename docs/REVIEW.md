# Hard review of IllustrationS changes

Fixed:
- KisPortraitWorkspace.cpp had a stray duplicate function body at end of file. Removed.
- KisMorePanel, KisCanvasAidsPanel and KisPortraitUtilityStrip used KisActionCollection; changed to KisKActionCollection and added kactioncollection.h.
- KisPortraitWorkspace overlay geometry now tracks canvas host resize/layout/show.
- Action ids for selection modes corrected.

Still only checkable by a compiler:
- All includes and signatures in the new Android files.
- Qt signal/slot connections and overrides.
- CMake source list correctness.

No build or device test was run.