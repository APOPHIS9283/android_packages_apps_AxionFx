#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace android {

struct SynchronizedReadWrite {};
struct UnsynchronizedWrite {};

template <typename T, typename Flavor = SynchronizedReadWrite>
class AidlMessageQueue {
public:
    using Descriptor = int;
    AidlMessageQueue() = default;
    explicit AidlMessageQueue(size_t numElements, bool configureEventFlagWord = false)
        : buffer_(numElements) {}

    bool isValid() const { return !buffer_.empty(); }
    size_t availableToRead() const { return 0; }
    size_t availableToWrite() const { return buffer_.size(); }
    size_t getQuantumCount() const { return buffer_.size(); }

    bool read(T* data, size_t count) { return false; }
    bool write(const T* data, size_t count) { return true; }
    Descriptor dupeDesc() const { return -1; }

private:
    std::vector<T> buffer_;
};

}  // namespace android
