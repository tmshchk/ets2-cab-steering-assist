#pragma once
#include <cstdint>
#include <cstring>
#include <array>

namespace builds {
struct Profile {
    const char* version;
    const char* sha256;
    uintptr_t steering, camera, constants, curve_name, mixes, analog_mix, button_mix;
    uintptr_t language, pause, pause_owner;
};
// Exact Steam Windows x64 builds only. Controller/mix member offsets are shared
// by the supported layouts; all executable-relative addresses live here.
inline constexpr Profile profiles[]{
    {"1.62.3.3", "055ec5343d53bd427de54b06eca74937f0d348dbb0c5d71862edddcf45e2db66",
     0x95d9d0, 0x89e5f0, 0x279c0c0, 0x2df3648, 0x279ba30, 0x2246228, 0x22453f0,
     0x2db61e0, 0x3fc2f0, 0x3714ff0},
    {"1.62.2.1", "ad151f65251c575bb2517125cc8cc2008236658e2aeabe34fe5b613e253ff2c6",
     0x95d7a0, 0x89e5a0, 0x279c0c0, 0x2df3618, 0x279ba30, 0x2246238, 0x2245400,
     0x2db61e0, 0x3fc2b0, 0x3714f90},
    {"1.62.4.2", "a94f930a4321ec4f1e984e4550b72667af50e8ae0a0cb9057c22dfa69755c485",
     0x95e170, 0x89eda0, 0x279e0c0, 0x2df57e8, 0x279da30, 0x22483b8, 0x2247580,
     0x2db81e0, 0x3fc500, 0x37171a8},
    {"1.62.3.2", "5b464cd13bfe4a1602de1bb9fdad8ef23f2b7a371ae48e9bfcb3634f326291c0",
     0x95eeb0, 0x89fae0, 0x27a4e20, 0x2dfc548, 0x27a4790, 0x2249690, 0x2248848,
     0x2dbef40, 0x3fd1c0, 0x371df00}
};
inline const Profile* active=nullptr;
inline const Profile* select(const char* sha256){
    if(!sha256)return nullptr;
    for(const auto& profile:profiles)if(!std::strcmp(profile.sha256,sha256))return &profile;
    return nullptr;
}
inline constexpr std::array<unsigned char,16> steering_signature{
    0x40,0x53,0x48,0x81,0xec,0x80,0,0,0,0x80,0xb9,0x89,0x1d,0,0,0};
inline constexpr std::array<unsigned char,16> camera_signature{
    0x48,0x8b,0xc4,0x56,0x48,0x81,0xec,0xc0,0,0,0,0x80,0xb9,0x44,0x01,0};
inline constexpr std::array<unsigned char,11> pause_signature{
    0x40,0x57,0x48,0x83,0xec,0x20,0x8b,0x81,0xc0,0x0a,0x00};
}
