#include "kpch.hh"
#include "Kas/Layer/Layer.hh"

namespace kas {
    Layer::Layer(const std::string& debug_name)
        : m_debug_name(debug_name) {}

    Layer::~Layer() {}
}