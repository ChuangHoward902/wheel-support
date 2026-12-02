// wheel_link - SHVI plugin
//
// Tells the VIctory runtime whether the player sits in a vehicle, for its
// steering-wheel support (VICTORY_WHEEL): every frame it asks the game
// (IS_PED_IN_ANY_VEHICLE of PLAYER_PED_ID) and, when the answer changes, sets
// VICTORY_IN_VEHICLE to 1 or 0 in the process environment, which the runtime
// (the same process) reads when it polls input. On foot the wheel's steering,
// pedals and force feedback are then left out.

#include <shvi/natives_full.hpp>
#include <shvi/shvi.hpp>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <cstdarg>
#include <cstdio>

namespace {

namespace N = shvi::nativedb::all;

void Log(const char* fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    shvi::api()->log(buf);
}

void ScriptMain(void*) {
    int last = -1;
    for (;;) {
        const shvi_entity_ref ped = N::PLAYER_PED_ID();
        const int inVehicle = N::IS_PED_IN_ANY_VEHICLE(ped, false, false, false) ? 1 : 0;
        if (inVehicle != last) {
            SetEnvironmentVariableW(L"VICTORY_IN_VEHICLE", inVehicle ? L"1" : L"0");
            Log("wheel_link: %s", inVehicle ? "in a vehicle: wheel on" : "on foot: wheel off");
            last = inVehicle;
        }
        shvi::wait(0);
    }
}

}  // namespace

extern "C" SHVI_PLUGIN_EXPORT int shvi_plugin_load(const shvi_api* api) {
    if (!api || api->abi_major != SHVI_ABI_MAJOR) return SHVI_E_ABI_MISMATCH;
    shvi::api() = api;
    return api->script_register(SHVI_THIS_MODULE, &ScriptMain, nullptr);
}
