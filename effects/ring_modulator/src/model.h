#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>
#include <DSP/MLDSPGens.h>

namespace ring_modulator {

struct Params {
	struct {
		blink_ParamIdx pitch;
		blink_ParamIdx mix;
	} env;
};

using VaryingParams = env_value::EffectParams<2>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	ml::SineGen sine;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace ring_modulator
