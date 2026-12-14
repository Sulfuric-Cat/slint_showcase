#pragma once

#include "app.h"

#include <slint.h>

#include <memory>

namespace showcase {

/// Backs the Run-time playground page with slint::interpreter. When Slint was
/// built without the interpreter, the page is told that it is unavailable.
class PlaygroundController
{
public:
    explicit PlaygroundController(const slint::ComponentHandle<ui::AppWindow> &app);
    ~PlaygroundController();

    PlaygroundController(const PlaygroundController &) = delete;
    PlaygroundController &operator=(const PlaygroundController &) = delete;

private:
    struct State;
    std::shared_ptr<State> state_;
};

} // namespace showcase
