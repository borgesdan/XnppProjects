#include "ChaseCamera.hpp"

namespace ChaseCameraSample {

    void ChaseCamera::UpdateWorldPositions() {
        Xna::Matrix transform = Xna::Matrix::Identity();
        transform.Forward(chaseDirection_);
        transform.Up(up_);
        transform.Right(Xna::Vector3::Cross(up_, chaseDirection_));

        desiredPosition_ = chasePosition_ +
            Xna::Vector3::TransformNormal(desiredPositionOffset_, transform);
        lookAt_ = chasePosition_ +
            Xna::Vector3::TransformNormal(lookAtOffset_, transform);
    }

    void ChaseCamera::UpdateMatrices() {
        view_ = Xna::Matrix::CreateLookAt(position_, lookAt_, up_);
        projection_ = Xna::Matrix::CreatePerspectiveFieldOfView(
            fieldOfView_, aspectRatio_, nearPlaneDistance_, farPlaneDistance_);
    }

    void ChaseCamera::Reset() {
        UpdateWorldPositions();
        velocity_ = Xna::Vector3::Zero();
        position_ = desiredPosition_;
        UpdateMatrices();
    }

    void ChaseCamera::Update(const Xna::GameTime& gameTime) {
        UpdateWorldPositions();

        const float elapsed = static_cast<float>(gameTime.ElapsedGameTime.TotalSeconds());

        const Xna::Vector3 stretch = position_ - desiredPosition_;
        const Xna::Vector3 force = -stiffness_ * stretch - damping_ * velocity_;

        const Xna::Vector3 acceleration = force / mass_;
        velocity_ += acceleration * elapsed;
        position_ += velocity_ * elapsed;

        UpdateMatrices();
    }

} // namespace ChaseCameraSample