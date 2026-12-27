#ifndef SAMPLE_BUFFER_HPP
#define SAMPLE_BUFFER_HPP
#include <cstddef>
#include <memory>
namespace samples {
class SampleBuffer {
public:
    explicit SampleBuffer(std::size_t size = 0);
    ~SampleBuffer();
    SampleBuffer(const SampleBuffer&) = delete;
    SampleBuffer& operator=(const SampleBuffer&) = delete;
    SampleBuffer(SampleBuffer&& other) noexcept;
    SampleBuffer& operator=(SampleBuffer&& other) noexcept;
    std::size_t size() const noexcept;
    int* data() noexcept;
    const int* data() const noexcept;
    int& at(std::size_t index);
    const int& at(std::size_t index) const;
    SampleBuffer clone() const;
private:
    std::size_t size_ = 0;
    std::unique_ptr<int[]> data_;
};
}
#endif
