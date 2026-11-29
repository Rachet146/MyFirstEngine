#include "Engine.h"


class movebox : public GameScene
{
    public:
    movebox(Game& g)
        : GameScene(g),
          box(Renderer(), Color::White, Vector2(320,440), Vector2(20,20))
    {

    }

    void Update(const Input& input, float dt) override;   

    void Draw() override
    {
        box.Draw();
    }

private:
    Rectangle box;
    Vector2 position = Vector2(320,440);
    float speed = 200.0f;
};


void movebox::Update(const Input& input, float dt)
{
    if(input.IsDown(SDL_SCANCODE_W))
    {
        position += Vector2(0, -speed)*dt;
    }
    else if(input.IsDown(SDL_SCANCODE_S))
    {
        position += Vector2(0, speed)*dt;
    }
    if(input.IsDown(SDL_SCANCODE_A))
    {
        position += Vector2(-speed, 0)*dt;
    }
    else if(input.IsDown(SDL_SCANCODE_D))
    {
        position += Vector2(speed, 0)*dt;
    }
    box.SetPosition(position);
}

int main()
{
    Game game("Scene test", 640, 480, "assets/fonts/OpenSans-Regular.ttf", 24);
    if (!game.IsValid()) return 1;

    game.GetScenes().Change(std::make_unique<movebox>(game));;
    game.Run();
    return 0;
}
