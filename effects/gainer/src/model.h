#pragma once

#include "shared/env_value.hpp"
#include <blink/plugin-impl.hpp>

namespace gainer {

struct Params {
	struct {
		blink_ParamIdx amp;
		blink_ParamIdx pan;
	} env;
	struct {
		blink_ParamIdx amp;
		blink_ParamIdx pan;
	} slider;
};

using VaryingParams = env_value::EffectParams<2>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace gainer
