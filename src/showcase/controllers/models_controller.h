#pragma once

#include "app.h"

#include <slint.h>

#include <memory>

namespace showcase {

/// Backs the Models page: a to-do list seen through filter, sort, map and
/// reverse models, a custom lazy model, and a table sorted in C++.
class ModelsController
{
public:
    explicit ModelsController(const slint::ComponentHandle<ui::AppWindow> &app);
    ~ModelsController();

    ModelsController(const ModelsController &) = delete;
    ModelsController &operator=(const ModelsController &) = delete;

private:
    struct State;
    std::shared_ptr<State> state_;
};

} // namespace showcase
