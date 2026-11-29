#include "Engine.h"


class Title : public GameScene
{
    public:
    Title(Game& g)
        : GameScene(g),
          title(Renderer(), Font(), Color::White, Vector2(230, 180)),
          hint(Renderer(), Font(), Color::Gray, Vector2(190, 240))
    {
        title.SetText("TITLE SCREEN");
        hint.SetText("ESPACIO: jugar  -  ESC: salir");
    }

    void Update(const Input& input, float dt) override;   // cruza con PlayScene

    void Draw() override
    {
        title.Draw();
        hint.Draw();
    }

private:
    Label title;
    Label hint;
};
class PlayScene : public GameScene
{
    public:
    PlayScene(Game& g)
        : GameScene(g),
          label(Renderer(), Font(), Color::White, Vector2(10, 10)),
          triangle(Renderer(), Color::Red, Vector2(), Vector2(), Vector2())
    {
        label.SetText("JUGANDO - ESC para volver");
        triangle.SetFill(true);
    }

    void Update(const Input& input, float dt) override;   // cruza con TitleScene

    void Draw() override
    {
        label.Draw();
        triangle.Draw();
    }

private:
    Label label;
    Triangle triangle;
    float triAngle = 0.0f;
};

void Title::Update(const Input& input, float dt)
{
    if (input.WasPressed(SDL_SCANCODE_SPACE))  ChangeTo<PlayScene>();
    if (input.WasPressed(SDL_SCANCODE_ESCAPE)) Quit();
}
void PlayScene::Update(const Input& input, float dt)
{

    triAngle += 2.0f * dt;
    Vector2 c(480, 150);
    Vector2 p[3];
    for (int i = 0; i < 3; i++)
    {
        float a = triAngle + i * 2.0f * 3.1415 / 3.0f;
        p[i] = Vector2(c.x + 50 * std::cos(a), c.y + 50 * std::sin(a));
    }
    triangle.SetPoints(p[0], p[1], p[2]);

    if (input.WasPressed(SDL_SCANCODE_ESCAPE)) ChangeTo<Title>();
}
int main()
{
    Game game("Scene test", 640, 480, "assets/fonts/OpenSans-Regular.ttf", 24);
    if (!game.IsValid()) return 1;

    game.GetScenes().Change(std::make_unique<Title>(game));;
    game.Run();
    return 0;
}
