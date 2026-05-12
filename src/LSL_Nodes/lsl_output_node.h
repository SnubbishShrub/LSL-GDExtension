#pragma once

#include <godot_cpp/classes/node.hpp>
#include <lsl_cpp.h>


namespace godot {
    class LSLOutput : public Node {
        GDCLASS(LSLOutput, Node)

    private:
        // Stream info
        std::string name; 
        std::string type;
        int nchannels;
        double nominal_srate;
        lsl::channel_format_t channel_format;
        std::string source_id;

        // LSL outlet
        std::unique_ptr<lsl::stream_outlet> outlet;

        // Methods to send samples
        // NOTE: Int 16 can't be represented in Godot 
        void send_string_sample(const PackedStringArray &sample);
        void send_int8_sample(const PackedByteArray &sample);
        void send_int16_sample(const PackedInt32Array &sample);
        void send_int32_sample(const PackedInt32Array &sample);
        void send_int64_sample(const PackedInt64Array &sample);
        void send_float32_sample(const PackedFloat32Array &sample);
        void send_double64_sample(const PackedFloat64Array &sample);

    protected:
        static void _bind_methods();

    public:
        LSLOutput();
        ~LSLOutput();

        void set_name(const String &p_name);
        String get_name() const;
        void set_type(const String &p_type);
        String get_type() const;
        void set_nchannels(int p_nchannels);
        int get_nchannels() const;
        void set_nominal_srate(double p_nominal_srate);
        double get_nominal_srate() const;
        void set_channel_format(int p_channel_format);
        int get_channel_format() const;
        void set_source_id(const String &p_source_id);
        String get_source_id() const;

        void initialize_outlet();
        void close_outlet();

        // Generic method to send a sample
        void send_sample(const Variant &sample);
    };
} // namespace godot

