#include "sxg_wav.hpp"

#include <cstring>

namespace sxg {
namespace {

void put_u16(std::ofstream& out, uint16_t value) {
    const unsigned char bytes[2] = {
        static_cast<unsigned char>(value & 0xFFu),
        static_cast<unsigned char>((value >> 8) & 0xFFu),
    };
    out.write(reinterpret_cast<const char*>(bytes), 2);
}

void put_u32(std::ofstream& out, uint32_t value) {
    const unsigned char bytes[4] = {
        static_cast<unsigned char>(value & 0xFFu),
        static_cast<unsigned char>((value >> 8) & 0xFFu),
        static_cast<unsigned char>((value >> 16) & 0xFFu),
        static_cast<unsigned char>((value >> 24) & 0xFFu),
    };
    out.write(reinterpret_cast<const char*>(bytes), 4);
}

}  // namespace

bool WavLogger::open(const std::string& path, int sample_rate) {
    close();
    path_ = path;
    rate_ = static_cast<uint32_t>(sample_rate);
    data_bytes_ = 0;
    out_.open(path, std::ios::binary | std::ios::trunc);
    if (!out_) {
        return false;
    }
    out_.write("RIFF", 4);
    put_u32(out_, 36);
    out_.write("WAVEfmt ", 8);
    put_u32(out_, 16);
    put_u16(out_, 1);
    put_u16(out_, 2);
    put_u32(out_, rate_);
    put_u32(out_, rate_ * 4);
    put_u16(out_, 4);
    put_u16(out_, 16);
    out_.write("data", 4);
    put_u32(out_, 0);
    out_.flush();
    return out_.good();
}

void WavLogger::write(const int16_t* pcm, int frames) {
    if (!out_ || pcm == nullptr || frames <= 0) {
        return;
    }
    out_.write(reinterpret_cast<const char*>(pcm),
               static_cast<std::streamsize>(frames) * 2 * sizeof(int16_t));
    if (out_) {
        data_bytes_ += static_cast<uint64_t>(frames) * 4;
    }
}

void WavLogger::update_header() {
    if (!out_) {
        return;
    }
    const uint32_t data = static_cast<uint32_t>(
        data_bytes_ > 0xFFFFFFFFull ? 0xFFFFFFFFull : data_bytes_);
    const uint32_t riff = static_cast<uint32_t>(
        (data > 0xFFFFFFFFull - 36u) ? 0xFFFFFFFFull : data + 36u);
    out_.seekp(4);
    put_u32(out_, riff);
    out_.seekp(40);
    put_u32(out_, data);
    out_.seekp(0, std::ios::end);
    out_.flush();
}

void WavLogger::close() {
    if (out_.is_open()) {
        update_header();
        out_.close();
    }
}

}  // namespace sxg
