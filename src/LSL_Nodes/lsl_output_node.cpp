#include "LSL_Nodes/lsl_output_node.h"
#include <godot_cpp/core/class_db.hpp>
#include <chrono>
#include <thread>


using namespace godot;

void LSLOutput::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_name"), &LSLOutput::get_name);
	ClassDB::bind_method(D_METHOD("set_name", "p_name"), &LSLOutput::set_name);
	ClassDB::bind_method(D_METHOD("get_type"), &LSLOutput::get_type);
	ClassDB::bind_method(D_METHOD("set_type", "p_type"), &LSLOutput::set_type);
	ClassDB::bind_method(D_METHOD("get_nchannels"), &LSLOutput::get_nchannels);
	ClassDB::bind_method(D_METHOD("set_nchannels", "p_nchannels"), &LSLOutput::set_nchannels);
	ClassDB::bind_method(D_METHOD("get_nominal_srate"), &LSLOutput::get_nominal_srate);
	ClassDB::bind_method(D_METHOD("set_nominal_srate", "p_nominal_srate"), &LSLOutput::set_nominal_srate);
	ClassDB::bind_method(D_METHOD("get_channel_format"), &LSLOutput::get_channel_format);
	ClassDB::bind_method(D_METHOD("set_channel_format", "p_channel_format"), &LSLOutput::set_channel_format);
	ClassDB::bind_method(D_METHOD("get_source_id"), &LSLOutput::get_source_id);
	ClassDB::bind_method(D_METHOD("set_source_id", "p_source_id"), &LSLOutput::set_source_id);

	ClassDB::bind_method(D_METHOD("initialize_outlet"), &LSLOutput::initialize_outlet);
	ClassDB::bind_method(D_METHOD("close_outlet"), &LSLOutput::close_outlet);

	//ClassDB::bind_method(D_METHOD("send_test", "message"), &LSLOutput::send_test);
	ClassDB::bind_method(D_METHOD("send_sample", "sample"), &LSLOutput::send_sample);

	ADD_PROPERTY(PropertyInfo(Variant::STRING, "name"), "set_name", "get_name");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "type"), "set_type", "get_type");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "nchannels"), "set_nchannels", "get_nchannels");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "nominal_srate"), "set_nominal_srate", "get_nominal_srate");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "channel_format", PROPERTY_HINT_ENUM, "Undefined,Float32,Double64,String,Int32,Int16,Int8,Int64"), "set_channel_format", "get_channel_format");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "source_id"), "set_source_id", "get_source_id");

}

LSLOutput::LSLOutput() {
	name = "GodotOutputStream";
	type = "GodotStream";
	nchannels = 1;
	nominal_srate = lsl::IRREGULAR_RATE;
	channel_format = lsl::cf_string;
	source_id = "godot_output_stream";
}

LSLOutput::~LSLOutput() {
	close_outlet();
}

void LSLOutput::initialize_outlet() {
	if (outlet) {
		WARN_PRINT("Outlet already initialized.");
		return;
	}
	lsl::stream_info info(name, type, nchannels, nominal_srate, channel_format, source_id);
	outlet = std::make_unique<lsl::stream_outlet>(info);
	print_line("LSL outlet initialized with name: " + get_name() + ", type: " + get_type() + ", nchannels: " \
	+ String::num(nchannels) + ", nominal_srate: " + String::num(nominal_srate) + ", channel_format: " + String::num(channel_format) + ", source_id: " + get_source_id());
}

void LSLOutput::close_outlet() {
	if (!outlet) {
		WARN_PRINT("Outlet not initialized.");
		return;
	}
	outlet.reset();
	print_line("LSL outlet closed.");
}


#pragma region Sample Sending Methods
// Generic method to send a sample. Matches channel format to corresponding method
void LSLOutput::send_sample(const Variant &sample) {
	if (!outlet) {
		WARN_PRINT("Outlet not initialized. Send failed.");
		return;
	}
	switch (channel_format) {
		case lsl::cf_string:
			if (sample.get_type() == Variant::PACKED_STRING_ARRAY) {
				send_string_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedStringArray.");
			}
			break;
		case lsl::cf_int8:
			if (sample.get_type() == Variant::PACKED_BYTE_ARRAY) {
				send_int8_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedByteArray.");
			}
			break;
		case lsl::cf_int16:
			if (sample.get_type() == Variant::PACKED_INT32_ARRAY) {
				send_int16_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedInt32Array (for int16).");
			}
			break;
		case lsl::cf_int32:
			if (sample.get_type() == Variant::PACKED_INT32_ARRAY) {
				send_int32_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedInt32Array.");
			}
			break;
		case lsl::cf_int64:
			if (sample.get_type() == Variant::PACKED_INT64_ARRAY) {
				send_int64_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedInt64Array.");
			}
			break;
		case lsl::cf_float32:
			if (sample.get_type() == Variant::PACKED_FLOAT32_ARRAY) {
				send_float32_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedFloat32Array.");
			}
			break;
		case lsl::cf_double64:
			if (sample.get_type() == Variant::PACKED_FLOAT64_ARRAY) {
				send_double64_sample(sample);
			} else {
				WARN_PRINT("Sample type does not match channel format. Expected PackedFloat64Array.");
			}
			break;
		default:
			WARN_PRINT("Unsupported channel format. Sample not sent.");
	}
}

//	Sends a sample of strings through the LSL outlet.
//	Sample is provided as a PackedStringArray
void LSLOutput::send_string_sample(const PackedStringArray &sample) {
	std::vector<std::string> str_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		str_sample.push_back(std::string(sample[i].utf8().get_data()));
	}

	if (str_sample.size() < nchannels) {
		str_sample.resize(nchannels, "");
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with empty strings.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(str_sample);
}

// Sends a sample of chars through the LSL outlet.
// Sample is provided as a PackedByteArray
void LSLOutput::send_int8_sample(const PackedByteArray &sample) {
	std::vector<char> int_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		int_sample.push_back(static_cast<char>(sample[i]));
	}

	if (int_sample.size() < nchannels) {
		int_sample.resize(nchannels, 0);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(int_sample);
}

// Sends a sample of int16s through the LSL outlet.
// Sample is provided as a PackedInt32Array
void LSLOutput::send_int16_sample(const PackedInt32Array &sample) {
	std::vector<int16_t> int_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		int_sample.push_back(static_cast<int16_t>(sample[i]));
	}

	if (int_sample.size() < nchannels) {
		int_sample.resize(nchannels, 0);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(int_sample);
}

// Sends a sample of int32s through the LSL outlet.
// Sample is provided as a PackedInt32Array
void LSLOutput::send_int32_sample(const PackedInt32Array &sample) {
	std::vector<int> int_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		int_sample.push_back(static_cast<int32_t>(sample[i]));
	}

	if (int_sample.size() < nchannels) {
		int_sample.resize(nchannels, 0);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(int_sample);
}

// Sends a sample of int64s through the LSL outlet.
// Sample is provided as a PackedInt64Array
void LSLOutput::send_int64_sample(const PackedInt64Array &sample) {
	std::vector<int64_t> int_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		int_sample.push_back(static_cast<int64_t>(sample[i]));
	}

	if (int_sample.size() < nchannels) {
		int_sample.resize(nchannels, 0);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(int_sample);
}

// Sends a sample of float32s through the LSL outlet.
// Sample is provided as a PackedFloat32Array
void LSLOutput::send_float32_sample(const PackedFloat32Array &sample) {
	std::vector<float> float_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		float_sample.push_back(static_cast<float>(sample[i]));
	}

	if (float_sample.size() < nchannels) {
		float_sample.resize(nchannels, 0.0f);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(float_sample);
}

// Sends a sample of float64s through the LSL outlet.
// Sample is provided as a PackedFloat64Array
void LSLOutput::send_double64_sample(const PackedFloat64Array &sample) {
	std::vector<double> float_sample;
	for (int i = 0; i < sample.size() && i < nchannels; i++) {
		float_sample.push_back(static_cast<double>(sample[i]));
	}

	if (float_sample.size() < nchannels) {
		float_sample.resize(nchannels, 0.0);
		WARN_PRINT("Sample size is smaller than channel count. Empty channels filled with zeros.");
	}
	if (nchannels < sample.size()) {
		WARN_PRINT("Sample size is larger than channel count. Extra channels will be ignored.");
	}

	outlet->push_sample(float_sample);
}
#pragma endregion

#pragma region Getters and Setters
void LSLOutput::set_name(const String &p_name) {
	name = std::string(p_name.utf8().get_data());
}

String LSLOutput::get_name() const {
	return String(name.c_str());
}

void LSLOutput::set_type(const String &p_type) {
	type = std::string(p_type.utf8().get_data());
}

String LSLOutput::get_type() const {
	return String(type.c_str());
}

void LSLOutput::set_nchannels(int p_nchannels) {
	nchannels = p_nchannels;
}

int LSLOutput::get_nchannels() const {
	return nchannels;
}

void LSLOutput::set_nominal_srate(double p_nominal_srate) {
	nominal_srate = p_nominal_srate;
}

double LSLOutput::get_nominal_srate() const {
	return nominal_srate;
}

void LSLOutput::set_channel_format(int p_channel_format) {
	channel_format = static_cast<lsl::channel_format_t>(p_channel_format);
}

int LSLOutput::get_channel_format() const {
	return static_cast<int>(channel_format);
}

void LSLOutput::set_source_id(const String &p_source_id) {
	source_id = std::string(p_source_id.utf8().get_data());
}

String LSLOutput::get_source_id() const {
	return String(source_id.c_str());
}
#pragma endregion