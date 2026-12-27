#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>
#include <DSP/MLDSPGens.h>

namespace rattler {

struct Params {
	struct {
		blink_ParamIdx time;
		blink_ParamIdx feedback;
		blink_ParamIdx width;
		blink_ParamIdx dry;
		blink_ParamIdx wet;
	} env;
	struct {
		blink_ParamIdx dry;
		blink_ParamIdx wet;
		blink_ParamIdx width;
	} slider;
};

using VaryingParams = env_value::EffectParams<5>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	std::array<ml::PitchbendableDelay, 2> delays;
	ml::DSPVectorArray<2> feedback;
	ml::LinearGlide fade_in;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace rattler
