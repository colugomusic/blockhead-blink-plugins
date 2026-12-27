#pragma once

#include "model.h"
#include "shared/env_value.hpp"
#include <blink/dsp.hpp>
#include <blink/search.hpp>

namespace gainer {
namespace dsp {

struct AudioData {
	struct {
		blink::uniform::Env amp;
		blink::uniform::Env pan;
	} env;
	struct {
		blink::uniform::SliderReal amp;
		blink::uniform::SliderReal pan;
	} slider;
};

[[nodiscard]]
auto make_audio_data(const Model& model, const blink_UniformParamData* param_data) -> AudioData {
	AudioData out;
	out.env.amp = blink::make_env_data(model.plugin, param_data, model.params.env.amp);
	out.env.pan = blink::make_env_data(model.plugin, param_data, model.params.env.pan);
	out.slider.amp = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.amp);
	out.slider.pan = blink::make_slider_real_data(model.plugin, param_data, model.params.slider.pan);
	return out;
}

auto process(Model* model, UnitDSP* unit_dsp, const blink_VaryingData& varying, const blink_UniformData& uniform, const float* in, float* out) -> blink_Error {
	unit_dsp->block_positions.add(varying.positions, BLINK_VECTOR_SIZE);
	unit_dsp->varying.update(varying.param_data, unit_dsp->block_positions);
	const auto data = make_audio_data(*model, uniform.param_data);
	const ml::DSPVectorArray<2> in_vec(in);
	auto out_vec = blink::stereo_pan(in_vec, data.slider.pan.value, env_value::vec(unit_dsp->varying, model->params.env.pan, data.env.pan, unit_dsp->block_positions));
	out_vec *= ml::repeatRows<2>(env_value::vec(unit_dsp->varying, model->params.env.amp, data.env.amp, unit_dsp->block_positions, blink::varying::Multiply{})) * data.slider.amp.value;
	ml::storeAligned(out_vec.constRow(0), out);
	ml::storeAligned(out_vec.constRow(1), out + kFloatsPerDSPVector);
	return BLINK_OK;
}

auto reset(Model* model, UnitDSP* unit_dsp) -> void {
	unit_dsp->varying.reset();
}

} // namespace dsp
} // namespace gainer
