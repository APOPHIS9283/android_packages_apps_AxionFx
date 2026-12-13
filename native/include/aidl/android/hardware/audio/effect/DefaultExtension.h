#pragma once
#include <cstdint>
#include <vector>

namespace aidl::android::hardware::audio::effect {

class DefaultExtension {
public:
    std::vector<uint8_t> bytes;
    bool operator==(const DefaultExtension& rhs) const { return bytes == rhs.bytes; }
    bool operator!=(const DefaultExtension& rhs) const { return !(*this == rhs); }
};

}  // namespace aidl::android::hardware::audio::effect
