#pragma once

#include "app.h"

#include <slint.h>

#include <memory>

namespace showcase {

/// Implements the Playground global of examples/playground/interpreter.slint with
/// slint::interpreter. When Slint was built without the interpreter, the example
/// is told that it is unavailable.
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
