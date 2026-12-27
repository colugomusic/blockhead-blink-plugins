#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>
#include <snd/audio/filter/tract.hpp>
#include <snd/resampler.hpp>
#include <DSP/MLDSPBuffer.h>

namespace tract_fx {

struct Params {
	struct {
		struct {
			blink_ParamIdx position;
			blink_ParamIdx diameter;
		} throat;
		struct {
			blink_ParamIdx position;
			blink_ParamIdx diameter;
		} tongue;
		blink_ParamIdx quality;
		blink_ParamIdx mix;
	} env;
};

struct InstanceInfo {
	blink_EffectInstanceInfo info;
};

using VaryingParams = env_value::EffectParams<6>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	std::unique_ptr<ml::DSPBuffer> input_buffer;
	std::array<snd::audio::filter::tract::dsp, 2> tract;
	snd::resampler<2> resampler;
	snd::resampler<2> input_resampler;
};

using Instance = blink::Instance<InstanceInfo>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace tract_fx
