# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build System

- **CMake 4.0+** with **Ninja** or **Makefiles**, C++20 standard.
- **CLion** handles configuration automatically. Open the project root.
- Build output: `cmake-build-debug/`

```bash
# Manual configure + build
cmake -B cmake-build-debug -G Ninja && cmake --build cmake-build-debug

# Build only (after configuration)
cmake --build cmake-build-debug
```

`CMakeLists.txt` defines `STUDENTS_PATH` (absolute path to `students.txt`) and includes `${CMAKE_SOURCE_DIR}/Views` in header search paths.

## Architecture

This is a **student information management system** using a lightweight MVC pattern. All real logic lives in headers; `.cpp` files are empty stubs (single-`#include` placeholders from CLion).

### Router (Controller)

`Router.h` / `Router.cpp` — the central event loop. No `ViewController` layer exists.

- **Routing**: `std::vector<std::unique_ptr<View>> routes` — index **is** the route code.
  - `0` = main menu, `1` = show all, `2` = add, `3` = edit, `4` = delete, `5` = sort by height, `-1` = exit.
  - `registerRoutes()` calls `routes.resize(N)` then `routes[i] = std::make_unique<ViewType>(db)` — explicit index assignment, not push_back.
- **Run loop**: `while (current != -1) { current = routes[current]->action(); }` — each `action()` returns the next route code. Simple state machine.

### Model Layer

- **`Item`** (`Item.h`) — Abstract base. Pure virtual `print()`. Holds `columns` (vector of Chinese headers) and `printColumns()` helper with `setw(14)` per column.
- **`Student`** (`Student.h`) — `final` `Item` subclass. Fields: `name` (string), `id` (string), `classId` (long long), `age` (long long), `height` (long long), `major` (string). `id` is string to accommodate 12-digit student IDs. `columns` set in constructors to `{"姓名","学号","班级","年龄","身高","专业"}`.
  - `print()`: hardcoded per-field `setw` values (`14/16/7/10/12/18`) — widths chosen empirically for the data, not dynamically computed.
  - `write(ostream&)` / `read(istream&)`: persistence serialization, one field per line.
- **`Table<T>`** (`Table.h`) — Generic in-memory container. **Soft-delete with logical/physical index separation**:
  - `physicalIndex(logical)`: scans `data` skipping entries in `mem_del` to map logical → physical index. O(n).
  - `operator[]`, `edit()`, `del()` all accept **logical** indices and route through `physicalIndex()`.
  - `mem_del` is `std::unordered_set<int>` of physical indices marked deleted.
  - `$size` tracks physical count; `size()` returns `$size - del_count`.
  - `save(path)` / `load(path)`: first line = record count, then delegates to `T::write`/`T::read`.
  - `clear()` resets `data`, `mem_del`, `$size`, `del_count`.
- **`DataPackage`** (`DataPackage.h`) — Legacy DTO (`lengths` vector + `data` string). Retained for potential future use but **not used** in current code. Views directly manipulate the model.

### View Layer

All views live in `Views/` and are included via `-I ${CMAKE_SOURCE_DIR}/Views`.

- **`View`** (`View.h`) — Abstract base. Holds `Table<Student>& database` (reference, not pointer — clean `database[i]` syntax). Pure virtual `int action()` returns next route code. **No** `introView` string, **no** `show()` wrapper — views are lean single-method dispatchers.
- **`mainView`**: prints menu, reads choice, returns it as route code. Has `cin` fail guard (clear + ignore, returns 0).
- **`ShowAllView`**: iterates `database.size()`, prints each via `database[i].print()`. No additional state.
- **`AddView`** / **`EditView`**: reads all 6 fields from `cin`, constructs Student, calls `database.add()` / `database.edit()`. **No input validation** — assumes well-formed input. On `cin` fail, subsequent fields silently skip.
- **`DeleteView`**: prints list, reads index, calls `database.del()`.
- **`ShowByHeightView`**: **bucket sort** by height. Height range [0, 300] → 301 buckets of `vector<Student>`. Students inserted by `s.height` as bucket key, then buckets traversed in ascending order. O(n + k).

### Data Flow

```
main.cpp: load("students.txt") → Router(db) → run()
       ↑                                       ↓
  students.txt ← save("students.txt") ←  exit (-1)
```

`main.cpp` loads from `STUDENTS_PATH` (compile-time macro via `target_compile_definitions`) or a relative path. On program exit, state is serialized back.

### Persistence Format

```
<count>
<name>
<id>
<classId>
<age>
<height>
<major>
... (repeat per student)
```

One field per line, `std::getline` for strings (handles embedded spaces in Chinese fields), `std::stoll` for numeric fields.

## Encoding Considerations

- Source files may be GBK or UTF-8 on disk (CLion converts). The compiler (MinGW g++) defaults to UTF-8 for input unless overridden.
- `main.cpp` calls `system("chcp 65001")` to set the terminal to UTF-8.
- `setw` alignment breaks for mixed Chinese/ASCII columns in UTF-8 (3 bytes per Chinese char, 2 columns wide). Current workaround: hardcoded per-field `setw` values chosen by eye. Do not attempt to "fix" this with a width-calculation function unless explicitly asked — the current approach is intentional.

## Naming and Style

- `$size` in `Table<T>` is intentional, not a typo.
- All headers use `#pragma once`.
- Chinese for user-facing strings (menu text, column headers).
- No `.cpp` files contain real logic — everything is in headers. `.cpp` files are CLion-generated stubs. When adding new classes, follow this pattern (create a `.cpp` that only `#include`s the header).
