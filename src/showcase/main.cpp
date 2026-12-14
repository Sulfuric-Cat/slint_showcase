#include "showcase/app/application.h"
#include "showcase/app/backend.h"
#include "showcase/core/options.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>
#include <vector>

int main(int argc, char **argv)
{
    const std::string_view program = argc > 0 ? argv[0] : "showcase";
    const std::vector<std::string_view> arguments(argv + std::min(argc, 1), argv + argc);

    const showcase::core::Options options = showcase::core::parse_options(arguments);
    if (options.show_help) {
        std::fputs(showcase::core::usage(program).c_str(), stdout);
        return EXIT_SUCCESS;
    }
    if (!options.error.empty()) {
        std::fprintf(stderr, "%s\n\n%s", options.error.c_str(), showcase::core::usage(program).c_str());
        return EXIT_FAILURE;
    }

    // The backend has to be chosen before the first component exists.
    std::string error;
    const auto backend = showcase::select_backend(options.backend, error);
    if (!backend) {
        std::fprintf(stderr, "Cannot use the '%s' backend: %s\n",
                     std::string(showcase::core::to_string(options.backend)).c_str(), error.c_str());
        return EXIT_FAILURE;
    }

    showcase::Application application(options, *backend);
    application.run();
    return EXIT_SUCCESS;
}
