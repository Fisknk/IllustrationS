# IllustrationS Android toolchain wrapper.
#
# KDE's dependency toolchain configures the Android NDK. NDK r27 does not
# default every application-built shared library to 16 KB ELF alignment, so
# append the Android-recommended linker flags after the NDK toolchain is loaded.
# This covers Krita's own shared libraries and loadable modules in addition to
# third-party dependencies built by krita-deps-management.

include("${CMAKE_CURRENT_LIST_DIR}/../../krita-deps-management/tools/android-toolchain-krita.cmake")

if (ANDROID AND CMAKE_ANDROID_NDK_VERSION VERSION_GREATER_EQUAL "27.0.0"\n    AND (ANDROID_ABI STREQUAL "arm64-v8a" OR CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a"))
    set(_illustrations_16k_linker_flags "-Wl,-z,max-page-size=16384 -Wl,-z,common-page-size=16384")

    foreach(_linker_flag_var
            CMAKE_EXE_LINKER_FLAGS
            CMAKE_SHARED_LINKER_FLAGS
            CMAKE_MODULE_LINKER_FLAGS)
        if (NOT "${${_linker_flag_var}}" MATCHES "-z,max-page-size=16384")
            string(APPEND ${_linker_flag_var} " ${_illustrations_16k_linker_flags}")
        endif()

        # Keep the flags in the cache so subdirectories and try_compile builds
        # inherit them instead of silently reverting to the NDK's 4 KB default.
        set(${_linker_flag_var} "${${_linker_flag_var}}" CACHE STRING
            "IllustrationS Android linker flags with 16 KB page alignment" FORCE)
    endforeach()

    message(STATUS "IllustrationS: enabling 16 KB ELF page alignment for arm64-v8a")
endif()
