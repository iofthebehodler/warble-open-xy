#pragma once
#include <opxy/audio_transport.hpp>
namespace warble {
struct DisplayState { opxy::u32 revision; opxy::u32 words[129]; };
using Frame=opxy::draw::AffineFrame<2,128,2,0,0,3>;
void display_reset(DisplayState& state);
void display(DisplayState& state,const opxy::draw::TelemetryInput& input,Frame& output);
}
