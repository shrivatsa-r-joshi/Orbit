# Orbit v0.1 prompt update

## Files
- `main.cpp`
- `parse_line.hpp`
- `execute_command.hpp`
- `read_line.hpp`
- `prompt.hpp`

## Build

Compile as C++17 or later:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o orbit
```

## Current behavior
- The prompt displays the current directory's final component, e.g. `orbit >`, `src >`, or `Projects >`.
- The `>` is green when the previous command succeeds and red when it fails.
- `cd` runs as a shell built-in, so changing directories persists in Orbit.
- Git-aware prompt colors and branch/status indicators are intentionally left for a later step.