//
// Created by Joshua Audia on 3/26/26.
//

#pragma once

#pragma once

namespace RayTracer {
    class Layer
    {
    public:
        virtual ~Layer() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}

        virtual void OnUpdate(float ts) {}
        virtual void OnUIRender() {}
    };

}