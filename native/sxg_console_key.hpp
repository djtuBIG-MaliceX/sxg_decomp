#pragma once

namespace sxg {

// Non-blocking keyboard polling: 1 = W toggled, 2 = quit (Q/Esc), 0 = none.
class ConsoleKeyToggle {
public:
    ConsoleKeyToggle();
    ~ConsoleKeyToggle();
    ConsoleKeyToggle(const ConsoleKeyToggle&) = delete;
    ConsoleKeyToggle& operator=(const ConsoleKeyToggle&) = delete;

    int poll();

private:
#ifdef _WIN32
    bool active_ = false;
#else
    bool tty_ = false;
    bool nonblock_ = false;
    int saved_flags_ = -1;
    // Opaque storage for struct termios to avoid leaking POSIX headers.
    unsigned char saved_termios_[256]{};
    bool saved_termios_valid_ = false;
#endif
};

}  // namespace sxg
