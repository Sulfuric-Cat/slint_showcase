#include <catch2/catch_session.hpp>

#include <slint-testing.h>

int main(int argc, char **argv)
{
    // Selects Slint's headless testing backend: no display is needed, and time
    // only advances when a test says so. Must happen before any component exists.
    slint::testing::init();
    return Catch::Session().run(argc, argv);
}
