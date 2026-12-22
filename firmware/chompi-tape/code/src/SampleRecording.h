#pragma once

#include <stddef.h>
#include <stdint.h>
#include "daisy_core.h"

namespace daisy
{
    template <typename Writer>
    inline void WriteSampleRecording(Writer& writer, bool resample,
                                     const float* monitor_l, const float* monitor_r,
                                     float* const* out, size_t size)
    {
        const float* left = resample ? out[2] : monitor_l;
        const float* right = resample ? out[3] : monitor_r;
        for(size_t i = 0; i < size; i++)
        {
            const int16_t inl = f2s16(left[i]);
            const int16_t inr = f2s16(right[i]);
            writer.StereoWrite(inl, inr, false, true);
        }
    }
}
