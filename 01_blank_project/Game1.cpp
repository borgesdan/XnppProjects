#include <Xna/Framework.hpp>

using namespace std;
using namespace Xna;

// Game1 class, standard XNA template, with its loading, update, and draw functions.
class Game1 : public Game {
public:
	Game1() : Game(), graphics(this) {
		Content()->RootDirectory("Content");
	}

	void BeginRun() override {
		graphics.Init();
	}

	void Initialize() override {
		base::Initialize();
	}

	void LoadContent() override {
		spriteBatch = SpriteBatch(*GraphicsDevice());

		base::LoadContent();
	}

	void Update(GameTime& gameTime) override {

		base::Update(gameTime);
	}

	void Draw(GameTime& gameTime) override {
		graphics.GraphicsDevice()->Clear(Color::CornflowerBlue());

		base::Draw(gameTime);
	}

private:	
	GraphicsDeviceManager graphics;
	SpriteBatch spriteBatch{};

	// To make the base function call explicit, C# style.
	using base = Game;
};

int main()
{
	{
		auto game1 = Game1();
		game1.Run();
	}

	return 0;
}