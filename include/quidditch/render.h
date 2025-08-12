#pragma once
#include "common_types.h"

namespace quidditch
{
class RenderInterface
{
public:
    virtual ~RenderInterface() = default;

    /**
     * Renders the scene.
     * This method should be implemented to render the shapes in the scene.
     */
    virtual void Render(Scene_t scene) = 0;

    virtual void ZoomIn() = 0;
    virtual void ZoomOut() = 0;
    virtual void Pan() = 0;
    /**
     * Clears the rendered scene.
     * This method should be implemented to clear the current rendering context.
     */
    virtual void Clear() = 0;
};
}