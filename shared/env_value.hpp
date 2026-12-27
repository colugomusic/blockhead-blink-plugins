#pragma once

#include <blink/plugin-impl.hpp>
#include <blink/search.hpp>
#include <blink/varying.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <concepts>

// Helpers for envelope parameters which respond to varying values as well as
// the uniform envelope data.
namespace env_value {

inline constexpr auto UNIPOLAR = blink_Range{ 0.0f, 1.0f};
inline constexpr auto BIPOLAR  = blink_Range{-1.0f, 1.0f};

// How long it takes to get to the new value after a jump, in frames.
inline constexpr auto GLIDE_SIZE = 512;

// For effects, in place of blink::varying::Params. An effect might be kept going while
// its position in the block jumps, e.g. if the block loops. When that happens the value
// of each envelope glides to where it is at the new position instead of stepping to it.
// Steps which are drawn in the envelopes aren't affected.
//
//  - Call update() once at the beginning of every process(), after adding the positions.
//  - Call reset() when the unit is reset. It starts at the new values straight away.
//  - Each parameter can only be read once for every update().
template <size_t MAX_PARAMS>
struct EffectParams {
	auto update(const blink_VaryingParamData& data, const blink::BlockPositions& block_positions) -> void {
		varying_.update(data);
		has_jump_ = false;
		for (int i = 0; i < block_positions.count; i++) {
			jumps_[i] = is_jump(double(block_positions[i - 1]), double(block_positions[i]));
			has_jump_ = has_jump_ || jumps_[i];
		}
	}
	auto reset() -> void {
		varying_.reset();
		count_ = 0;
	}
	[[nodiscard]]
	auto varying() const -> const blink::varying::Params<MAX_PARAMS>& {
		return varying_;
	}
	[[nodiscard]]
	auto smooth(blink_ParamIdx param_idx, ml::DSPVector values) -> ml::DSPVector {
		const auto glide = find_or_add(param_idx, values[0]);
		if (!glide) {
			return values;
		}
		if (has_jump_ || glide->remaining > 0) {
			for (int i = 0; i < kFloatsPerDSPVector; i++) {
				if (jumps_[i]) { start(glide, values[i]); }
				values[i] = advance(glide, values[i], 1);
			}
		}
		glide->value = values[kFloatsPerDSPVector - 1];
		return values;
	}
	// For parameters which are only read once per vector.
	[[nodiscard]]
	auto smooth(blink_ParamIdx param_idx, float value) -> float {
		const auto glide = find_or_add(param_idx, value);
		if (!glide) {
			return value;
		}
		if (has_jump_) { start(glide, value); }
		glide->value = advance(glide, value, kFloatsPerDSPVector);
		return glide->value;
	}
private:
	struct Glide {
		blink_ParamIdx param_idx;
		float value   = 0.0f; // The last one.
		float offset  = 0.0f;
		int remaining = 0;
	};
	// Anything smaller could be the block being played at a different speed.
	static auto is_jump(double prev, double pos) -> bool {
		return std::abs(pos - prev) > 16.0;
	}
	static auto start(Glide* glide, float target) -> void {
		glide->offset    = glide->value - target;
		glide->remaining = GLIDE_SIZE;
	}
	static auto advance(Glide* glide, float target, int frames) -> float {
		if (glide->remaining > 0) {
			glide->remaining = std::max(0, glide->remaining - frames);
			target += glide->offset * (float(glide->remaining) / float(GLIDE_SIZE));
		}
		glide->value = target;
		return target;
	}
	auto find_or_add(blink_ParamIdx param_idx, float value) -> Glide* {
		for (size_t i = 0; i < count_; i++) {
			if (glides_[i].param_idx.value == param_idx.value) { return &glides_[i]; }
		}
		if (count_ == MAX_PARAMS) {
			return nullptr;
		}
		auto& glide = glides_[count_++];
		glide = {param_idx, value};
		return &glide;
	}
	blink::varying::Params<MAX_PARAMS> varying_;
	std::array<Glide, MAX_PARAMS> glides_;
	size_t count_ = 0;
	std::array<bool, kFloatsPerDSPVector> jumps_ = {};
	bool has_jump_ = false;
};

template <typename VaryingParams> struct max_params;
template <size_t COUNT>           struct max_params<EffectParams<COUNT>>           { static constexpr auto value = COUNT; };
template <size_t COUNT>           struct max_params<blink::varying::Params<COUNT>> { static constexpr auto value = COUNT; };

template <typename VaryingParams, std::same_as<blink_ParamIdx>... Params>
auto enable_varying(const blink::Plugin& plugin, Params... params) -> void {
	static_assert (sizeof...(Params) == max_params<VaryingParams>::value);
	(blink::write::param::add_flags(plugin, params, blink_ParamFlags_Varying), ...);
}

// The value of the parameter at every frame of the vector. The optional arguments
// are the same as for blink::varying::apply().
template <size_t COUNT, typename... Args> [[nodiscard]]
auto vec(const blink::varying::Params<COUNT>& varying, blink_ParamIdx param_idx, const blink::uniform::Env& env, const blink::BlockPositions& block_positions, Args... args) -> ml::DSPVector {
	return blink::varying::apply(varying.find(param_idx), blink::search::vec(env, block_positions), args...);
}

// One value for the whole vector.
template <size_t COUNT, typename... Args> [[nodiscard]]
auto one(const blink::varying::Params<COUNT>& varying, blink_ParamIdx param_idx, const blink::uniform::Env& env, const blink::BlockPositions& block_positions, Args... args) -> float {
	return blink::varying::apply(varying.find(param_idx), blink::search::one(env, block_positions), args...);
}

template <size_t COUNT, typename... Args> [[nodiscard]]
auto vec(EffectParams<COUNT>& params, blink_ParamIdx param_idx, const blink::uniform::Env& env, const blink::BlockPositions& block_positions, Args... args) -> ml::DSPVector {
	return blink::varying::apply(params.varying().find(param_idx), params.smooth(param_idx, blink::search::vec(env, block_positions)), args...);
}

template <size_t COUNT, typename... Args> [[nodiscard]]
auto one(EffectParams<COUNT>& params, blink_ParamIdx param_idx, const blink::uniform::Env& env, const blink::BlockPositions& block_positions, Args... args) -> float {
	return blink::varying::apply(params.varying().find(param_idx), params.smooth(param_idx, blink::search::one(env, block_positions)), args...);
}

} // env_value
