
#include "Engine.h"
#include <cmath>

class Pong : public GameScene
{
public:
    Pong(Game& g)
        : GameScene(g),
          player1(Renderer(), Color::White, Vector2(30, 210), Vector2(15, 70)),
          player2(Renderer(), Color::White, Vector2(595, 210), Vector2(15, 70)),
          ball(Renderer(), Color::White, Vector2(312, 232), Vector2(16, 16)),
          score1(Renderer(), Font(), Color::White, Vector2(250, 30)),
          score2(Renderer(), Font(), Color::White, Vector2(370, 30))
    {
        score1.SetText("0");
        score2.SetText("0");
    }

    void Update(const Input& input, float dt) override;

    void Draw() override
    {
        player1.Draw();
        player2.Draw();
        ball.Draw();

        score1.Draw();
        score2.Draw();
    }

private:
    Rectangle player1;
    Rectangle player2;
    Rectangle ball;

    Label score1;
    Label score2;

    Vector2 pos1 = Vector2(30, 210);
    Vector2 pos2 = Vector2(595, 210);
    Vector2 ballPos = Vector2(312, 232);

    Vector2 ballVelocity = Vector2(250, 150);

    float paddleSpeed = 300.0f;

    int points1 = 0;
    int points2 = 0;

    void ResetBall(float direction);
};

void Pong::ResetBall(float direction)
{
    ballPos = Vector2(312, 232);

    ballVelocity = Vector2(250.0f * direction, 150.0f);

    ball.SetPosition(ballPos);
}

void Pong::Update(const Input& input, float dt)
{
    // Salir del juego
    if (input.WasPressed(SDL_SCANCODE_ESCAPE))
        Quit();

    // Movimiento jugador 1 (W / S)
    if (input.IsDown(SDL_SCANCODE_W))
        pos1.y -= paddleSpeed * dt;

    if (input.IsDown(SDL_SCANCODE_S))
        pos1.y += paddleSpeed * dt;

    // Movimiento jugador 2 (Flechas)
    if (input.IsDown(SDL_SCANCODE_UP))
        pos2.y -= paddleSpeed * dt;

    if (input.IsDown(SDL_SCANCODE_DOWN))
        pos2.y += paddleSpeed * dt;

    // Limitar palas a la pantalla
    if (pos1.y < 0) pos1.y = 0;
    if (pos1.y > 410) pos1.y = 410;

    if (pos2.y < 0) pos2.y = 0;
    if (pos2.y > 410) pos2.y = 410;

    player1.SetPosition(pos1);
    player2.SetPosition(pos2);

    // Movimiento de la pelota
    ballPos += ballVelocity * dt;

    // Rebote superior e inferior
    if (ballPos.y <= 0 || ballPos.y >= 464)
    {
        ballVelocity.y *= -1;
    }

    // Colisión con jugador 1
    if (ballPos.x <= pos1.x + 15 &&
        ballPos.x + 16 >= pos1.x &&
        ballPos.y + 16 >= pos1.y &&
        ballPos.y <= pos1.y + 70 &&
        ballVelocity.x < 0)
    {
        ballVelocity.x *= -1;
    }

    // Colisión con jugador 2
    if (ballPos.x + 16 >= pos2.x &&
        ballPos.x <= pos2.x + 15 &&
        ballPos.y + 16 >= pos2.y &&
        ballPos.y <= pos2.y + 70 &&
        ballVelocity.x > 0)
    {
        ballVelocity.x *= -1;
    }

    // Punto para jugador 2
    if (ballPos.x < 0)
    {
        points2++;
        score2.SetText(std::to_string(points2));

        ResetBall(1.0f);
    }

    // Punto para jugador 1
    if (ballPos.x > 640)
    {
        points1++;
        score1.SetText(std::to_string(points1));

        ResetBall(-1.0f);
    }

    ball.SetPosition(ballPos);
}

int main()
{
    Game game("Pong", 640, 480,
              "assets/fonts/OpenSans-Regular.ttf", 24);

    if (!game.IsValid()) return 1;

    game.GetScenes().Change(std::make_unique<Pong>(game));

    game.Run();

    return 0;
}
