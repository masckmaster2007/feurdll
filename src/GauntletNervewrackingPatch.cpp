
#include <Geode/Geode.hpp>
#include <Geode/loader/Mod.hpp>
#include <cstdint>

using namespace geode::prelude;

namespace {
    void applyPatch(uintptr_t rva, ByteVector bytes, const char* label) {
        auto address = reinterpret_cast<void*>(base::get() + rva);
        auto result = Mod::get()->patch(address, bytes);

        if (result) {
            log::info("Applied gauntlet type patch: {}", label);
        } else {
            log::error("Failed to apply gauntlet type patch: {}", label);
        }
    }
}

$on_mod(Loaded) {
#if defined(_WIN32)

    // Windows x64
    // cmp [rax+148h], 3Eh -> cmp [rax+148h], 7Fh
    // Immediate byte is at function RVA + 0x231
    applyPatch(0x231221, { 0x7F }, "Windows");

#elif defined(__ANDROID__) && defined(__aarch64__)

    // Android 64-bit
    // CMP W0, #0x3E -> CMP W0, #0x7F
    applyPatch(0x81B0A4, { 0x1F, 0xFC, 0x01, 0x71 }, "Android64");

#elif defined(__ANDROID__) && defined(__arm__)

    // Android 32-bit
    // CMP R3, #0x3E -> CMP R3, #0x7F
    applyPatch(0x4C4728, { 0x7F, 0x00, 0x53, 0xE3 }, "Android32");

#elif defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__))

    // macOS Apple Silicon
    // CMP W8, #0x3F -> CMP W8, #0x80
    applyPatch(0x487520, { 0x1F, 0x01, 0x02, 0x71 }, "macOS ARM64");

#elif defined(__APPLE__) && defined(__x86_64__)

    // macOS Intel
    // CMP [rax+148h], 3Fh -> CMP [rax+148h], 7Fh
    applyPatch(0x52E91F, { 0x7F }, "macOS Intel comparison");

    // JL -> JLE
    applyPatch(0x52E920, { 0x7E }, "macOS Intel branch");

#else

    log::warn("Gauntlet type patch: unsupported platform");

#endif
}
