/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisAndroidDiagnostics.h"

#include <QDebug>

#ifdef Q_OS_ANDROID
#include <QFile>
#include <QGuiApplication>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QScreen>
#include <QSysInfo>

#include <GLES3/gl3.h>

#include <cstdlib>
#include <sys/resource.h>
#include <unistd.h>
#endif

void KisAndroidDiagnostics::logSystemInfo()
{
#ifdef Q_OS_ANDROID
    qInfo() << "IllustrationS Android diagnostics: start";

#if defined(__aarch64__)
    qInfo() << "ABI: arm64-v8a";
#elif defined(__arm__)
    qInfo() << "ABI: armeabi-v7a";
#elif defined(__x86_64__)
    qInfo() << "ABI: x86_64";
#elif defined(__i386__)
    qInfo() << "ABI: x86";
#else
    qInfo() << "ABI: unknown (" << QSysInfo::currentCpuArchitecture() << ")";
#endif

    if (QGuiApplication::primaryScreen()) {
        QScreen *screen = QGuiApplication::primaryScreen();
        qInfo() << "Window geometry:" << screen->geometry();
        qInfo() << "Available geometry:" << screen->availableGeometry();
        qInfo() << "Logical DPI:" << screen->logicalDotsPerInch();
        qInfo() << "Device pixel ratio:" << screen->devicePixelRatio();
    } else {
        qInfo() << "No primary screen available";
    }

    QOpenGLContext *context = QOpenGLContext::currentContext();
    if (context) {
        QOpenGLFunctions *functions = context->functions();
        if (functions) {
            qInfo() << "GL_VENDOR:" << reinterpret_cast<const char *>(functions->glGetString(GL_VENDOR));
            qInfo() << "GL_RENDERER:" << reinterpret_cast<const char *>(functions->glGetString(GL_RENDERER));
            qInfo() << "GL_VERSION:" << reinterpret_cast<const char *>(functions->glGetString(GL_VERSION));
        } else {
            qInfo() << "GL functions unavailable";
        }
    } else {
        qInfo() << "No current OpenGL context";
    }

    QFile statm("/proc/self/statm");
    if (statm.open(QIODevice::ReadOnly)) {
        const QByteArray data = statm.readAll();
        const QList<QByteArray> fields = data.split(' ');
        if (fields.size() >= 2) {
            bool okPages = false;
            bool okRss = false;
            const qulonglong totalPages = fields.at(0).toULongLong(&okPages);
            const qulonglong rssPages = fields.at(1).toULongLong(&okRss);
            if (okPages && okRss) {
                const long pageSize = sysconf(_SC_PAGESIZE);
                qInfo() << "Process statm pages: total=" << totalPages
                        << "rss=" << rssPages;
                if (pageSize > 0) {
                    qInfo() << "Process RSS bytes:" << (rssPages * static_cast<qulonglong>(pageSize))
                            << "pageSizeBytes:" << pageSize;
                } else {
                    qWarning() << "Could not determine system page size for RSS conversion";
                }
            }
        }
        statm.close();
    }

    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        qInfo() << "Max RSS (KB):" << usage.ru_maxrss;
    }

    qInfo() << "IllustrationS Android diagnostics: end";
#else
    qInfo() << "IllustrationS Android diagnostics: not available on this platform";
#endif
}