// how would one do this for non-windows...
#ifdef _WIN32
#include <Geode/Geode.hpp>
#include <Windows.h>

using namespace geode::prelude;

BOOL WINAPI myGetOpenFileNameA(LPOPENFILENAMEA ofn) {
    if (ofn && ofn->lpstrTitle &&
        strcmp(ofn->lpstrTitle, "Import Levels") == 0) {

        static constexpr char filter[] =
            "GD Level Files (*.gdlvl;*.gmd)\0"
            "*.gdlvl;*.gmd\0"
            "\0";

        ofn->lpstrFilter = filter;
        ofn->nFilterIndex = 1;
    }

    return GetOpenFileNameA(ofn);
}

$on_mod(Loaded) {
    auto address = geode::addresser::getNonVirtual(
        &GetOpenFileNameA
    );

    Mod::get()->hook(
        reinterpret_cast<void*>(address),
        &myGetOpenFileNameA,
        "GetOpenFileNameA",
        tulip::hook::TulipConvention::Default
    );
}
#endif