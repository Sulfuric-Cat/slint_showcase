# Threads.cmake -- the platform's thread library, for the worker thread on the
# "C++ integration" page and the task queue of the GLFW platform.
#
# Provides:   Threads::Threads
include_guard(GLOBAL)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
