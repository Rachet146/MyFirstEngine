#include "Engine.h"

class hello : public GameScene
{
    public:
    hello(Game& g)
        : GameScene(g),
          title(Renderer(), Font(), Color::White, Vector2(230, 180))
    {
        title.SetText("HELLO");
    }

    void Update(const Input& input, float dt) override;   

    void Draw() override
    {
        title.Draw();
    }

private:
    Label title;
};


void hello::Update(const Input& input, float dt)
{

}

int main()
{
    Game game("Scene test", 640, 480, "assets/fonts/OpenSans-Regular.ttf", 24);
    if (!game.IsValid()) return 1;

    game.GetScenes().Change(std::make_unique<hello>(game));;
    game.Run();
    return 0;
}
