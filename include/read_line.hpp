#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include <vector>

#include "autocomplete.hpp"
#include "prompt_head.hpp"
#include "shell_history.hpp"

using namespace std;

class TerminalGuard {
private:
  struct termios original{};
  bool active = false;

public:
  TerminalGuard() {
    if (tcgetattr(STDIN_FILENO, &original) == -1) {
      perror("tcgetattr");
      return;
    }

    struct termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
      perror("tcsetattr");
      return;
    }

    active = true;
  }

  ~TerminalGuard() {
    if (active) {
      tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
  }
};

void display_suggestions(const vector<string> &suggestions, int selectedIndex,
                         int terminal_width) {
  size_t max_length = 0;
  const size_t spacing = 4;

  for (const auto &suggestion : suggestions)
    max_length = max(max_length, suggestion.length());

  const size_t column_width = max_length + spacing;
  const int columns = max(1, terminal_width / static_cast<int>(column_width));
  const int rows = static_cast<int>(
      (suggestions.size() + static_cast<size_t>(columns) - 1) /
      static_cast<size_t>(columns));

  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      const int index = row * columns + column;
      if (index >= static_cast<int>(suggestions.size()))
        break;

      if (index == selectedIndex)
        cout << "\033[7m";

      cout << left << setw(static_cast<int>(column_width))
           << suggestions[index];

      if (index == selectedIndex)
        cout << "\033[0m";
    }
    cout << '\n';
  }
}

string read_line() {
  TerminalGuard guard;

  vector<string> suggestions;
  struct winsize w{};
  int selectedIndex = -1;
  bool isCompleting = false;
  string originalPrefix;

  string buffer;
  size_t cursor_pos = 0;
  unsigned long history_index = history.size();

  // Redraw only the input line. The prompt is always printed separately,
  // so editing/backspace can never erase any part of the prompt.
  auto redraw = [&]() {
    cout << "\r\033[2K";
    display_prompt();
    cout << buffer;

    const size_t chars_to_right = buffer.size() - cursor_pos;
    if (chars_to_right > 0)
      cout << "\033[" << chars_to_right << "D";

    cout << flush;
  };

  char c;
  while (read(STDIN_FILENO, &c, 1) == 1) {
    if (c == '\n' || c == '\r') {
      if (isCompleting && selectedIndex >= 0) {
        buffer = suggestions[selectedIndex];
        cursor_pos = buffer.size();
        redraw();
      }
      cout << '\n';
      break;
    }

    // Read ANSI escape sequences before treating ESC as ordinary input.
    if (c == '\033') {
      char sequence[2];
      if (read(STDIN_FILENO, &sequence[0], 1) != 1)
        continue;

      if (sequence[0] == '[') {
        if (read(STDIN_FILENO, &sequence[1], 1) != 1)
          continue;

        switch (sequence[1]) {
        case 'D': // Left
          if (cursor_pos > 0) {
            --cursor_pos;
            cout << "\033[D" << flush;
          }
          break;

        case 'C': // Right
          if (cursor_pos < buffer.size()) {
            ++cursor_pos;
            cout << "\033[C" << flush;
          }
          break;

        case 'A': // Up: previous history entry
          if (history_index > 0) {
            --history_index;
            buffer = history[history_index];
            cursor_pos = buffer.size();
            redraw();
          }
          break;

        case 'B': // Down: next history entry
          if (history_index < history.size()) {
            ++history_index;
            buffer = (history_index == history.size())
                         ? string()
                         : history[history_index];
            cursor_pos = buffer.size();
            redraw();
          }
          break;
        }
      }
      continue;
    }

    if (c == '\x7f' || c == '\b') {
      // Backspace deletes only the character immediately before the cursor.
      if (cursor_pos > 0) {
        buffer.erase(cursor_pos - 1, 1);
        --cursor_pos;
        redraw();
      }

      isCompleting = false;
      suggestions.clear();
      selectedIndex = -1;
      continue;
    }

    if (c == '\t') {
      // Keep completion predictable: complete the token only when the
      // cursor is at the end of the current input.
      if (cursor_pos != buffer.size())
        continue;

      if (!isCompleting) {
        originalPrefix = buffer;

        size_t tokenStart = buffer.find_last_of(" \t");
        if (tokenStart == string::npos)
          tokenStart = 0;
        else
          ++tokenStart;

        string currentWord = buffer.substr(tokenStart);

        if (tokenStart == 0 && currentWord.find('/') == string::npos) {
          suggestions = get_command_suggestions(currentWord);
        } else {
          vector<string> pathSuggestions = get_path_suggestions(currentWord);
          for (const auto &match : pathSuggestions)
            suggestions.push_back(buffer.substr(0, tokenStart) + match);
        }

        if (suggestions.empty())
          continue;

        if (suggestions.size() == 1) {
          buffer = suggestions[0];
          if (buffer.empty() || buffer.back() != '/')
            buffer += ' ';
          cursor_pos = buffer.size();
          redraw();
          suggestions.clear();
          selectedIndex = -1;
        } else {
          selectedIndex = -1;
          isCompleting = true;

          if (ioctl(STDIN_FILENO, TIOCGWINSZ, &w) == -1) {
            isCompleting = false;
            suggestions.clear();
            continue;
          }

          const int terminal_width = (w.ws_col > 0) ? w.ws_col : 80;
          cout << '\n';
          display_suggestions(suggestions, selectedIndex, terminal_width);
          display_prompt();
          cout << buffer << flush;
        }
      } else {
        selectedIndex =
            (selectedIndex + 1) % static_cast<int>(suggestions.size());
        buffer = suggestions[selectedIndex];
        cursor_pos = buffer.size();

        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
          isCompleting = false;
          suggestions.clear();
          redraw();
          continue;
        }

        const int terminal_width = (w.ws_col > 0) ? w.ws_col : 80;
        size_t max_length = 0;
        for (const auto &suggestion : suggestions)
          max_length = max(max_length, suggestion.length());

        const size_t column_width = max_length + 4;
        const int columns =
            max(1, terminal_width / static_cast<int>(column_width));
        const int rows = static_cast<int>(
            (suggestions.size() + static_cast<size_t>(columns) - 1) /
            static_cast<size_t>(columns));

        cout << "\n\033[" << rows + 1 << "A\r";
        display_suggestions(suggestions, selectedIndex, terminal_width);
        cout << "\033[2K";
        display_prompt();
        cout << buffer << flush;
      }
      continue;
    }

    if (c == '\x03') { // Ctrl-C
      cout << "^C\n" << flush;
      buffer.clear();
      cursor_pos = 0;
      break;
    }

    if (c >= 32 && c != 127) {
      buffer.insert(buffer.begin() + static_cast<string::difference_type>(cursor_pos),
                    c);
      ++cursor_pos;
      redraw();

      isCompleting = false;
      suggestions.clear();
      selectedIndex = -1;
    }
  }

  return buffer;
}

#endif
