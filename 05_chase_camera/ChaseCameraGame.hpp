#pragma once

#include <memory>
#include <Xna/Framework.hpp>

#include "ChaseCamera.hpp"
#include "Ship.hpp"

namespace ChaseCameraSample {

    class ChaseCameraGame : public Xna::Game {
    public:
        ChaseCameraGame();

    protected:
        void Initialize() override;
        void LoadContent() override;
        void Update(Xna::GameTime& gameTime) override;
        void Draw(Xna::GameTime& gameTime) override;

    private:
        void UpdateCameraChaseTarget();
        void DrawModel(const Xna::Model& model, const Xna::Matrix& world);
        void DrawOverlayText();

        Xna::GraphicsDeviceManager graphics_;
        Xna::SpriteBatch spriteBatch_;
        Xna::SpriteFont spriteFont_;

        Xna::KeyboardState lastKeyboardState_;
        Xna::GamePadState lastGamePadState_;
        Xna::MouseState lastMouseState_;
        Xna::KeyboardState currentKeyboardState_;
        Xna::GamePadState currentGamePadState_;
        Xna::MouseState currentMouseState_;

        std::unique_ptr<Ship> ship_;
        ChaseCamera camera_;

        Xna::Model shipModel_;
        Xna::Model groundModel_;

        bool cameraSpringEnabled_ = true;

        using base = Xna::Game();
    };

} // namespace ChaseCameraSample