#include "ChaseCameraGame.hpp"

#include <string>
#include <vector>

using base = Xna::Game;

namespace ChaseCameraSample {
    ChaseCameraGame::ChaseCameraGame() : base(), graphics_(this, Window(), Services()) {        
        graphics_.SupportedOrientations(Xna::DisplayOrientation::Portrait);

        Content()->RootDirectory("Content");
        Window()->IsMouseVisible(true);

        graphics_.PreferredBackBufferWidth(1280);
        graphics_.PreferredBackBufferHeight(720);

        camera_.DesiredPositionOffset(Xna::Vector3(0.0f, 2000.0f, 3500.0f));
        camera_.LookAtOffset(Xna::Vector3(0.0f, 150.0f, 0.0f));

        camera_.NearPlaneDistance(10.0f);
        camera_.FarPlaneDistance(100000.0f);
    }

    void ChaseCameraGame::Initialize() {
        ship_ = std::make_unique<Ship>(*GraphicsDevice());

        camera_.AspectRatio(GraphicsDevice()->Viewport().AspectRatio());

        UpdateCameraChaseTarget();
        camera_.Reset();

        base::Initialize();
    }

    void ChaseCameraGame::LoadContent() {
        spriteBatch_ = Xna::SpriteBatch(*GraphicsDevice());
        spriteFont_ = Content()->Load<Xna::SpriteFont>("gameFont");

        shipModel_ = Content()->Load<Xna::Model>("Ship");
        groundModel_ = Content()->Load<Xna::Model>("Ground");

        base::LoadContent();
    }

    void ChaseCameraGame::Update(Xna::GameTime& gameTime) {
        lastKeyboardState_ = currentKeyboardState_;
        lastGamePadState_ = currentGamePadState_;
        lastMouseState_ = currentMouseState_;

        currentKeyboardState_ = Xna::Keyboard::GetState();
        currentGamePadState_ = Xna::GamePad::GetState(Xna::PlayerIndex::One);
        currentMouseState_ = Xna::Mouse::GetState();

        if (currentKeyboardState_.IsKeyDown(Xna::Keys::Escape) ||
            currentGamePadState_.Buttons().Back() == Xna::ButtonState::Pressed) {
            Exit();
        }

        const auto viewport = GraphicsDevice()->Viewport();
        const bool touchTopLeft =
            currentMouseState_.LeftButton == Xna::ButtonState::Pressed &&
            lastMouseState_.LeftButton != Xna::ButtonState::Pressed &&
            static_cast<float>(currentMouseState_.X) < viewport.Width / 10.0f &&
            static_cast<float>(currentMouseState_.Y) < viewport.Height / 10.0f;

        if ((lastKeyboardState_.IsKeyUp(Xna::Keys::A) && currentKeyboardState_.IsKeyDown(Xna::Keys::A)) ||
            (lastGamePadState_.Buttons().A() == Xna::ButtonState::Released &&
                currentGamePadState_.Buttons().A() == Xna::ButtonState::Pressed) ||
            touchTopLeft) {
            cameraSpringEnabled_ = !cameraSpringEnabled_;
        }

        if (currentKeyboardState_.IsKeyDown(Xna::Keys::R) ||
            currentGamePadState_.Buttons().RightStick() == Xna::ButtonState::Pressed) {
            ship_->Reset();
            camera_.Reset();
        }

        ship_->Update(gameTime);
        UpdateCameraChaseTarget();

        if (cameraSpringEnabled_)
            camera_.Update(gameTime);
        else
            camera_.Reset();

        base::Update(gameTime);
    }

    void ChaseCameraGame::UpdateCameraChaseTarget() {
        camera_.ChasePosition(ship_->Position);
        camera_.ChaseDirection(ship_->Direction);
        camera_.Up(ship_->Up);
    }

    void ChaseCameraGame::Draw(Xna::GameTime& gameTime) {
        auto device = GraphicsDevice();

        device->Clear(Xna::Color::CornflowerBlue());

        device->BlendState(Xna::BlendState::Opaque());
        device->DepthStencilState(Xna::DepthStencilState::Default());
        device->SamplerStates()[0] = Xna::SamplerState::LinearWrap();

        DrawModel(shipModel_, ship_->World());
        DrawModel(groundModel_, Xna::Matrix::Identity());

        DrawOverlayText();

        base::Draw(gameTime);
    }

    void ChaseCameraGame::DrawModel(const Xna::Model& model, const Xna::Matrix& world) {
        std::vector<Xna::Matrix> transforms(model.Bones().size());
        model.CopyAbsoluteBoneTransformsTo(transforms);

        for (const auto& mesh : model.Meshes()) {
            for (const auto& effectBase : mesh.Effects()) {
                if (auto effect = Xna::BasicEffect::TryCast(effectBase)) {
                    effect->EnableDefaultLighting();
                    effect->World(transforms[mesh.ParentBone().Index()] * world);
                    effect->View(camera_.View());
                    effect->Projection(camera_.Projection());
                }
            }
            mesh.Draw();
        }
    }

    void ChaseCameraGame::DrawOverlayText() {
        spriteBatch_.Begin();

        const std::string text =
            "-Touch, Right Trigger, or Spacebar = thrust\n"
            "-Screen edges, Left Thumb Stick,\n  or Arrow keys = steer\n"
            "-Press A or touch the top left corner\n  to toggle camera spring (" +
            std::string(cameraSpringEnabled_ ? "on" : "off") + ")";

        spriteBatch_.DrawString(spriteFont_, text, Xna::Vector2(65.0f, 65.0f), Xna::Color::Black());
        spriteBatch_.DrawString(spriteFont_, text, Xna::Vector2(64.0f, 64.0f), Xna::Color::White());

        spriteBatch_.End();
    }

} // namespace ChaseCameraSample