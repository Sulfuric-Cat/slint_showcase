#pragma once

#include "showcase/core/options.h"

#include <optional>
#include <string>

namespace showcase {

/// What select_backend() ended up with.
struct BackendInfo
{
    /// Human readable, shown on the Home and C++ integration pages.
    std::string description = "Slint default";
    /// True when the GLFW platform replaces Slint's own backends.
    bool custom_platform = false;
};

/// Activates the windowing backend and renderer for `choice`.
/// Call once, before the first component is created.
/// Returns nullopt and an explanation in `error` when the choice is not
/// available in this build or on this machine.
[[nodiscard]] std::optional<BackendInfo> select_backend(core::BackendChoice choice, std::string &error);

} // namespace showcase
