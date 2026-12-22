#include "sxg_console_key.hpp"

#ifdef _WIN32
#include <conio.h>
#include <cstdio>
#include <io.h>
#else
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace sxg {

#ifdef _WIN32

ConsoleKeyToggle::ConsoleKeyToggle() {
    active_ = _isatty(_fileno(stdin)) != 0;
}

ConsoleKeyToggle::~ConsoleKeyToggle() = default;

int ConsoleKeyToggle::poll() {
    if (!active_) {
        return 0;
    }
    int result = 0;
    while (_kbhit()) {
        const int c = _getch();
        if (c == 'w' || c == 'W') {
            result = 1;
        } else if (c == 'q' || c == 'Q' || c == 27) {
            result = 2;
        }
    }
    return result;
}

#else

ConsoleKeyToggle::ConsoleKeyToggle() {
    tty_ = isatty(STDIN_FILENO) != 0;
    if (tty_) {
        struct termios tio{};
        if (tcgetattr(STDIN_FILENO, &tio) == 0 &&
            sizeof(tio) <= sizeof(saved_termios_)) {
            saved_flags_ = tio.c_lflag;
            std::memcpy(saved_termios_, &tio, sizeof(tio));
            saved_termios_valid_ = true;
            tio.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
            tio.c_cc[VMIN] = 0;
            tio.c_cc[VTIME] = 0;
            if (tcsetattr(STDIN_FILENO, TCSANOW, &tio) != 0) {
                saved_termios_valid_ = false;
            }
        }
        return;
    }
    const int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (flags >= 0 && fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK) == 0) {
        nonblock_ = true;
        saved_flags_ = flags;
    }
}

ConsoleKeyToggle::~ConsoleKeyToggle() {
    if (tty_) {
        if (saved_termios_valid_) {
            struct termios tio{};
            std::memcpy(&tio, saved_termios_, sizeof(tio));
            tcsetattr(STDIN_FILENO, TCSANOW, &tio);
        }
    } else if (nonblock_ && saved_flags_ >= 0) {
        fcntl(STDIN_FILENO, F_SETFL, saved_flags_);
    }
}

int ConsoleKeyToggle::poll() {
    int result = 0;
    char ch = 0;
    for (;;) {
        const ssize_t n = read(STDIN_FILENO, &ch, 1);
        if (n <= 0) {
            break;
        }
        if (ch == 'w' || ch == 'W') {
            result = 1;
        } else if (ch == 'q' || ch == 'Q' || ch == 27) {
            result = 2;
        }
    }
    return result;
}

#endif

}  // namespace sxg
