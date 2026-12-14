#include "showcase/controllers/playground_controller.h"

#include <span>
#include <string>
#include <string_view>
#include <vector>

#if defined(SLINT_FEATURE_INTERPRETER)
#    include <slint-interpreter.h>
#endif

namespace showcase {

#if defined(SLINT_FEATURE_INTERPRETER)

namespace {

namespace interpreter = slint::interpreter;

const char *type_name(interpreter::ValueType type)
{
    switch (type) {
    case interpreter::ValueType::Void:
        return "void";
    case interpreter::ValueType::Number:
        return "number";
    case interpreter::ValueType::String:
        return "string";
    case interpreter::ValueType::Bool:
        return "bool";
    case interpreter::ValueType::Model:
        return "model";
    case interpreter::ValueType::Struct:
        return "struct";
    case interpreter::ValueType::Brush:
        return "brush";
    case interpreter::ValueType::Image:
        return "image";
    default:
        return "other";
    }
}

std::shared_ptr<slint::Model<slint::SharedString>> to_model(std::vector<slint::SharedString> lines)
{
    return std::make_shared<slint::VectorModel<slint::SharedString>>(std::move(lines));
}

} // namespace

struct PlaygroundController::State
{
    slint::ComponentWeakHandle<ui::AppWindow> app;
    // The running preview, if any.
    std::optional<slint::ComponentHandle<interpreter::ComponentInstance>> preview;

    void close_preview()
    {
        if (preview)
            (*preview)->hide();
        preview.reset();
        if (const auto locked = app.lock())
            (*locked)->global<ui::Playground>().set_compiled(false);
    }

    void compile(std::string_view source)
    {
        const auto locked = app.lock();
        if (!locked)
            return;
        const auto &playground = (*locked)->global<ui::Playground>();
        close_preview();

        interpreter::ComponentCompiler compiler;
        // The path is only used in diagnostics and to resolve relative imports.
        const auto definition = compiler.build_from_source(source, "playground.slint");

        std::vector<slint::SharedString> diagnostics;
        for (const interpreter::Diagnostic &diagnostic : compiler.diagnostics()) {
            const char *level = diagnostic.level == interpreter::DiagnosticLevel::Error ? "error"
                    : diagnostic.level == interpreter::DiagnosticLevel::Warning ? "warning"
                                                                               : "note";
            // The page colours lines by this leading word.
            diagnostics.emplace_back(std::string(level) + " " + std::to_string(diagnostic.line) + ":"
                                     + std::to_string(diagnostic.column) + "  "
                                     + std::string(std::string_view(diagnostic.message)));
        }
        playground.set_diagnostics(to_model(std::move(diagnostics)));

        if (!definition) {
            playground.set_members(to_model({}));
            playground.set_status("The source has errors.");
            return;
        }

        // Reflection: what does the compiled component expose?
        std::vector<slint::SharedString> members;
        for (const interpreter::PropertyDescriptor &property : definition->properties()) {
            members.emplace_back("property " + std::string(std::string_view(property.property_name)) + ": "
                                 + type_name(property.property_type));
        }
        for (const slint::SharedString &callback : definition->callbacks())
            members.emplace_back("callback " + std::string(std::string_view(callback)));
        for (const slint::SharedString &function : definition->functions())
            members.emplace_back("function " + std::string(std::string_view(function)));
        playground.set_members(to_model(std::move(members)));

        auto instance = definition->create();
        // Callbacks receive and return dynamically typed Values.
        instance->set_callback("pressed", [weak = app](std::span<const interpreter::Value> arguments) {
            if (const auto window = weak.lock()) {
                const double count = arguments.empty() ? 0.0 : arguments[0].to_number().value_or(0.0);
                (*window)->global<ui::Playground>().set_last_callback(
                        slint::SharedString("pressed(" + std::to_string(static_cast<int>(count)) + ")"));
            }
            return interpreter::Value();
        });
        instance->show();
        preview = std::move(instance);

        playground.set_compiled(true);
        playground.set_status(slint::SharedString("Compiled “" + std::string(std::string_view(definition->name()))
                                                  + "” and opened it in its own window."));
    }
};

PlaygroundController::PlaygroundController(const slint::ComponentHandle<ui::AppWindow> &app)
    : state_(std::make_shared<State>())
{
    state_->app = slint::ComponentWeakHandle<ui::AppWindow>(app);
    const std::weak_ptr<State> weak = state_;
    const auto &playground = app->global<ui::Playground>();

    playground.set_available(true);
    playground.on_compile([weak](const slint::SharedString &source) {
        if (const auto state = weak.lock())
            state->compile(std::string_view(source));
    });
    playground.on_close_preview([weak] {
        if (const auto state = weak.lock())
            state->close_preview();
    });
    playground.on_set_greeting([weak](const slint::SharedString &text) {
        const auto state = weak.lock();
        if (!state || !state->preview)
            return;
        // Returns false when the component has no such property or the type does not fit.
        if (!(*state->preview)->set_property("greeting", interpreter::Value(text))) {
            if (const auto window = state->app.lock())
                (*window)->global<ui::Playground>().set_status("The component has no string property “greeting”.");
        }
    });
}

PlaygroundController::~PlaygroundController()
{
    if (state_->preview)
        (*state_->preview)->hide();
}

#else // !SLINT_FEATURE_INTERPRETER

struct PlaygroundController::State
{
};

PlaygroundController::PlaygroundController(const slint::ComponentHandle<ui::AppWindow> &app)
    : state_(std::make_shared<State>())
{
    const auto &playground = app->global<ui::Playground>();
    playground.set_available(false);
    playground.set_status("Slint was built without SLINT_FEATURE_INTERPRETER.");
}

PlaygroundController::~PlaygroundController() = default;

#endif

} // namespace showcase
