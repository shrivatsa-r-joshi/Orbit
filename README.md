# Orbit

A small Unix shell written in C++, built from scratch to understand what a shell actually does.

## Features

- Runs any program on your `PATH`
- Built-ins: `cd` (plain `cd` goes home) and `exit`
- Tab completion for commands, files and folders
- Up/Down for history (current session, first 1000 commands)
- Left/Right to edit the line
- A prompt with the time and current directory

**Not yet supported:** pipes, redirection, quotes, variables, wildcards and job control. `Ctrl+C` currently quits Orbit. Keep your usual shell as the default.

## Install

You need macOS or Linux, CMake 3.20+, and a C++17 compiler with `std::filesystem`. On macOS:

```bash
xcode-select --install
brew install cmake
```

Then:

```bash
curl -fsSL https://raw.githubusercontent.com/shrivatsa-r-joshi/Orbit/main/install.sh | bash
```

Orbit is installed to `~/.local/bin`. If your terminal can't find it, run this (zsh):

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

Start it with `orbit`, and type `exit` to return to your previous shell.

**Uninstall:** `rm ~/.local/bin/orbit`

## Build from source

```bash
git clone https://github.com/shrivatsa-r-joshi/Orbit.git
cd Orbit
cmake -S . -B build
cmake --build build
./build/orbit
```

## How it works

1. **Read:** the terminal is put in non-canonical mode, so each keypress reaches Orbit immediately.
2. **Parse:** the line is split on whitespace into tokens.
3. **Execute:** `fork()` creates a child, `execvp()` runs the program in it, and `waitpid()` makes Orbit wait.

`cd` is a built-in because a child process can't change its parent's directory.

## My story

I always found terminals fascinating. Maybe it was the commands, the blinking cursor, or just that typing in one made me feel like a real developer. For a long time I enjoyed that feeling without knowing what happened under the hood.

So I ventured into the deep forest of UNIX, system programming and process management, and called the adventure Orbit.

Tab completion fought back. I returned after six days, could barely understand my own code, rewrote the same function, and suddenly it worked. History and arrow keys taught me why `read()` matters: one arrow key sends several bytes.

I used AI along the way, for the CMake file and to find and fix bugs. The lesson I took from it: code I don't understand is code I can't debug.
