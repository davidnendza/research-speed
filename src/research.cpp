// Research Speed: career research finishes faster.
//
// How (game build 0x6b21ad68, 2026-12-16; was 0x4d3268 on 0x6b1d3ac3, 0x4d2068 on 0x6b17ced0/0x6b1c07cc):
// - 0x4d4b30 sets every research node's time when a world loads (it's called from the scene.xml load, 0x7a2e30):
//   node+0x40 = (max(1, unlocks) * (depth + 1) + 2) * 18000 ticks. 18000 ticks is 5 minutes at 60 ticks a second.
// - That 18000 is one instruction, imul eax, r8d, 0x4650. We swap its number for 18000 / speed when the mod loads,
//   at the main menu, so every world loaded afterwards gets the shorter times. Saves only store ticks done, so
//   nothing is written into them; turn the mod off and times go back to normal on the next load.
// - kUnitRva is the address on build 0x6b21ad68; addr_find (game_addrs.h) finds the same instruction on the running
//   build, so the mod keeps working after a game update unless that code changed.
#include "addr_find.h"
#include "game.h"
#include "game_addrs.h"
#include "log.h"
#include "native_patch.h"
#include "sdk.h"
#include "sdk_v2.hpp"

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <string>

namespace {
constexpr uintptr_t kUnitRva = 0x4d4cb8; // build 0x6b21ad68 (0x4d3268 on 0x6b1d3ac3, 0x4d2068 on 0x6b17ced0/0x6b1c07cc, 0x471ed8 on 0x6b0b0b98)
constexpr uint32_t kUnitTicks = 18000;
// imul eax, r8d, 0x4650 ; mov [rdi+0x40], eax ; cmp dword ptr [rdi+0x3c], -1
// (same bytes in 0x6b17ced0, 0x6b1c07cc, 0x6b1d3ac3 and 0x6b21ad68; unique in each)
constexpr uint8_t kExpected[] = {0x41, 0x69, 0xc0, 0x50, 0x46, 0x00, 0x00, 0x89, 0x47, 0x40, 0x83, 0x7f, 0x3c, 0xff};

bool setup() {
    const int failed = addr_find::init(game_addrs::kRecipes, game_addrs::kChecks,
                                       [](const char* name) { swlog("not found: %s", name); });
    swlog("game build %08x; addresses found at run time (reference build %08x)", game_build(), game_addrs::kRefBuild);
    if (failed) swlog("%d of %zu game addresses not found", failed, std::size(game_addrs::kRecipes));
    uint8_t* at = reinterpret_cast<uint8_t*>(addr_find::live(kUnitRva));
    if (!at || !addr_find::same(kUnitRva, kExpected, sizeof kExpected)) {
        swlog("code at rva %llx doesn't match: off", static_cast<unsigned long long>(kUnitRva));
        mod_status("Off: the game code it needs looks different");
        return true;
    }
    long speed = 4;
    std::wstring s;
    if (swml2::setting(L"research", L"speed", s) == SWML_OK && !s.empty()) {
        const long v = _wtol(s.c_str());
        if (v >= 1 && v <= 100) speed = v;
        else swlog("speed '%ls' not between 1 and 100; using 4", s.c_str());
    }
    const uint32_t unit = kUnitTicks / uint32_t(speed);
    if (!swml4::patch::write_code(at + 3, &unit, sizeof unit)) {
        swlog("couldn't write the patch: off");
        mod_status("Off: couldn't patch the game code");
        return true;
    }
    swlog("ready: research %ldx faster (time unit %u ticks instead of %u)", speed, unit, kUnitTicks);
    mod_status("OK - research runs %ldx faster (applies when a world loads)", speed);
    return true;
}
ModSetup registration{setup};
} // namespace
