#pragma once

#include <Xna/Framework.hpp>

namespace ChaseCameraSample {

    class ChaseCamera {
    public:
        ChaseCamera() = default;

        // Chased object properties
        const Xna::Vector3& ChasePosition() const noexcept { return chasePosition_; }
        void ChasePosition(const Xna::Vector3& value) noexcept { chasePosition_ = value; }

        const Xna::Vector3& ChaseDirection() const noexcept { return chaseDirection_; }
        void ChaseDirection(const Xna::Vector3& value) noexcept { chaseDirection_ = value; }

        const Xna::Vector3& Up() const noexcept { return up_; }
        void Up(const Xna::Vector3& value) noexcept { up_ = value; }

        // Desired camera positioning
        const Xna::Vector3& DesiredPositionOffset() const noexcept { return desiredPositionOffset_; }
        void DesiredPositionOffset(const Xna::Vector3& value) noexcept { desiredPositionOffset_ = value; }

        Xna::Vector3 DesiredPosition() {
            UpdateWorldPositions();
            return desiredPosition_;
        }

        const Xna::Vector3& LookAtOffset() const noexcept { return lookAtOffset_; }
        void LookAtOffset(const Xna::Vector3& value) noexcept { lookAtOffset_ = value; }

        Xna::Vector3 LookAt() {
            UpdateWorldPositions();
            return lookAt_;
        }

        // Camera physics
        float Stiffness() const noexcept { return stiffness_; }
        void Stiffness(float value) noexcept { stiffness_ = value; }

        float Damping() const noexcept { return damping_; }
        void Damping(float value) noexcept { damping_ = value; }

        float Mass() const noexcept { return mass_; }
        void Mass(float value) noexcept { mass_ = value; }

        // Current camera properties
        const Xna::Vector3& Position() const noexcept { return position_; }
        const Xna::Vector3& Velocity() const noexcept { return velocity_; }

        // Perspective properties
        float AspectRatio() const noexcept { return aspectRatio_; }
        void AspectRatio(float value) noexcept { aspectRatio_ = value; }

        float FieldOfView() const noexcept { return fieldOfView_; }
        void FieldOfView(float value) noexcept { fieldOfView_ = value; }

        float NearPlaneDistance() const noexcept { return nearPlaneDistance_; }
        void NearPlaneDistance(float value) noexcept { nearPlaneDistance_ = value; }

        float FarPlaneDistance() const noexcept { return farPlaneDistance_; }
        void FarPlaneDistance(float value) noexcept { farPlaneDistance_ = value; }

        // Matrix properties
        const Xna::Matrix& View() const noexcept { return view_; }
        const Xna::Matrix& Projection() const noexcept { return projection_; }

        void Reset();
        void Update(const Xna::GameTime& gameTime);

    private:
        void UpdateWorldPositions();
        void UpdateMatrices();

        Xna::Vector3 chasePosition_ = Xna::Vector3::Zero();
        Xna::Vector3 chaseDirection_ = Xna::Vector3::Forward();
        Xna::Vector3 up_ = Xna::Vector3::Up();

        Xna::Vector3 desiredPositionOffset_{ 0.0f, 2.0f, 2.0f };
        Xna::Vector3 desiredPosition_ = Xna::Vector3::Zero();

        Xna::Vector3 lookAtOffset_{ 0.0f, 2.8f, 0.0f };
        Xna::Vector3 lookAt_ = Xna::Vector3::Zero();

        float stiffness_ = 1800.0f;
        float damping_ = 600.0f;
        float mass_ = 50.0f;

        Xna::Vector3 position_ = Xna::Vector3::Zero();
        Xna::Vector3 velocity_ = Xna::Vector3::Zero();

        float aspectRatio_ = 4.0f / 3.0f;
        float fieldOfView_ = Xna::MathHelper::ToRadians(45.0f);
        float nearPlaneDistance_ = 1.0f;
        float farPlaneDistance_ = 100000.0f;

        Xna::Matrix view_ = Xna::Matrix::Identity();
        Xna::Matrix projection_ = Xna::Matrix::Identity();
    };

} // namespace ChaseCameraSample