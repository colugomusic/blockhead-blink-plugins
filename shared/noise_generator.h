#pragma once

#include <blink/plugin-impl.hpp>
#include <blink/varying.hpp>

#include <DSP/MLDSPFilters.h>
#include <DSP/MLDSPGens.h>

struct NoiseGenerator {
	ml::DSPVectorArray<2> operator()(
		const ml::DSPVectorArray<2>& in,
		float mode,
		const ml::DSPVector& amount,
		float color,
		float width);
	ml::DSPVectorArray<2> operator()(
		const ml::DSPVectorArray<2>& in,
		float mode,
		const blink::uniform::Env& env_amount,
		const blink::uniform::Env& env_color,
		const blink::varying::Real* varying_amount, // may be null
		const blink::varying::Real* varying_color,  // may be null
		float width,
		const blink::BlockPositions& block_positions);
private:
	ml::NoiseGen generator_;
	ml::OnePole filter_;
};
