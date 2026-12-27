#pragma once

#include <blink/plugin-impl.hpp>
#include <blink/varying.hpp>
#include <snd/audio/saturator/moron_saturator.hpp>

namespace saturator_fx {

struct Params {
	struct {
		blink_ParamIdx drive;
		blink_ParamIdx amp;
		blink_ParamIdx mix;
	} env;
};

using VaryingParams = blink::varying::Params<3>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	snd::audio::saturator::MoronSaturator<2> saturator;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace saturator_fx
