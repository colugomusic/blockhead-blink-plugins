#pragma once

#include <blink/plugin-impl.hpp>
#include <blink/search.hpp>
#include <blink/varying.hpp>
#include <concepts>

// Helpers for envelope parameters which respond to varying values as well as
// the uniform envelope data.
namespace env_value {

inline constexpr auto UNIPOLAR = blink_Range{ 0.0f, 1.0f};
inline constexpr auto BIPOLAR  = blink_Range{-1.0f, 1.0f};

template <typename VaryingParams> struct max_params;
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

} // env_value
