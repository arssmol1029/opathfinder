// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef OPATHFINDER_RIGHT_SHIFT_H
#define OPATHFINDER_RIGHT_SHIFT_H

#include <cstdint>

namespace opathfinder {

// Counts outside the word have no portable interpretation across targets.
// Leave them unknown instead of applying the host CPU's shift-count mask.
inline bool rightShift32(std::int32_t value, std::int32_t count,
                         bool arithmetic, std::int32_t& result)
{
    if (count < 0 || count >= 32)
        return false;
    if (count == 0) {
        result = value;
        return true;
    }

    const std::uint32_t bits = static_cast<std::uint32_t>(value);
    if (arithmetic && value < 0) {
        // Shift the complement and invert again to propagate the sign.
        const std::uint32_t inverted = ~bits;
        result = -1 - static_cast<std::int32_t>(inverted >> count);
    }
    else
        result = static_cast<std::int32_t>(bits >> count);
    return true;
}

} // namespace opathfinder

#endif
