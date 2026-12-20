#pragma once

#include "app.h"

#include <slint.h>

#include <memory>

namespace showcase {

/// Implements the TodoStore global of examples/models/todo-list.slint (a to-do list
/// seen through filter, sort, map and reverse models) and the TableStore global of
/// examples/models/table-and-custom-model.slint (a table sorted in C++ and a custom lazy model).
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
