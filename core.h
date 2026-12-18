#pragma once
#include <opxy/effect.hpp>
#include <opxy/telemetry.hpp>

namespace warble {
using opxy::u32;
enum { N=32768, MASK=N-1, Q=4096, MIN_DELAY=64*Q, VIEW=128 };
struct RandomHead {u32 phase,seed;int from,to,rate;};
struct Coefficients {
    u32 controls, settings, step, fs, ds;
    int amp, fa, drift_amp, width, surge, surge_blend;
};
struct ModSnapshot {
    u32 phase, flutter_phase, drift_phase;
    RandomHead heads[2];
};
struct State {
    u32 at, filled, fade, phase, flutter_phase, drift_phase;
    RandomHead heads[2];
    Coefficients target;
    int amp, flutter_amp, drift_amp, surge_q16, width_q16, last_delay, last_right;
    ModSnapshot scope_start;
    u32 window_blocks, scope_at, scope_valid;
    bool fresh;
};
static_assert(sizeof(State)<=opxy::effect_buffered_state_bytes, "send state");
void initialize(State& state);
void process(State& state, opxy::Buffer buffer, opxy::Channel left, opxy::Channel right,
             opxy::Parameters parameters, const opxy::AudioContext& audio);
inline int quantize(opxy::i32 value, unsigned range) {
    if(value<=0)return 0;
    return int(((u32(value)>>16)*range+16384u)>>15);
}
}
