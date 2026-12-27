#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>

namespace lofi {

struct Params {
	struct {
		blink_ParamIdx sr;
		blink_ParamIdx br;
		blink_ParamIdx mix;
	} env;
};

using VaryingParams = env_value::EffectParams<3>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	float phase = 0.0f;
	std::array<float, 2> value;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace lofi
