# RuntimeDlls.cmake -- not a dependency: on Windows an executable only starts
# when the DLLs it links (Slint's runtime) are found next to it or on PATH.
include_guard(GLOBAL)

# showcase_copy_runtime_dlls(<target>)
# Copies the DLLs <target> depends on next to it after every build.
# Does nothing on other platforms, where the build tree uses RPATH.
function(showcase_copy_runtime_dlls target)
    if(WIN32)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
            COMMAND_EXPAND_LISTS
        )
    endif()
endfunction()
