#define BLINK_EXPORT

#ifndef _USE_MATH_DEFINES
#	define _USE_MATH_DEFINES
#endif

#include "convert.hpp"
#include "band-type.hpp"
#include "dsp.hpp"
#include "filters.hpp"
#include "model.h"
#include <blink/tweak.hpp>
#include <blink_std.h>
#include <cmrc/cmrc.hpp>
#include <plugin-impl.hpp>
#include <ranges>

using namespace eq;

namespace eq {
namespace { // -----------------------------------------------------------------------------------------------

Model model;

constexpr auto PLUGIN_UUID  = blink_UUID{"6fccd4a1-8da9-45c3-8174-8b5d7f8cf846"};
constexpr auto GAIN_DEFAULT = 0.0f;

constexpr auto BAND_ON_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"6ecdb955-1a41-4c44-83a9-5fe2b2c27bb4"},
	blink_UUID{"e28cb6db-29e4-4cbf-9623-5f1bd8f1c6fb"},
	blink_UUID{"b85e6352-9f57-46bb-bf2f-aaf829288aaa"},
	blink_UUID{"f2b5907e-40cc-4045-9e2a-7a58bbea3ece"},
	blink_UUID{"70357d43-2519-4cf8-a822-eece8af2e9ce"},
	blink_UUID{"2ccccf85-5546-45dc-a44d-f7626ecd98ef"},
	blink_UUID{"9587cfda-2fef-4dba-8704-b13ae4b571c4"},
	blink_UUID{"5dd691f3-243b-4420-8712-a7dd232831e1"},
};

constexpr auto BAND_FREQ_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"77de5482-d145-4034-bb17-b8a93393a444"},
	blink_UUID{"a6c4025e-2ea0-45e7-8731-041f4cee9036"},
	blink_UUID{"0b72ef70-74c7-4314-9373-470adfbe15f0"},
	blink_UUID{"c7750543-95b0-40f6-8f7f-802d771bb367"},
	blink_UUID{"f4e5e0eb-18a0-4161-90c0-3804f979235a"},
	blink_UUID{"bdae68c4-e3a4-4ec1-a296-c7e35eb34be1"},
	blink_UUID{"02d79ea4-f438-47e5-8307-9fcf18d90ebb"},
	blink_UUID{"a1972b5d-b817-4a9a-820a-aea65c3b7584"},
};

constexpr auto BAND_GAIN_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"9e926878-e152-46df-8677-ceecb8a490d3"},
	blink_UUID{"b7b1b6e4-88d7-4541-b291-5597650e35eb"},
	blink_UUID{"c402588e-d9a6-4104-aaac-f95e4518dfa8"},
	blink_UUID{"1398abd2-0128-49ab-b8fa-583f0ddda531"},
	blink_UUID{"365e453c-1cfd-4db2-bfee-372d3d4b8fba"},
	blink_UUID{"adc935fa-9f25-4dc6-97d2-4095d2da75fc"},
	blink_UUID{"338c8d86-48f5-4595-b801-cd13b3f79f67"},
	blink_UUID{"065ce3c5-1e39-4edb-9f4b-7828a4813897"},
};

constexpr auto BAND_SLOPE_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"67c3bf10-4507-4ebc-91d4-941249829d0a"},
	blink_UUID{"5f813989-9084-425d-ad38-275276e71bd5"},
	blink_UUID{"351e5165-a76e-46a5-a9be-f51bf39c80cc"},
	blink_UUID{"3aa46eab-4cd0-41e1-9796-6e58a23a4279"},
	blink_UUID{"14dedb26-9044-41a2-b68a-01ea3b0b88a7"},
	blink_UUID{"92602c69-2287-4268-b50a-67b56056d72d"},
	blink_UUID{"31d79f0d-aee5-4497-a382-31319c36861a"},
	blink_UUID{"ecc5d161-615c-418f-a799-2a15d65a864d"},
};

constexpr auto BAND_BANDWIDTH_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"f27589ef-6b0b-4d05-ae32-691d3d19430a"},
	blink_UUID{"24b26e1a-cc37-4a02-8b83-e28e103b433a"},
	blink_UUID{"be20bbd1-3d19-48f5-a732-14499a2aff38"},
	blink_UUID{"4871e651-69eb-4a39-8871-79a461377943"},
	blink_UUID{"d17a1a19-ee8d-48da-8ced-02f91137c42e"},
	blink_UUID{"54e99e42-efd2-447c-abf7-f55b7bc32c6a"},
	blink_UUID{"a703f46f-3d3e-4f72-a499-ae5f99f3b48d"},
	blink_UUID{"0aad6c3e-ffcd-4cdc-a85a-b76c820ccfe8"},
};

constexpr auto BAND_CURVE_UUID = std::array<blink_UUID, BAND_COUNT>{
	blink_UUID{"3a603ae9-db0c-4975-96d3-efad14a75162"},
	blink_UUID{"84135c5b-f7a4-47de-a3e1-847dab52e2a8"},
	blink_UUID{"72cfb8f0-3cd1-4617-a3bb-2e3d2f2266bf"},
	blink_UUID{"95129991-801b-4e81-b510-e21548a4399b"},
	blink_UUID{"89276999-337c-4b33-944b-b55f1f5414a1"},
	blink_UUID{"ab06f298-db34-47e4-b415-93aa80acd3ab"},
	blink_UUID{"5befd6de-f833-468d-a2ef-25d01ac98f58"},
	blink_UUID{"afe67063-4f7b-4570-a42b-cc8b18ec6243"},
};

struct band_param_names {
	std::string_view on;
	std::string_view freq;
	std::string_view gain;
	std::string_view slope;
	std::string_view bandwidth;
	std::string_view curve;
};

static constexpr auto BAND_PARAM_SHORT_NAMES = band_param_names{
	.on        = "Enabled",
	.freq      = "Frequency",
	.gain      = "Gain",
	.slope     = "Slope",
	.bandwidth = "Bandwidth",
	.curve     = "Type"
};

struct band_spec {
	band_param_names names;
	band_param_names short_names = BAND_PARAM_SHORT_NAMES;
	bool enabled    = false;
	float frequency = 1000.0f;
	float gain      = 0.5f;
	float slope     = 0.5f;
	float bandwidth = 0.25f;
	band_type curve = band_type::band_shelf;
};

static const auto BAND_SPECS = std::array<band_spec, BAND_COUNT>{
	band_spec{
		.names = {
			.on        = "Band 1 Enabled",
			.freq      = "Band 1 Frequency",
			.gain      = "Band 1 Gain",
			.slope     = "Band 1 Slope",
			.bandwidth = "Band 1 Bandwidth",
			.curve     = "Band 1 Type"
		},
		.enabled   = true,
		.frequency = blink::math::convert::filter_hz_to_linear(20.0f),
		.curve     = band_type::lo_shelf,
	},
	band_spec{
		.names = {
			.on        = "Band 2 Enabled",
			.freq      = "Band 2 Frequency",
			.gain      = "Band 2 Gain",
			.slope     = "Band 2 Slope",
			.bandwidth = "Band 2 Bandwidth",
			.curve     = "Band 2 Type"
		},
		.enabled   = false,
		.frequency = blink::math::convert::filter_hz_to_linear(100.0f),
	},
	band_spec{
		.names = {
			.on        = "Band 3 Enabled",
			.freq      = "Band 3 Frequency",
			.gain      = "Band 3 Gain",
			.slope     = "Band 3 Slope",
			.bandwidth = "Band 3 Bandwidth",
			.curve     = "Band 3 Type"
		},
		.enabled   = false,
		.frequency = blink::math::convert::filter_hz_to_linear(200.0f),
	},
	band_spec{
		.names = {
			.on        = "Band 4 Enabled",
			.freq      = "Band 4 Frequency",
			.gain      = "Band 4 Gain",
			.slope     = "Band 4 Slope",
			.bandwidth = "Band 4 Bandwidth",
			.curve     = "Band 4 Type"
		},
		.enabled   = true,
		.frequency = blink::math::convert::filter_hz_to_linear(315.0f),
		.curve     = band_type::band_shelf,
	},
	band_spec{
		.names = {
			.on        = "Band 5 Enabled",
			.freq      = "Band 5 Frequency",
			.gain      = "Band 5 Gain",
			.slope     = "Band 5 Slope",
			.bandwidth = "Band 5 Bandwidth",
			.curve     = "Band 5 Type"
		},
		.enabled   = false,
		.frequency = blink::math::convert::filter_hz_to_linear(600.0f),
	},
	band_spec{
		.names = {
			.on        = "Band 6 Enabled",
			.freq      = "Band 6 Frequency",
			.gain      = "Band 6 Gain",
			.slope     = "Band 6 Slope",
			.bandwidth = "Band 6 Bandwidth",
			.curve     = "Band 6 Type"
		},
		.enabled   = false,
		.frequency = blink::math::convert::filter_hz_to_linear(1000.0f),
	},
	band_spec{
		.names = {
			.on        = "Band 7 Enabled",
			.freq      = "Band 7 Frequency",
			.gain      = "Band 7 Gain",
			.slope     = "Band 7 Slope",
			.bandwidth = "Band 7 Bandwidth",
			.curve     = "Band 7 Type"
		},
		.enabled   = false,
		.frequency = blink::math::convert::filter_hz_to_linear(2000.0f),
	},
	band_spec{
		.names = {
			.on        = "Band 8 Enabled",
			.freq      = "Band 8 Frequency",
			.gain      = "Band 8 Gain",
			.slope     = "Band 8 Slope",
			.bandwidth = "Band 8 Bandwidth",
			.curve     = "Band 8 Type"
		},
		.enabled   = true,
		.frequency = blink::math::convert::filter_hz_to_linear(5000.0f),
		.curve     = band_type::hi_shelf,
	},
};

struct audio_data {
	struct {
		std::array<blink::uniform::Option, BAND_COUNT> band_on;
		std::array<blink::uniform::Option, BAND_COUNT> band_curve;
	} option;
	struct {
		std::array<blink::uniform::SliderReal, BAND_COUNT> band_freq;
		std::array<blink::uniform::SliderReal, BAND_COUNT> band_gain;
		std::array<blink::uniform::SliderReal, BAND_COUNT> band_slope;
		std::array<blink::uniform::SliderReal, BAND_COUNT> band_bandwidth;
	} slider;
};

[[nodiscard]]
auto make_audio_data(const Model& model, const blink_UniformParamData* param_data) -> audio_data {
	auto out = audio_data{};
	for (size_t i = 0; i < BAND_COUNT; i++) {
		out.option.band_on[i]        = blink::make_option_data(model.plugin, param_data, model.params.option.band_on[i]);
		out.option.band_curve[i]     = blink::make_option_data(model.plugin, param_data, model.params.option.band_curve[i]);
		out.slider.band_freq[i]      = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.band_freq[i]);
		out.slider.band_gain[i]      = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.band_gain[i]);
		out.slider.band_slope[i]     = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.band_slope[i]);
		out.slider.band_bandwidth[i] = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.band_bandwidth[i]);
	}
	return out;
}

auto gain_stepify(float v) -> float                        { return convert::gain_db_to_raw(tweak::math::stepify<100>(convert::raw_to_gain_db(v))); }
auto gain_constrain(float v) -> float                      { return std::clamp(v, 0.0f, 1.0f); }
auto gain_increment(float v, bool precise) -> float        { return convert::gain_db_to_raw(tweak::increment<1, 10>(convert::raw_to_gain_db(v), precise)); };
auto gain_decrement(float v, bool precise) -> float        { return convert::gain_db_to_raw(tweak::decrement<1, 10>(convert::raw_to_gain_db(v), precise)); };
auto gain_drag(float v, int amount, bool precise) -> float { return convert::gain_db_to_raw(tweak::drag<float, 1, 10>(convert::raw_to_gain_db(v), amount / 5, precise)); };

auto gain_from_string(const char* str, float* out) -> blink_Bool {
	if (const auto gain = tweak::find_number<float>(str)) {
		*out = convert::gain_db_to_raw(*gain);
		return {true};
	}
	return {false};
}

auto gain_to_string(float v, char buffer[BLINK_STRING_MAX]) -> void {
	auto ss = std::stringstream{};
	ss << tweak::math::stepify<100>(convert::raw_to_gain_db(v)) << " dB";
	blink::tweak::write_string(ss.str(), buffer);
}

auto gain_tweaker() -> blink_TweakerReal {
	auto out        = blink_TweakerReal{0};
	out.constrain   = gain_constrain;
	out.decrement   = gain_decrement;
	out.drag        = gain_drag;
	out.from_string = gain_from_string;
	out.increment   = gain_increment;
	out.stepify     = gain_stepify;
	out.to_string   = gain_to_string;
	return out;
}

auto add_gain_slider(const blink::Plugin& plugin, float default_value) -> blink_SliderRealIdx {
	const auto idx = blink::add::slider::empty_real(plugin.host);
	plugin.host.write_slider_real_default_value(plugin.host.usr, idx, default_value);
	plugin.host.write_slider_real_tweaker(plugin.host.usr, idx, gain_tweaker());
	return idx;
}

auto add_gain_env(const blink::Plugin& plugin) -> blink_EnvIdx {
	const auto idx = blink::add::env::empty(plugin.host);
	auto fns = blink_EnvFns{
		.get_grid_line = [](int index, float* out) -> blink_Bool {
			*out = blink::math::convert::linear_to_speed(float(index));
			return {true};
		},
		.stepify   = gain_stepify,
		.to_string = gain_to_string,
	};
	blink::write::env::default_max(plugin, idx, 1.0f);
	blink::write::env::default_min(plugin, idx, 0.0f);
	blink::write::env::default_value(plugin, idx, 0.5f);
	blink::write::env::fns(plugin, idx, fns);
	blink::write::env::max_slider(plugin, idx, add_gain_slider(plugin, 1.0f));
	blink::write::env::min_slider(plugin, idx, add_gain_slider(plugin, 0.0f));
	blink::write::env::value_slider(plugin, idx, add_gain_slider(plugin, 0.5f));
	return idx;
}

auto add_band_on_option_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx  = blink::add::param::option(plugin, uuid);
	const auto flags =
		blink_ParamFlags_IsToggle |
		blink_ParamFlags_MovesDisplay |
		blink_ParamFlags_FrequencyResponseBandParam;
	blink::write::param::name(plugin, param_idx, {spec.names.on.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.on.data()});
	blink::write::param::option_default_value(plugin, param_idx, spec.enabled ? 1 : 0);
	blink::write::param::add_flags(plugin, param_idx, flags);
	return param_idx;
}

auto add_band_freq_slider_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx        = blink::add::param::slider_real(plugin, uuid);
	const auto slider_idx       = blink::add::slider::filter_frequency(plugin.host, spec.frequency);
	const auto env_offset_idx   = blink::add::env::percentage_bipolar(plugin.host);
	const auto env_override_idx = blink::add::env::filter_frequency(plugin.host, spec.frequency);
	const auto flags =
		blink_ParamFlags_CanManipulate |
		blink_ParamFlags_MovesDisplay |
		blink_ParamFlags_FrequencyResponseBandParam;
	blink::write::param::slider(plugin, param_idx, slider_idx);
	blink::write::param::add_flags(plugin, param_idx, flags);
	blink::write::param::name(plugin, param_idx, {spec.names.freq.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.freq.data()});
	blink::write::param::slider_offset_env(plugin, param_idx, env_offset_idx);
	blink::write::param::slider_override_env(plugin, param_idx, env_override_idx);
	return param_idx;
}

auto add_band_gain_slider_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx        = blink::add::param::slider_real(plugin, uuid);
	const auto slider_idx       = add_gain_slider(plugin, spec.gain);
	const auto env_offset_idx   = add_gain_env(plugin);
	const auto env_override_idx = add_gain_env(plugin);
	const auto apply_offset_fn  = [](float value, float offset) -> float { return convert::gain_db_to_raw(convert::raw_to_gain_db(value) + convert::raw_to_gain_db(offset)); };
	const auto flags =
		blink_ParamFlags_CanManipulate |
		blink_ParamFlags_MovesDisplay |
		blink_ParamFlags_FrequencyResponseBandParam;
    blink::write::param::slider(plugin, param_idx, slider_idx);
	blink::write::param::name(plugin, param_idx, {spec.names.gain.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.gain.data()});
	blink::write::param::add_flags(plugin, param_idx, flags);
	blink::write::param::slider_offset_env(plugin, param_idx, env_offset_idx);
	blink::write::param::slider_override_env(plugin, param_idx, env_override_idx);
	blink::write::param::slider_apply_offset_fn(plugin, param_idx, apply_offset_fn);
	return param_idx;
}

auto add_band_slope_slider_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx        = blink::add::param::slider_real(plugin, uuid);
	const auto slider_idx       = blink::add::slider::percentage(plugin.host);
	const auto env_offset_idx   = blink::add::env::percentage_bipolar(plugin.host);
	const auto env_override_idx = blink::add::env::percentage(plugin.host);
	const auto flags =
		blink_ParamFlags_CanManipulate |
		blink_ParamFlags_MovesDisplay |
		blink_ParamFlags_FrequencyResponseBandParam;
	blink::write::slider::default_value(plugin, slider_idx, spec.slope);
	blink::write::param::slider(plugin, param_idx, slider_idx);
	blink::write::param::name(plugin, param_idx, {spec.names.slope.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.slope.data()});
	blink::write::param::add_flags(plugin, param_idx, flags);
	blink::write::param::slider_offset_env(plugin, param_idx, env_offset_idx);
	blink::write::param::slider_override_env(plugin, param_idx, env_override_idx);
	return param_idx;
}

auto add_band_bandwidth_slider_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx        = blink::add::param::slider_real(plugin, uuid);
	const auto slider_idx       = blink::add::slider::percentage(plugin.host);
	const auto env_offset_idx   = blink::add::env::percentage_bipolar(plugin.host);
	const auto env_override_idx = blink::add::env::percentage(plugin.host);
	const auto flags =
		blink_ParamFlags_CanManipulate |
		blink_ParamFlags_MovesDisplay |
		blink_ParamFlags_FrequencyResponseBandParam;
	blink::write::slider::default_value(plugin, slider_idx, spec.bandwidth);
	blink::write::param::slider(plugin, param_idx, slider_idx);
	blink::write::param::name(plugin, param_idx, {spec.names.bandwidth.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.bandwidth.data()});
	blink::write::param::add_flags(plugin, param_idx, flags);
	blink::write::param::slider_offset_env(plugin, param_idx, env_offset_idx);
	blink::write::param::slider_override_env(plugin, param_idx, env_override_idx);
	return param_idx;
}

auto add_band_curve_option_param(const blink::Plugin& plugin, blink_UUID uuid, const band_spec& spec) -> blink_ParamIdx {
	const auto param_idx = blink::add::param::option(plugin, uuid);
	const auto flags     = blink_ParamFlags_MovesDisplay | blink_ParamFlags_UpdateParamSettings | blink_ParamFlags_FrequencyResponseBandParam;
	blink::write::param::name(plugin, param_idx, {spec.names.curve.data()});
	blink::write::param::short_name(plugin, param_idx, {spec.short_names.curve.data()});
	blink::write::param::add_flags(plugin, param_idx, flags);
	blink::write::param::strings(plugin, param_idx, {{"Band Shelf", "Band Pass", "High Shelf", "Low Shelf"}});
	blink::write::param::option_default_value(plugin, param_idx, static_cast<int64_t>(spec.curve));
	return param_idx;
}

auto add_band_params(const blink::Plugin& plugin, auto add_fn) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto arr = std::array<blink_ParamIdx, BAND_COUNT>{};
	for (const auto i : std::views::iota(0, 8)) {
		arr[i] = add_fn(plugin, i);
	}
	return arr;
}

auto add_band_on_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_on_option_param(plugin, BAND_ON_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

auto add_band_freq_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_freq_slider_param(plugin, BAND_FREQ_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

auto add_band_gain_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_gain_slider_param(plugin, BAND_GAIN_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

auto add_band_slope_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_slope_slider_param(plugin, BAND_SLOPE_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

auto add_band_bandwidth_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_bandwidth_slider_param(plugin, BAND_BANDWIDTH_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

auto add_band_curve_params(const blink::Plugin& plugin) -> std::array<blink_ParamIdx, BAND_COUNT> {
	auto fn_add = [](const blink::Plugin& plugin, size_t band_index) {
		return add_band_curve_option_param(plugin, BAND_CURVE_UUID[band_index], BAND_SPECS[band_index]);
	};
	return add_band_params(plugin, fn_add);
}

[[nodiscard]] auto frequency_response(const std::monostate&, float) -> float                                       { return 1.0f; }
[[nodiscard]] auto frequency_response(const snd::filters::shelving::band_shelf::coeffs& coeffs, float hz) -> float { return snd::filters::shelving::band_shelf::tf::compute(coeffs, hz); }
[[nodiscard]] auto frequency_response(const snd::filters::shelving::band_pass::coeffs& coeffs, float hz) -> float  { return snd::filters::shelving::band_pass::tf::compute(coeffs, hz); }
[[nodiscard]] auto frequency_response(const snd::filters::shelving::hi_shelf::coeffs& coeffs, float hz) -> float   { return snd::filters::shelving::hi_shelf::tf::compute(coeffs, hz); }
[[nodiscard]] auto frequency_response(const snd::filters::shelving::lo_shelf::coeffs& coeffs, float hz) -> float   { return snd::filters::shelving::lo_shelf::tf::compute(coeffs, hz); }

[[nodiscard]]
auto frequency_response(const eq::fr_data& data, float x) -> float {
	const auto hz      = blink::math::convert::linear_to_filter_hz(x);
	const auto visitor = [hz](const auto& coeffs) -> float { return frequency_response(coeffs, hz); };
	auto y = float{1.0f};
	for (size_t i = 0; i < BAND_COUNT; i++) {
		y *= std::visit(visitor, data.bands[i].coeffs);
	}
	return blink::math::convert::linear_to_db(y) / convert::GAIN_MAX / 2;
}

[[nodiscard]]
auto has_bandwidth(band_type curve) -> bool {
	switch (curve) {
		case band_type::band_shelf: { return true; }
		case band_type::band_pass:  { return true; }
		default:                    { return false; }
	}
}

} // ---------------------------------------------------------------------------------------------------------

} // eq

auto blink_get_error_string(blink_Error error) -> blink_TempString {
	return {blink::get_std_error_string(static_cast<blink_StdError>(error))};
}

auto blink_effect_get_info(blink_InstanceIdx) -> blink_EffectInstanceInfo {
	return {-1, -1, -1, -1};
}

auto blink_get_plugin_info() -> blink_PluginInfo {
	blink_PluginInfo out = {0};
	out.uuid     = PLUGIN_UUID;
	out.name     = {"EQ"};
	out.vendor   = {"Moron Enterprises"};
	out.category = {BLINK_STD_CATEGORY_EQUALIZER};
	out.version  = {PLUGIN_VERSION};
	out.flags    = {blink_PluginFlags_Spectral};
	return out;
}

auto blink_init(blink_PluginIdx plugin_idx, blink_HostFns host) -> blink_Error {
	blink::init(&model.plugin, plugin_idx, host);
	model.params.option.band_on        = add_band_on_params(model.plugin);
	model.params.slider.band_freq      = add_band_freq_params(model.plugin);
	model.params.slider.band_gain      = add_band_gain_params(model.plugin);
	model.params.slider.band_slope     = add_band_slope_params(model.plugin);
	model.params.slider.band_bandwidth = add_band_bandwidth_params(model.plugin);
	model.params.option.band_curve     = add_band_curve_params(model.plugin);
	return BLINK_OK;
}

auto blink_instance_destroy(blink_InstanceIdx instance_idx) -> blink_Error {
	return blink::destroy_instance(&model.entities, instance_idx);
}

auto blink_instance_make() -> blink_InstanceIdx {
	return blink::make_instance(&model.entities);
}

auto blink_instance_reset(blink_InstanceIdx) -> blink_Error {
	return BLINK_OK;
}

auto blink_instance_stream_init(blink_InstanceIdx, blink_SR) -> blink_Error {
	return BLINK_OK;
}

auto blink_effect_process(blink_UnitIdx unit_idx, const blink_VaryingData* varying, const blink_UniformData* uniform, const float* in, float* out) -> blink_Error {
	auto& unit_dsp = model.entities.unit.get<UnitDSP>(unit_idx.value);
	return dsp::process(&model, &unit_dsp, *varying, *uniform, in, out);
}

auto blink_terminate() -> blink_Error {
	return blink::terminate(&model.entities);
}

auto blink_unit_add(blink_InstanceIdx instance_idx) -> blink_UnitIdx {
	return blink::add_unit(&model.entities, instance_idx);
}

auto blink_unit_reset(blink_UnitIdx unit_idx) -> blink_Error {
	auto& unit_dsp = model.entities.unit.get<UnitDSP>(unit_idx.value);
	dsp::reset(&model, &unit_dsp);
	return BLINK_OK;
}

auto blink_unit_stream_init(blink_UnitIdx unit_idx, blink_SR SR) -> blink_Error {
	auto& unit_dsp = model.entities.unit.get<UnitDSP>(unit_idx.value);
	unit_dsp.SR = SR;
	dsp::reset(&model, &unit_dsp);
	return BLINK_OK;
}

auto blink_get_frequency_response_data(const blink_UniformParamData* param_data, size_t) -> const void* {
	const auto audio_data = make_audio_data(model, param_data);
	for (size_t i = 0; i < BAND_COUNT; i++) {
		if (audio_data.option.band_on[i].value > 0) {
			const auto type  = static_cast<band_type>(audio_data.option.band_curve[i].value);
			const auto freq  = audio_data.slider.band_freq[i].value;
			const auto gain  = audio_data.slider.band_gain[i].value;
			const auto slope = audio_data.slider.band_slope[i].value;
			const auto bw    = audio_data.slider.band_bandwidth[i].value;
			switch (type) {
				case band_type::band_shelf: { model.fr_data.bands[i].coeffs = filters::make_coeffs_for_band_shelf(freq, gain, slope, bw, 44100.0f); break; }
				case band_type::band_pass:  { model.fr_data.bands[i].coeffs = filters::make_coeffs_for_band_pass(freq, gain, slope, bw, 44100.0f); break; }
				case band_type::hi_shelf:   { model.fr_data.bands[i].coeffs = filters::make_coeffs_for_hi_shelf(freq, gain, slope, 44100.0f); break; }
				case band_type::lo_shelf:   { model.fr_data.bands[i].coeffs = filters::make_coeffs_for_lo_shelf(freq, gain, slope, 44100.0f); break; }
			}
		}
		else {
			model.fr_data.bands[i].coeffs = {};
		}
	}
	return &model.fr_data;
}

auto blink_frequency_response(const void* fr_data, blink_FrameCount n, const float* in_x_01, float* out_y_01) -> blink_Error {
	const auto data_ptr = reinterpret_cast<const eq::fr_data*>(fr_data);
	for (uint64_t i = 0; i < n.value; i++) {
		out_y_01[i] = frequency_response(*data_ptr, in_x_01[i]);
	}
	return BLINK_OK;
}

[[nodiscard]]
auto to_c(const std::span<const blink_ParamIdx> v) -> blink_ParamIdxArray {
	return {
		.data = v.data(),
		.size = v.size(),
	};
}

[[nodiscard]]
auto to_c(const fr_info& v) -> blink_FrequencyResponseInfo {
	auto out                    = blink_FrequencyResponseInfo{};
	out.band_count              = BAND_COUNT;
	out.extra                   = v.extra_params_c.data();
	out.enabled                 = v.enabled.data();
	out.frequency               = v.frequency.data();
	out.mb_left_vertical        = v.mb_left_vertical.data();
	out.mb_left_horizontal_ctrl = v.mb_left_horizontal_ctrl.data();
	out.mb_left_vertical_ctrl   = v.mb_left_vertical_ctrl.data();
    return out;
}

auto blink_get_param_settings(const blink_UniformParamData* param_data, blink_ParamSettings* out_settings) -> blink_Error {
	const auto audio_data = make_audio_data(model, param_data);
	model.param_settings   = {};
	model.param_settings_c = {};
	model.param_settings.fr_info.enabled   = model.params.option.band_on;
	model.param_settings.fr_info.frequency = model.params.slider.band_freq;
	for (size_t i = 0; i < BAND_COUNT; i++) {
		const auto type = static_cast<band_type>(audio_data.option.band_curve[i].value);
		switch (type) {
			case band_type::band_shelf: {
				model.param_settings.visible_params.push_back(model.params.slider.band_bandwidth[i]);
				model.param_settings.fr_info.extra_params[i].push_back(model.params.slider.band_bandwidth[i]);
				model.param_settings.fr_info.mb_left_vertical[i]      = model.params.slider.band_gain[i];
				model.param_settings.fr_info.mb_left_vertical_ctrl[i] = model.params.slider.band_slope[i];
				break;
			}
			case band_type::band_pass: {
				model.param_settings.visible_params.push_back(model.params.slider.band_bandwidth[i]);
				model.param_settings.fr_info.mb_left_vertical[i]      = model.params.slider.band_slope[i];
				model.param_settings.fr_info.mb_left_vertical_ctrl[i] = model.params.slider.band_bandwidth[i];
				break;
			}
			default: {
				model.param_settings.fr_info.mb_left_vertical[i]      = model.params.slider.band_gain[i];
				model.param_settings.fr_info.mb_left_vertical_ctrl[i] = model.params.slider.band_slope[i];
				break;
			}
		}
		model.param_settings.fr_info.extra_params[i].push_back(model.params.option.band_curve[i]);
		model.param_settings.visible_params.push_back(model.params.option.band_on[i]);
		model.param_settings.visible_params.push_back(model.params.slider.band_freq[i]);
		model.param_settings.visible_params.push_back(model.params.slider.band_gain[i]);
		model.param_settings.visible_params.push_back(model.params.slider.band_slope[i]);
		model.param_settings.fr_info.extra_params_c[i] = to_c(model.param_settings.fr_info.extra_params[i]);
	}
	model.param_settings_c.fr_info    = to_c(model.param_settings.fr_info);
	out_settings->visible_params      = {model.param_settings.visible_params.data(), model.param_settings.visible_params.size()};
	out_settings->frequency_responses = {&model.param_settings_c.fr_info, 1};
	return BLINK_OK;
}

CMRC_DECLARE(plugin);

auto blink_get_resource_data(const char* path) -> blink_ResourceData {
	return blink::get_resource_data(&model.plugin, cmrc::plugin::get_filesystem(), path);
}
