#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>
#include <snd/audio/wavebender.hpp>

namespace wavebender_fx {

struct Params {
	struct {
		blink_ParamIdx tilt;
		blink_ParamIdx xfade_size;
		blink_ParamIdx pitch;
		blink_ParamIdx bubble;
		blink_ParamIdx smoother;
		blink_ParamIdx mix;
	} env;
	struct {
		blink_ParamIdx xfade_mode;
	} option;
};

using VaryingParams = env_value::EffectParams<6>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	std::array<snd::wavebender::Channel, 2> channels;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace wavebender_fx

