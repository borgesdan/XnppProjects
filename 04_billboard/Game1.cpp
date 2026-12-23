#include <Xna/Framework.hpp>
#include <Xna/Framework/Graphics/Graphics.hpp>

using namespace Xna;

class BillboardGame : public Game {
public:
	BillboardGame()
		: Game()
		, graphics(this, Window(), Services()) {
		Content()->RootDirectory("Content");
		graphics.PreferredBackBufferWidth(1280);
		graphics.PreferredBackBufferHeight(720);
	}

	void LoadContent() override {
		landscape = Content()->Load<Model>("landscape");
		base::LoadContent();
	}

	void Update(GameTime& gameTime) override {
		HandleInput();
		UpdateCamera(gameTime);
		base::Update(gameTime);
	}

	void Draw(GameTime& gameTime) override {
		auto* device = graphics.GraphicsDevice();
		device->Clear(Color::CornflowerBlue());

		// Matrizes de câmera
		const Matrix view = Matrix::CreateLookAt(
			cameraPosition,
			cameraPosition + cameraFront,
			Vector3::Up());

		const Matrix projection = Matrix::CreatePerspectiveFieldOfView(
			MathHelper::PI / 4.0f,
			device->Viewport().AspectRatio(),
			1.0f,
			10000.0f);

		Vector3 lightDirection(3.0f, -1.0f, 1.0f);
		lightDirection.Normalize();
		const Vector3 lightColor(0.3f, 0.4f, 0.2f);

		// Tempo reduzido para deixar o vento mais suave
		const float time = static_cast<float>(gameTime.TotalGameTime.TotalSeconds()) * 0.333f;

		// 1. Terreno (BasicEffect)
		for (auto& mesh : landscape.Meshes()) {
			if (mesh.Name() == "Billboards") {
				continue;
			}

			for (const auto& effect : mesh.Effects()) {
				if (auto basic = BasicEffect::TryCast(effect)) {
					basic->View(view);
					basic->Projection(projection);
					basic->LightingEnabled(true);

					basic->DirectionalLight0().Enabled(true);
					basic->DirectionalLight0().Direction(lightDirection);
					basic->DirectionalLight0().DiffuseColor(lightColor);

					basic->AmbientLightColor(Vector3(0.1f, 0.2f, 0.1f));
				}
			}

			device->BlendState(BlendState::Opaque());
			device->DepthStencilState(DepthStencilState::Default());
			device->RasterizerState(RasterizerState::CullCounterClockwise());

			mesh.Draw();
		}

		// 2. Billboards (EffectMaterial em 2 passes: opaco + bordas translúcidas)
		auto setBillboardParam = [](const Effect& effect, std::string_view name, auto const& value) {
			if (const auto* param = effect.Parameters()[name]) {
				const_cast<EffectParameter*>(param)->SetValue(value);
			}
			};

		const Vector4 eyePos(cameraPosition.X, cameraPosition.Y, cameraPosition.Z, 1.0f);
		const Vector4 windParams(time, 0.1f, 2.5f, 1.5f); // x: WindTime, y: WaveSize, z: Randomness, w: Speed
		const Vector4 windDir(1.0f, 0.0f, 0.2f, 0.0f);
		const Vector4 lightDir4(lightDirection.X, lightDirection.Y, lightDirection.Z, 0.0f);

		for (auto& mesh : landscape.Meshes()) {
			if (mesh.Name() != "Billboards") {
				continue;
			}

			// Passo 1: pixels quase opacos (escreve profundidade)
			for (const auto& effect : mesh.Effects()) {
				if (auto mat = EffectMaterial::TryCast(effect)) {
					setBillboardParam(*mat, "u_billboardView", view);
					setBillboardParam(*mat, "u_billboardProj", projection);
					setBillboardParam(*mat, "u_eyePosition", eyePos);
					setBillboardParam(*mat, "u_windParams", windParams);
					setBillboardParam(*mat, "u_windDirection", windDir);
					setBillboardParam(*mat, "u_lightDirection", lightDir4);

					// x: threshold, y: direction (1 = opaco, -1 = franja translúcida)
					setBillboardParam(*mat, "u_alphaTest", Vector4(0.95f, 1.0f, 0.0f, 0.0f));
				}
			}

			device->BlendState(BlendState::Opaque());
			device->DepthStencilState(DepthStencilState::Default());
			device->RasterizerState(RasterizerState::CullNone());
			device->SamplerStates()[0] = SamplerState::LinearClamp();

			mesh.Draw();

			// Passo 2: bordas translúcidas (lê profundidade, não escreve)
			for (const auto& effect : mesh.Effects()) {
				if (auto mat = EffectMaterial::TryCast(effect)) {
					setBillboardParam(*mat, "u_alphaTest", Vector4(0.95f, -1.0f, 0.0f, 0.0f));
				}
			}

			device->BlendState(BlendState::NonPremultiplied());
			device->DepthStencilState(DepthStencilState::DepthRead());

			mesh.Draw();
		}

		base::Draw(gameTime);
	}

private:
	void HandleInput() {
		currentKeyboardState = Keyboard::GetState();
		currentGamePadState = GamePad::GetState(PlayerIndex::One);

		if (currentKeyboardState.IsKeyDown(Keys::Escape) ||
			currentGamePadState.Buttons().Back() == ButtonState::Pressed) {
			Exit();
		}
	}

	void UpdateCamera(GameTime& gameTime) {
		const float time = static_cast<float>(gameTime.ElapsedGameTime.TotalMilliseconds());

		float pitch = -currentGamePadState.ThumbSticks().Right().Y * time * 0.001f;
		float turn = -currentGamePadState.ThumbSticks().Right().X * time * 0.001f;

		if (currentKeyboardState.IsKeyDown(Keys::Up))    pitch += time * 0.001f;
		if (currentKeyboardState.IsKeyDown(Keys::Down))  pitch -= time * 0.001f;
		if (currentKeyboardState.IsKeyDown(Keys::Left))  turn += time * 0.001f;
		if (currentKeyboardState.IsKeyDown(Keys::Right)) turn -= time * 0.001f;

		Vector3 cameraRight = Vector3::Cross(Vector3::Up(), cameraFront);
		Vector3 flatFront = Vector3::Cross(cameraRight, Vector3::Up());

		Matrix pitchMatrix = Matrix::CreateFromAxisAngle(cameraRight, pitch);
		Matrix turnMatrix = Matrix::CreateFromAxisAngle(Vector3::Up(), turn);

		Vector3 tiltedFront = Vector3::TransformNormal(cameraFront, pitchMatrix * turnMatrix);

		if (Vector3::Dot(tiltedFront, flatFront) > 0.001f) {
			tiltedFront.Normalize();
			cameraFront = tiltedFront;
		}

		if (currentKeyboardState.IsKeyDown(Keys::W)) cameraPosition += cameraFront * time * 0.1f;
		if (currentKeyboardState.IsKeyDown(Keys::S)) cameraPosition -= cameraFront * time * 0.1f;
		if (currentKeyboardState.IsKeyDown(Keys::A)) cameraPosition += cameraRight * time * 0.1f;
		if (currentKeyboardState.IsKeyDown(Keys::D)) cameraPosition -= cameraRight * time * 0.1f;

		cameraPosition += cameraFront * currentGamePadState.ThumbSticks().Left().Y * time * 0.1f;
		cameraPosition -= cameraRight * currentGamePadState.ThumbSticks().Left().X * time * 0.1f;

		if (currentGamePadState.Buttons().RightStick() == ButtonState::Pressed ||
			currentKeyboardState.IsKeyDown(Keys::R)) {
			cameraPosition = Vector3(0.0f, 50.0f, 50.0f);
			cameraFront = Vector3(0.0f, 0.0f, -1.0f);
		}
	}

	GraphicsDeviceManager graphics;
	KeyboardState currentKeyboardState{};
	GamePadState currentGamePadState{};

	Vector3 cameraPosition{ 0.0f, 50.0f, 50.0f };
	Vector3 cameraFront{ 0.0f, 0.0f, -1.0f };

	Model landscape{};

	using base = Game;
};

int main() {
	{
		BillboardGame game;
		game.Run();
	}
	return 0;
}