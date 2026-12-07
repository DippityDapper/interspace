#include "interspace/client/camera/Camera.hpp"

#include "igneous/input/Input.hpp"
#include "igneous/rendering/Window.hpp"

#include <algorithm>

namespace Interspace::Client
{
    Camera::Camera()
    {
        targetPosition = position;
        targetZoom = zoom;
        oldViewport = Engine::Window::viewport;
    }

    Camera::Camera(float x, float y, float zoom) : Engine::Camera(x, y, zoom)
    {
        targetPosition = position;
        targetZoom = zoom;
        oldViewport = Engine::Window::viewport;
    }

    void Camera::Update(double delta)
    {
        float tPos = std::min(static_cast<float>(delta) * panSpeed, 1.0f);
        float tZoom = std::min(static_cast<float>(delta) * zoomSpeed, 1.0f);

        Engine::Vec2<float> velocityNorm = velocity.Normalized();
        targetPosition.y += velocityNorm.y * (moveSpeed * 32 / zoom) * moveSpeedMultiplier * delta;
        targetPosition.x += velocityNorm.x * (moveSpeed * 32 / zoom) * moveSpeedMultiplier * delta;

        if (targetPosition != position)
        {
            position = position + (targetPosition - position) * tPos;
            if (position.DistanceTo(targetPosition) <= 2.0f)
                position = targetPosition;

            if (limitBounds)
                targetPosition = ClampToBounds(targetPosition, targetZoom);
        }
        if (targetZoom != zoom)
        {
            zoom = zoom + (targetZoom - zoom) * tZoom;
            if (std::abs(targetZoom - zoom) < 0.01f)
                zoom = targetZoom;

            if (limitBounds)
                targetZoom = ClampToBounds(targetZoom);
        }
    }

    void Camera::HandleInputs(Engine::InputLayer& layer)
    {
        if (layer.Is("gameplay"))
        {
            if (Engine::Input::IsKeyJustPressed(Engine::Keys::LShift))
                moveSpeedMultiplier = 2;
            if (Engine::Input::IsKeyJustReleased(Engine::Keys::LShift))
                moveSpeedMultiplier = 1;

            velocity.x = 0;
            velocity.y = 0;
            if (Engine::Input::IsKeyDown(Engine::Keys::W))
                velocity.y -= 1;
            if (Engine::Input::IsKeyDown(Engine::Keys::S))
                velocity.y += 1;
            if (Engine::Input::IsKeyDown(Engine::Keys::A))
                velocity.x -= 1;
            if (Engine::Input::IsKeyDown(Engine::Keys::D))
                velocity.x += 1;

            if (Engine::Input::IsMouseButtonDown(Engine::MouseButtons::Middle))
            {
                Engine::Vec2<float> mouseVel = Engine::Input::GetMouseVelocity();
                targetPosition.x -= mouseVel.x / zoom;
                targetPosition.y -= mouseVel.y / zoom;
                targetPosition = ClampToBounds(targetPosition);
            }

            Engine::Vec2<float> mouseWheelVel = Engine::Input::GetMouseWheelVelocity();
            if (mouseWheelVel.y > 0)
                targetZoom *= 1.1f;
            else if (mouseWheelVel.y < 0)
                targetZoom *= 0.9f;

            if (targetZoom < minZoom)
                targetZoom = minZoom;
            if (targetZoom > maxZoom)
                targetZoom = maxZoom;

            if (limitBounds)
            {
                targetZoom = ClampToBounds(targetZoom);
                targetPosition = ClampToBounds(targetPosition, targetZoom);
            }

            if (Engine::Input::IsWindowResized())
            {
                Engine::Vec2<int> newViewport = Engine::Window::viewport;

                float newViewportW = newViewport.x;

                float oldZoom = targetZoom;
                float oldViewportW = oldViewport.x;

                float oldVisibleWorldW = oldViewportW / oldZoom;

                float newZoom = newViewportW / oldVisibleWorldW;

                newZoom = std::clamp(newZoom, minZoom, maxZoom);

                targetZoom = newZoom;
                oldViewport = newViewport;
            }
        }
    }
}
