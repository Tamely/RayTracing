//
// Created by Joshua Audia on 3/26/26.
//

#pragma once

#include "KeyCodes.h"

#include <glm/glm.hpp>

namespace RayTracer {

    class Input
    {
    public:
        static bool IsKeyDown(KeyCode keycode);
        static bool IsMouseButtonDown(MouseButton button);

        static glm::vec2 GetMousePosition();

        static void SetCursorMode(CursorMode mode);
    };

}