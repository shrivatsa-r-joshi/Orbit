if (tcgetattr(STDIN_FILENO, &orig_termios) == 0) {
            valid = true;
            struct termios raw = orig_termios;
            raw.c_lflag &= ~(ECHO | ICANON); // Example: disable echo & canonical mode
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
        }
    }