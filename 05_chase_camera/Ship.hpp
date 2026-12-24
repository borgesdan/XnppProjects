#pragma once

#include <Xna/Framework.hpp>

namespace ChaseCameraSample {

    class Ship {
    public:
        explicit Ship(Xna::GraphicsDevice& device);

        void Reset();
        void Update(const Xna::GameTime& gameTime);

        Xna::Vector3 Position = Xna::Vector3::Zero();
        Xna::Vector3 Direction = Xna::Vector3::Forward();
        Xna::Vector3 Up = Xna::Vector3::Up();
        Xna::Vector3 Velocity = Xna::Vector3::Zero();

        const Xna::Vector3& Right() const noexcept { return right_; }
        const Xna::Matrix& World() const noexcept { return world_; }

    private:
        bool TouchLeft() const;
        bool TouchRight() const;
        bool TouchDown() const;
        bool TouchUp() const;

        static constexpr float MinimumAltitude = 1050.0f;
        static constexpr float RotationRate = 1.5f;
        static constexpr float Mass = 1.0f;
        static constexpr float ThrustForce = 24000.0f;
        static constexpr float DragFactor = 0.97f;

        Xna::GraphicsDevice& graphicsDevice_;
        Xna::Vector3 right_ = Xna::Vector3::Right();
        Xna::Matrix world_ = Xna::Matrix::Identity();
    };

} // namespace ChaseCameraSample