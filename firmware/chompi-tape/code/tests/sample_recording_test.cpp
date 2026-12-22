#include <cassert>
#include <cstdint>
#include <vector>
#include "SampleRecording.h"

struct Frame
{
    int16_t left;
    int16_t right;
};

struct TestWriter
{
    std::vector<Frame> frames;

    void StereoWrite(int16_t left, int16_t right, bool reverse, bool set_length)
    {
        assert(!reverse && set_length);
        frames.push_back({left, right});
    }
};

int main()
{
    float hp_l[] = {0.8f, 0.6f, 0.4f};
    float hp_r[] = {-0.8f, -0.6f, -0.4f};
    float line_l[] = {0.1f, 0.f, 0.3f};
    float line_r[] = {-0.2f, 0.f, -0.4f};
    float monitor_l[] = {0.7f, 0.5f, 0.3f};
    float monitor_r[] = {-0.7f, -0.5f, -0.3f};
    float* out[] = {hp_l, hp_r, line_l, line_r};

    TestWriter resampled;
    daisy::WriteSampleRecording(resampled, true, monitor_l, monitor_r, out, 3);
    assert(resampled.frames.size() == 3);
    for(size_t i = 0; i < 3; i++)
    {
        assert(resampled.frames[i].left == f2s16(line_l[i]));
        assert(resampled.frames[i].right == f2s16(line_r[i]));
    }
    assert(resampled.frames[1].left == 0 && resampled.frames[1].right == 0);

    TestWriter external_input;
    daisy::WriteSampleRecording(external_input, false, monitor_l, monitor_r, out, 3);
    assert(external_input.frames.size() == 3);
    for(size_t i = 0; i < 3; i++)
    {
        assert(external_input.frames[i].left == f2s16(monitor_l[i]));
        assert(external_input.frames[i].right == f2s16(monitor_r[i]));
    }
}
