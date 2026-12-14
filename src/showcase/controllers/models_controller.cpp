#include "showcase/controllers/models_controller.h"

#include "showcase/core/text.h"

#include <array>
#include <cstdio>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace showcase {

namespace {

using TableRow = std::shared_ptr<slint::Model<slint::StandardListViewItem>>;

/// The source of truth for the to-do list. It tells the controller about edits
/// that arrive from the UI through set_row_data(), such as ticking a check box.
class TodoModel final : public slint::VectorModel<ui::TodoItem>
{
public:
    using slint::VectorModel<ui::TodoItem>::VectorModel;

    std::function<void()> edited;

    void set_row_data(size_t row, const ui::TodoItem &item) override
    {
        slint::VectorModel<ui::TodoItem>::set_row_data(row, item);
        if (edited)
            edited();
    }
};

/// A model that owns no data: a million rows, each computed when a view asks
/// for it. ListView only asks for the rows it shows.
class CollatzModel final : public slint::Model<slint::SharedString>
{
public:
    size_t row_count() const override { return 1'000'000; }

    std::optional<slint::SharedString> row_data(size_t row) const override
    {
        if (row >= row_count())
            return std::nullopt;
        const auto n = static_cast<unsigned long long>(row) + 1;
        std::array<char, 64> line {};
        std::snprintf(line.data(), line.size(), "n = %7llu   Collatz steps: %3d", n, core::collatz_steps(n));
        return slint::SharedString(line.data());
    }
};

TableRow make_row(std::initializer_list<const char *> cells)
{
    std::vector<slint::StandardListViewItem> items;
    for (const char *cell : cells)
        items.push_back(slint::StandardListViewItem { slint::SharedString(cell) });
    return std::make_shared<slint::VectorModel<slint::StandardListViewItem>>(std::move(items));
}

std::string cell_text(const TableRow &row, int column)
{
    if (const auto cell = row->row_data(static_cast<size_t>(column)))
        return std::string(std::string_view(cell->text));
    return {};
}

} // namespace

struct ModelsController::State
{
    slint::ComponentWeakHandle<ui::AppWindow> app;

    // To-do list: source -> filter -> sort, plus two more views of the source.
    std::shared_ptr<TodoModel> todos;
    std::shared_ptr<slint::FilterModel<ui::TodoItem>> filtered;
    std::shared_ptr<slint::SortModel<ui::TodoItem>> sorted;
    std::string filter_text;
    bool hide_done = false;
    bool by_priority = true;

    // Table.
    std::shared_ptr<slint::SortModel<TableRow>> sorted_rows;
    // -1: not sorted, the rows keep the order of the source model.
    int sort_column = -1;
    bool sort_ascending = true;

    void update_counts() const
    {
        const auto locked = app.lock();
        if (!locked)
            return;
        int open = 0;
        const auto count = todos->row_count();
        for (size_t row = 0; row < count; ++row) {
            if (const auto item = todos->row_data(row); item && !item->done)
                ++open;
        }
        const auto &store = (*locked)->global<ui::TodoStore>();
        store.set_total(static_cast<int>(count));
        store.set_open(open);
    }

    /// Re-reads the criteria from the UI and re-applies the proxy models.
    void apply_criteria()
    {
        const auto locked = app.lock();
        if (!locked)
            return;
        const auto &store = (*locked)->global<ui::TodoStore>();
        filter_text = std::string(std::string_view(store.get_filter_text()));
        hide_done = store.get_hide_done();
        by_priority = store.get_by_priority();

        // The predicates read this state, so the proxies have to be told to start over.
        filtered->reset();
        sorted->reset();
        if (by_priority)
            store.set_items(sorted);
        else
            store.set_items(filtered);
    }

    /// Maps a row of the list the user sees to a row of the source model,
    /// or returns -1 when the list has no such row.
    [[nodiscard]] int source_row(int visible_row) const
    {
        // The proxy models do not check the rows they are asked to map.
        if (visible_row < 0 || static_cast<size_t>(visible_row) >= filtered->row_count())
            return -1;
        const int filtered_row = by_priority ? sorted->unsorted_row(visible_row) : visible_row;
        return filtered->unfiltered_row(filtered_row);
    }
};

ModelsController::ModelsController(const slint::ComponentHandle<ui::AppWindow> &app)
    : state_(std::make_shared<State>())
{
    state_->app = slint::ComponentWeakHandle<ui::AppWindow>(app);
    // The callbacks below capture a weak pointer: the models hold the lambdas,
    // and the state holds the models.
    const std::weak_ptr<State> weak = state_;

    // --- To-do list ---------------------------------------------------------------
    state_->todos = std::make_shared<TodoModel>(std::vector<ui::TodoItem> {
            { "Read the Slint documentation", true, 2 },
            { "Sketch the user interface", true, 1 },
            { "Write the business logic in C++", false, 1 },
            { "Connect models to views", false, 2 },
            { "Translate the application", false, 3 },
            { "Ship it", false, 3 },
    });
    state_->todos->edited = [weak] {
        if (const auto state = weak.lock())
            state->update_counts();
    };

    state_->filtered =
            std::make_shared<slint::FilterModel<ui::TodoItem>>(state_->todos, [weak](const ui::TodoItem &item) {
                const auto state = weak.lock();
                if (!state)
                    return true;
                if (state->hide_done && item.done)
                    return false;
                return core::contains_ignore_case(std::string_view(item.title), state->filter_text);
            });

    state_->sorted = std::make_shared<slint::SortModel<ui::TodoItem>>(
            state_->filtered, [](const ui::TodoItem &a, const ui::TodoItem &b) {
                if (a.priority != b.priority)
                    return a.priority < b.priority;
                return core::natural_less(std::string_view(a.title), std::string_view(b.title));
            });

    const auto &todo_store = app->global<ui::TodoStore>();
    todo_store.set_shouted(std::make_shared<slint::MapModel<ui::TodoItem, slint::SharedString>>(
            state_->todos, [](const ui::TodoItem &item) {
                return slint::SharedString(core::to_upper_ascii(std::string_view(item.title)));
            }));
    todo_store.set_newest_first(std::make_shared<slint::ReverseModel<ui::TodoItem>>(state_->todos));

    todo_store.on_add([weak](const slint::SharedString &title, int priority) {
        if (const auto state = weak.lock()) {
            state->todos->push_back(ui::TodoItem { title, false, priority });
            state->update_counts();
        }
    });
    todo_store.on_remove([weak](int visible_row) {
        if (const auto state = weak.lock()) {
            const int row = state->source_row(visible_row);
            if (row >= 0 && static_cast<size_t>(row) < state->todos->row_count()) {
                state->todos->erase(static_cast<size_t>(row));
                state->update_counts();
            }
        }
    });
    todo_store.on_clear_done([weak] {
        if (const auto state = weak.lock()) {
            for (size_t row = state->todos->row_count(); row-- > 0;) {
                if (const auto item = state->todos->row_data(row); item && item->done)
                    state->todos->erase(row);
            }
            state->update_counts();
        }
    });
    todo_store.on_criteria_changed([weak] {
        if (const auto state = weak.lock())
            state->apply_criteria();
    });

    state_->apply_criteria();
    state_->update_counts();

    // --- Table --------------------------------------------------------------------
    auto rows = std::make_shared<slint::VectorModel<TableRow>>(std::vector<TableRow> {
            make_row({ "Mercury", "4879", "4222.6", "88" }),
            make_row({ "Venus", "12104", "2802", "224.7" }),
            make_row({ "Earth", "12756", "24", "365.2" }),
            make_row({ "Mars", "6792", "24.7", "687" }),
            make_row({ "Jupiter", "142984", "9.9", "4331" }),
            make_row({ "Saturn", "120536", "10.7", "10747" }),
            make_row({ "Uranus", "51118", "17.2", "30589" }),
            make_row({ "Neptune", "49528", "16.1", "59800" }),
    });
    state_->sorted_rows = std::make_shared<slint::SortModel<TableRow>>(rows, [weak](const TableRow &a, const TableRow &b) {
        const auto state = weak.lock();
        if (!state || state->sort_column < 0)
            return false;
        const std::string left = cell_text(a, state->sort_column);
        const std::string right = cell_text(b, state->sort_column);
        return state->sort_ascending ? core::natural_less(left, right) : core::natural_less(right, left);
    });

    const auto &table_store = app->global<ui::TableStore>();
    table_store.set_rows(state_->sorted_rows);
    table_store.set_lazy_rows(std::make_shared<CollatzModel>());
    table_store.on_sort([weak](int column, bool ascending) {
        if (const auto state = weak.lock()) {
            state->sort_column = column;
            state->sort_ascending = ascending;
            state->sorted_rows->reset();
        }
    });
}

ModelsController::~ModelsController() = default;

} // namespace showcase
