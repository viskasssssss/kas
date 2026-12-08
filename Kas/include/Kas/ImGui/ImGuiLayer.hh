#pragma once

#include "Kas/Layer/Layer.hh"

namespace kas {
    
    class ImGuiLayer : public Layer {
    public:
        ImGuiLayer();
        ~ImGuiLayer();

        virtual void on_attach() override;
        virtual void on_detach() override;
        virtual void on_update() override;
        virtual void on_event(Event& event) override;
    };

}
