#pragma once

#include <godot_cpp/classes/node.hpp>
#include <lsl_cpp.h>


namespace godot {
    class LSLInput : public Node {
        GDCLASS(LSLInput, Node)

    private:
        // Target stream info
        std::string name; 
        std::string type;
        int nchannels;
        double nominal_srate;
        lsl::channel_format_t channel_format;
        std::string source_id;

        // LSL inlet
        std::unique_ptr<lsl::stream_inlet> inlet;

    protected:
        static void _bind_methods();

    public:
        LSLInput();
        ~LSLInput();

        void initialize_inlet_by_name(const String &p_name);
        void initialize_inlet_by_type(const String &p_type);
        void close_inlet();

        Array receive_sample(double timeout = 0.1);
    };
} // namespace godot

