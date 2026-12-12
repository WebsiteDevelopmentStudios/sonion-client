#pragma once

namespace sonion::game {
struct Vec3 { float x{}; float y{}; float z{}; };
struct BoatInput { float forward{}; float strafe{}; float vertical{}; };
struct BoatFlySettings { float horizontal_speed{8.0F}; float vertical_speed{5.0F}; float acceleration{18.0F}; };
struct BoatState { Vec3 velocity{}; bool in_boat{false}; };
class BoatFlyController {
public:
    static Vec3 step(const BoatState& boat, const BoatInput& input, const BoatFlySettings& settings, float delta_seconds) noexcept;
};
} // namespace sonion::game
