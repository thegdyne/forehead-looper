#pragma once

#include "Parameters.h"

// Four Head Looper. So far only its page and parameters: the page is the v25 mock-up
// (ui/index.html), every control on it is a host parameter, and the audio passes through
// unchanged. The looper, its effects, the Lorenz modulation and the capacitors come next.
namespace capsule
{
// The window's opening size, 0.8 of the page's stage (1180 x 971): the page scales itself to fit.
inline constexpr int editorWidth = 944;
inline constexpr int editorHeight = 777;

struct Settings
{
};

class Capsule
{
public:
    template <typename Get>
    static Settings read (Get&&) noexcept
    {
        return {};
    }

    void prepare (double, const Settings&) noexcept {}
    void process (float*, float*, int, const Settings&) noexcept {}
};
}
