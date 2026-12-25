#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "moonshine-c-api.h"
#include "moonshine-cpp.h"

namespace {

std::string json_escape(const std::string& s) {
    std::ostringstream o;
    for (unsigned char c : s) {
        if (c == '"') o << "\\\"";
        else if (c == '\\') o << "\\\\";
        else if (c == '\n') o << "\\n";
        else if (c == '\r') o << "\\r";
        else if (c == '\t') o << "\\t";
        else if (c < 0x20) o << " ";
        else o << static_cast<char>(c);
    }
    return o.str();
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: wav_transcribe <16k_mono_pcm16.wav> <model_dir> [keyterms]\n";
        return 1;
    }
    const std::string wav_path = argv[1];
    const std::string model_dir = argv[2];
    const std::string keyterms = (argc >= 4) ? argv[3] : "";

    std::ifstream f(wav_path, std::ios::binary);
    if (!f) {
        std::cerr << "Cannot open " << wav_path << "\n";
        return 2;
    }
    f.seekg(0, std::ios::end);
    const std::size_t sz = static_cast<std::size_t>(f.tellg());
    if (sz <= 44) {
        std::cout << "[]\n";
        return 0;
    }
    f.seekg(44, std::ios::beg);
    const std::size_t n_samples = (sz - 44) / 2;
    std::vector<std::int16_t> raw(n_samples);
    f.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(n_samples * 2));

    // Pad 0.5s trailing silence so streaming VAD flushes final words cleanly
    std::vector<float> pcm(n_samples + 8000, 0.0f);
    for (std::size_t i = 0; i < n_samples; ++i) {
        pcm[i] = raw[i] / 32768.0f;
    }

    // 5 = MOONSHINE_MODEL_ARCH_MEDIUM_STREAMING
    moonshine::Transcriber tr(
        model_dir,
        static_cast<moonshine::ModelArch>(5),
        1.0e9,
        "",
        {{"keyterm_boost", "4.0"}, {"context_max_terms", "64"}});
    if (!keyterms.empty()) {
        moonshine_transcriber_set_keyterms(tr.getHandle(), keyterms.c_str());
    }

    auto stream = tr.createStream(1.0e9, 0);
    stream.start();
    constexpr std::size_t chunk = 1600;
    std::size_t fed = 0, since = 0;
    while (fed < pcm.size()) {
        const std::size_t n = std::min(chunk, pcm.size() - fed);
        std::vector<float> piece(pcm.begin() + static_cast<std::ptrdiff_t>(fed),
                                 pcm.begin() + static_cast<std::ptrdiff_t>(fed + n));
        stream.addAudio(piece, 16000);
        fed += n;
        since += n;
        if (since >= 6400) {
            since = 0;
            (void)stream.updateTranscription(0);
        }
    }
    stream.stop();
    const auto t = stream.updateTranscription(0);
    std::cout << "[";
    bool first = true;
    for (const auto& ln : t.lines) {
        if (!first) std::cout << ",";
        first = false;
        std::printf("{\"start\":%.2f,\"dur\":%.2f,\"text\":\"%s\"}",
                    ln.startTime, ln.duration, json_escape(ln.text).c_str());
    }
    std::cout << "]\n";
    stream.close();
    return 0;
}
