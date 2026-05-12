#include "LSL_Nodes/lsl_input_node.h"
#include <godot_cpp/core/class_db.hpp>
#include <chrono>
#include <thread>


using namespace godot;

void LSLInput::_bind_methods() {
	ClassDB::bind_method(D_METHOD("initialize_inlet_by_name", "name"), &LSLInput::initialize_inlet_by_name);
	ClassDB::bind_method(D_METHOD("initialize_inlet_by_type", "type"), &LSLInput::initialize_inlet_by_type);
	ClassDB::bind_method(D_METHOD("close_inlet"), &LSLInput::close_inlet);

	ClassDB::bind_method(D_METHOD("receive_sample", "timeout"), &LSLInput::receive_sample, DEFVAL(0.1));
}

LSLInput::LSLInput() {
	name = "";
	type = "";
	nchannels = 1;
	nominal_srate = lsl::IRREGULAR_RATE;
	channel_format = lsl::cf_undefined;
	source_id = "";
}

LSLInput::~LSLInput() {
	close_inlet();
}

void LSLInput::initialize_inlet_by_name(const String &p_name) {
	if (inlet) {
		WARN_PRINT("Inlet already initialized.");
		return;
	}

	std::vector<lsl::stream_info> results = lsl::resolve_stream("name", p_name.utf8().get_data());
	if (results.empty()) {
		WARN_PRINT("No stream found with name: " + p_name);
		return;
	};

	inlet = std::make_unique<lsl::stream_inlet>(results[0]);
	name = results[0].name();
	type = results[0].type();
	nchannels = results[0].channel_count();
	nominal_srate = results[0].nominal_srate();
	channel_format = results[0].channel_format();
	source_id = results[0].source_id();
	print_line("LSL inlet initialized with name: " + String(name.c_str()));
}

void LSLInput::initialize_inlet_by_type(const String &p_type) {
	if (inlet) {
		//WARN_PRINT("Inlet already initialized.");
		return;
	}

	std::vector<lsl::stream_info> results = lsl::resolve_stream("type", p_type.utf8().get_data());
	if (results.empty()) {
		WARN_PRINT("No stream found with type: " + p_type);
		return;
	};

	inlet = std::make_unique<lsl::stream_inlet>(results[0]);
	name = results[0].name();
	type = results[0].type();
	nchannels = results[0].channel_count();
	nominal_srate = results[0].nominal_srate();
	channel_format = results[0].channel_format();
	source_id = results[0].source_id();
	print_line("LSL inlet initialized with type: " + String(type.c_str()));
}

void LSLInput::close_inlet() {
	if (!inlet) {
		WARN_PRINT("Inlet not initialized.");
		return;
	}
	inlet.reset();
	print_line("LSL inlet closed.");
}

Array LSLInput::receive_sample(double timeout) {
	if (!inlet) {
		WARN_PRINT("Inlet not initialized.");
		return Array();
	}
	Array result;
	switch (channel_format) {
		case lsl::cf_string: {
			std::vector<std::string> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(String(s.c_str()));
			}
			break;
		}
		case lsl::cf_int8: {
			std::vector<char> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(int(s));
			}
			break;
		}
		case lsl::cf_int16: {
			std::vector<int16_t> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(int(s));
			}
			break;
		}
		case lsl::cf_int32: {
			std::vector<int32_t> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(int(s));
			}
			break;
		}
		case lsl::cf_int64: {
			std::vector<int64_t> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(int64_t(s));
			}
			break;
		}
		case lsl::cf_float32: {
			std::vector<float> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(s);
			}
			break;
		}
		case lsl::cf_double64: {
			std::vector<double> sample;
			inlet->pull_sample(sample, timeout);
			if (sample.empty()) {
				WARN_PRINT("Timed out.");
				return Array();
			}
			for (const auto &s : sample) {
				result.append(double(s));
			}
			break;
		}
		default:
			WARN_PRINT("Unsupported channel format.");
			return Array();
	}
	return result;
}