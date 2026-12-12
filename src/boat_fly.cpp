#include "sonion/game/boat_fly.hpp"
#include <algorithm>
#include <cmath>
namespace sonion::game {
namespace {
float clamp_axis(float value) noexcept { return std::clamp(value, -1.0F, 1.0F); }
float approach(float current, float target, float amount) noexcept {
    if (current < target) return std::min(current + amount, target);
    return std::max(current - amount, target);
}
}
Vec3 BoatFlyController::step(const BoatState& boat, const BoatInput& input, const BoatFlySettings& settings, float delta_seconds) noexcept {
    if (!boat.in_boat) return boat.velocity;
    const float dt = std::clamp(delta_seconds, 0.0F, 0.05F);
    const float forward = clamp_axis(input.forward), strafe = clamp_axis(input.strafe), vertical = clamp_axis(input.vertical);
    const float magnitude = std::sqrt(forward * forward + strafe * strafe);
    const float normalizer = magnitude > 1.0F ? 1.0F / magnitude : 1.0F;
    const float target_x = strafe * normalizer * settings.horizontal_speed;
    const float target_z = forward * normalizer * settings.horizontal_speed;
    const float target_y = vertical * settings.vertical_speed;
    const float acceleration = std::max(0.0F, settings.acceleration) * dt;
    return {approach(boat.velocity.x, target_x, acceleration), approach(boat.velocity.y, target_y, acceleration), approach(boat.velocity.z, target_z, acceleration)};
}
} // namespace sonion::game
