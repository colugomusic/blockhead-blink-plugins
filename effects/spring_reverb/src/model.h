#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>
#include <DSP/MLDSPFilters.h>
#include <DSP/MLDSPGens.h>

namespace spring_reverb {

struct Params {
	struct {
		blink_ParamIdx size;
		blink_ParamIdx decay;
		blink_ParamIdx mix;
	} env;
};

using VaryingParams = env_value::EffectParams<3>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	ml::LinearGlide glide_size;
	ml::LinearGlide glide_decay;
	ml::Allpass<ml::PitchbendableDelay> ap1, ap2, ap3, ap4;
	ml::Allpass<ml::PitchbendableDelay> ap5, ap6, ap7, ap8, ap9, ap10;
	ml::PitchbendableDelay delayL, delayR;
	ml::DSPVector feedbackL, feedbackR;
	int frame_count = 0;
	int buffer_count = 0;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace spring_reverb
