/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_ANDROID_DIAGNOSTICS_H
#define KIS_ANDROID_DIAGNOSTICS_H

/**
 * @brief Minimal Android device diagnostics entry point.
 *
 * This is a logging-only helper. It does not change rendering, layout or
 * memory behaviour. On non-Android platforms it is a no-op.
 */
class KisAndroidDiagnostics
{
public:
    static void logSystemInfo();
};

#endif // KIS_ANDROID_DIAGNOSTICS_H