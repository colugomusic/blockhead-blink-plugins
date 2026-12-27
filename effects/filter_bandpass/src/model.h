#pragma once

#include <blink/plugin-impl.hpp>
#include <blink/varying.hpp>
#include <DSP/MLDSPFilters.h>

namespace filter_bandpass {

struct Params {
	struct {
		blink_ParamIdx frequency;
		blink_ParamIdx resonance;
		blink_ParamIdx mix;
	} env;
};

using VaryingParams = blink::varying::Params<3>;

struct UnitDSP {
	blink_SR SR;
	blink::BlockPositions block_positions;
	VaryingParams varying;
	std::array<ml::Bandpass, 2> filter;
};

using Instance = blink::Instance<>;
using Unit     = blink::Unit<UnitDSP>;

struct Model {
	blink::Plugin plugin;
	blink::Entities<Instance, Unit> entities;
	Params params;
};

} // namespace filter_bandpass
