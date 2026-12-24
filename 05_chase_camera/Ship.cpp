#include "Ship.hpp"

#include <algorithm>


namespace ChaseCameraSample {

    Ship::Ship(Xna::GraphicsDevice& device)
        : graphicsDevice_(device) {
        Reset();
    }

    void Ship::Reset() {
        Position = Xna::Vector3(0.0f, MinimumAltitude, 0.0f);
        Direction = Xna::Vector3::Forward();
        Up = Xna::Vector3::Up();
        right_ = Xna::Vector3::Right();
        Velocity = Xna::Vector3::Zero();
        world_ = Xna::Matrix::Identity();
    }

    bool Ship::TouchLeft() const {
        const auto mouseState = Xna::Mouse::GetState();
        return mouseState.LeftButton == Xna::ButtonState::Pressed &&
            static_cast<float>(mouseState.X) <= graphicsDevice_.Viewport().Width / 3.0f;
    }

    bool Ship::TouchRight() const {
        const auto mouseState = Xna::Mouse::GetState();
        return mouseState.LeftButton == Xna::ButtonState::Pressed &&
            static_cast<float>(mouseState.X) >= 2.0f * graphicsDevice_.Viewport().Width / 3.0f;
    }

    bool Ship::TouchDown() const {
        const auto mouseState = Xna::Mouse::GetState();
        return mouseState.LeftButton == Xna::ButtonState::Pressed &&
            static_cast<float>(mouseState.Y) <= graphicsDevice_.Viewport().Height / 3.0f;
    }

    bool Ship::TouchUp() const {
        const auto mouseState = Xna::Mouse::GetState();
        return mouseState.LeftButton == Xna::ButtonState::Pressed &&
            static_cast<float>(mouseState.Y) >= 2.0f * graphicsDevice_.Viewport().Height / 3.0f;
    }

    void Ship::Update(const Xna::GameTime& gameTime) {
        const auto keyboardState = Xna::Keyboard::GetState();
        const auto gamePadState = Xna::GamePad::GetState(Xna::PlayerIndex::One);
        const auto mouseState = Xna::Mouse::GetState();

        const float elapsed = static_cast<float>(gameTime.ElapsedGameTime.TotalSeconds());

        Xna::Vector2 rotationAmount = -gamePadState.ThumbSticks().Left();
        if (keyboardState.IsKeyDown(Xna::Keys::Left) || TouchLeft())
            rotationAmount.X = 1.0f;
        if (keyboardState.IsKeyDown(Xna::Keys::Right) || TouchRight())
            rotationAmount.X = -1.0f;
        if (keyboardState.IsKeyDown(Xna::Keys::Up) || TouchUp())
            rotationAmount.Y = -1.0f;
        if (keyboardState.IsKeyDown(Xna::Keys::Down) || TouchDown())
            rotationAmount.Y = 1.0f;

        rotationAmount = rotationAmount * RotationRate * elapsed;

        if (Up.Y < 0.0f)
            rotationAmount.X = -rotationAmount.X;

        const Xna::Matrix rotationMatrix =
            Xna::Matrix::CreateFromAxisAngle(right_, rotationAmount.Y) *
            Xna::Matrix::CreateRotationY(rotationAmount.X);

        Direction = Xna::Vector3::TransformNormal(Direction, rotationMatrix);
        Up = Xna::Vector3::TransformNormal(Up, rotationMatrix);

        Direction.Normalize();
        Up.Normalize();

        right_ = Xna::Vector3::Cross(Direction, Up);
        Up = Xna::Vector3::Cross(right_, Direction);

        float thrustAmount = gamePadState.Triggers().Right();
        if (keyboardState.IsKeyDown(Xna::Keys::Space) || mouseState.LeftButton == Xna::ButtonState::Pressed)
            thrustAmount = 1.0f;

        const Xna::Vector3 force = Direction * thrustAmount * ThrustForce;
        const Xna::Vector3 acceleration = force / Mass;
        Velocity += acceleration * elapsed;
        Velocity *= DragFactor;
        Position += Velocity * elapsed;

        Position.Y = std::max(Position.Y, MinimumAltitude);

        world_ = Xna::Matrix::Identity();
        world_.Forward(Direction);
        world_.Up(Up);
        world_.Right(right_);
        world_.Translation(Position);
    }

} // namespace ChaseCameraSample