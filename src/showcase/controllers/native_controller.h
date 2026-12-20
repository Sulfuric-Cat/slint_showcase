#pragma once

#include "app.h"

#include <slint.h>

#include <atomic>
#include <memory>
#include <string>
#include <thread>

namespace showcase {

/// Implements the globals of examples/cpp/: build information, a worker thread,
/// a slint::Timer, images made from pixel buffers and from bytes, and pure callbacks.
/// Each section of the constructor is headed by the example it implements.
class NativeController
{
public:
    NativeController(const slint::ComponentHandle<ui::AppWindow> &app, const std::string &backend_description);
    ~NativeController();

    NativeController(const NativeController &) = delete;
    NativeController &operator=(const NativeController &) = delete;

private:
    void start_work();
    void stop_work();
    void set_clock_running(bool running);

    slint::ComponentWeakHandle<ui::AppWindow> app_;
    std::thread worker_;
    std::shared_ptr<std::atomic<bool>> cancel_requested_;
    slint::Timer clock_;
    int clock_ticks_ = 0;
    int images_loaded_ = 0;
};

} // namespace showcase
