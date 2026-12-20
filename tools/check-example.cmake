# Checks that one file in examples/ stands on its own, as a copied snippet would.
#
#   cmake -DEXAMPLE=<file.slint> -DCOMPILER=<slint-compiler> -DWORK_DIR=<dir> -P tools/check-example.cmake
#
# The file may import only "std-widgets.slint" and font files. It must export
# at least one component, and its exported components must compile without
# errors or warnings when placed in a window, with no include or library paths.
# The images and fonts it loads must exist at the paths it gives.

foreach(variable EXAMPLE COMPILER WORK_DIR)
    if(NOT DEFINED ${variable})
        message(FATAL_ERROR "check-example.cmake: pass -D${variable}=...")
    endif()
endforeach()

file(READ "${EXAMPLE}" source)

# Imports of other .slint files would tie the snippet to this repository.
# Comments are dropped first, so prose that mentions imports doesn't count.
string(REGEX REPLACE "//[^\n]*" "" code "${source}")
string(REGEX MATCHALL "(^|\n)import[^;]*;" imports "${code}")
foreach(statement IN LISTS imports)
    if(statement MATCHES "\"([^\"]+)\"")
        set(target "${CMAKE_MATCH_1}")
        if(NOT target STREQUAL "std-widgets.slint" AND NOT target MATCHES "\\.(ttf|otf|ttc)$")
            message(FATAL_ERROR "${EXAMPLE}: imports \"${target}\"; examples may only import std-widgets.slint and fonts")
        endif()
    endif()
endforeach()

string(REGEX MATCHALL "(^|\n)export component [A-Za-z0-9_-]+" exported "${code}")
if(NOT exported)
    message(FATAL_ERROR "${EXAMPLE}: exports no component")
endif()
list(TRANSFORM exported REPLACE "^\n?export component " "")

# Top-level components (windows, dialogs, tray icons) can't be placed inside
# the check window: export them from it, which compiles them too.
string(REGEX MATCHALL "(^|\n)export component [A-Za-z0-9_-]+ inherits (Window|Dialog|SystemTrayIcon)" top_level "${code}")
list(TRANSFORM top_level REPLACE "^\n?export component ([A-Za-z0-9_-]+) inherits .*" "\\1")
list(REMOVE_ITEM exported ${top_level})
set(top_level_export "")
if(top_level)
    list(JOIN top_level ", " top_level_list)
    set(top_level_export "export { ${top_level_list} } from \"${EXAMPLE}\";\n")
endif()

get_filename_component(name "${EXAMPLE}" NAME_WE)
file(MAKE_DIRECTORY "${WORK_DIR}")
set(wrapper "${WORK_DIR}/${name}-window.slint")
set(import_line "")
set(instances "")
if(exported)
    list(JOIN exported ", " import_list)
    set(import_line "import { ${import_list} } from \"${EXAMPLE}\";\n")
    list(TRANSFORM exported APPEND " { }")
    list(JOIN exported "\n        " instances)
endif()
file(WRITE "${wrapper}"
    "${top_level_export}"
    "${import_line}"
    "export component CheckWindow inherits Window {\n"
    "    VerticalLayout {\n"
    "        ${instances}\n"
    "    }\n"
    "}\n")

execute_process(
    # Embedding the images and fonts makes a wrong path to them an error.
    COMMAND "${COMPILER}" "${wrapper}" --edition 1.19 --style fluent --embed-resources=embed-files
            -f cpp -o "${WORK_DIR}/${name}.h"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE output
)
if(NOT result EQUAL 0 OR output MATCHES "warning")
    message(FATAL_ERROR "${EXAMPLE} does not compile cleanly on its own:\n${output}")
endif()
