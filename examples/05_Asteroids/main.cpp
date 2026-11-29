#include "Engine.h"

const float PI = 3.14159265f;

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

// --------------------------------------------------
// FUNCIONES AUXILIARES
// --------------------------------------------------

float Wrap(float value, float max)
{
    if (value < 0) return value + max;
    if (value >= max) return value - max;
    return value;
}

Vector2 RotatePoint(Vector2 p, float angle)
{
    return Vector2(
        p.x * std::cos(angle) - p.y * std::sin(angle),
        p.x * std::sin(angle) + p.y * std::cos(angle)
    );
}

float Distance(Vector2 a, Vector2 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return std::sqrt(dx * dx + dy * dy);
}

// --------------------------------------------------
// DECLARACIONES
// --------------------------------------------------

class Asteroids;
class Title;

// --------------------------------------------------
// PANTALLA DE INICIO
// --------------------------------------------------

class Title : public GameScene
{
public:

    Title(Game& g)
        : GameScene(g),
          title(Renderer(), Font(), Color::White, Vector2(210, 100)),
          play(Renderer(), Font(), Color::White, Vector2(240, 240)),
          controls(Renderer(), Font(), Color::Gray, Vector2(180, 300))
    {
        title.SetText("ASTEROIDS");
        play.SetText("SPACE: JUGAR");
        controls.SetText("W: acelerar  A/D: girar");
    }

    void Update(const Input& input, float dt) override;

    void Draw() override
    {
        title.Draw();
        play.Draw();
        controls.Draw();

        // Nave decorativa
        Vector2 center(320, 190);

        Vector2 nose = center + Vector2(0, -30);
        Vector2 left = center + Vector2(-20, 20);
        Vector2 right = center + Vector2(20, 20);

        Line l1(Renderer(), Color::White, nose, left);
        Line l2(Renderer(), Color::White, left, right);
        Line l3(Renderer(), Color::White, right, nose);

        l1.Draw();
        l2.Draw();
        l3.Draw();
    }

private:

    Label title;
    Label play;
    Label controls;
};

// --------------------------------------------------
// ASTEROIDES
// --------------------------------------------------

struct Asteroid
{
    Vector2 position;
    Vector2 velocity;

    float radius;
    float angle;
    float rotationSpeed;

    Asteroid(Vector2 pos, Vector2 vel, float r)
        : position(pos),
          velocity(vel),
          radius(r),
          angle(0),
          rotationSpeed(1.0f)
    {
    }
};

// --------------------------------------------------
// BALAS
// --------------------------------------------------

struct Bullet
{
    Rectangle shape;

    Vector2 position;
    Vector2 velocity;

    float life;

    Bullet(SDL_Renderer* renderer, Vector2 pos, Vector2 vel)
        : shape(renderer, Color::White, pos, Vector2(4, 4)),
          position(pos),
          velocity(vel),
          life(1.5f)
    {
    }
};

// --------------------------------------------------
// ESCENA PRINCIPAL
// --------------------------------------------------

class Asteroids : public GameScene
{
public:

    Asteroids(Game& g)
        : GameScene(g),
          scoreLabel(Renderer(), Font(), Color::White, Vector2(10, 10))
    {
        scoreLabel.SetText("SCORE: 0");

        ResetGame();
    }

    void Update(const Input& input, float dt) override;

    void Draw() override;

private:

    // Nave
    Vector2 shipPosition = Vector2(320, 240);
    Vector2 shipVelocity = Vector2(0, 0);

    float shipAngle = -PI / 2.0f;

    float rotationSpeed = 4.0f;
    float acceleration = 250.0f;

    // Disparos y asteroides
    std::vector<Bullet> bullets;
    std::vector<Asteroid> asteroids;

    // Puntuación
    Label scoreLabel;

    int score = 0;

    bool gameOver = false;

    // Funciones
    void ResetGame();

    void SpawnAsteroids();

    void Shoot();

    void DrawShip();

    void DrawAsteroid(const Asteroid& asteroid);

    void SplitAsteroid(int index);

    void UpdateBullets(float dt);

    void UpdateAsteroids(float dt);
};

// --------------------------------------------------
// REINICIAR PARTIDA
// --------------------------------------------------

void Asteroids::ResetGame()
{
    shipPosition = Vector2(320, 240);
    shipVelocity = Vector2(0, 0);

    shipAngle = -PI / 2.0f;

    bullets.clear();
    asteroids.clear();

    score = 0;
    gameOver = false;

    scoreLabel.SetText("SCORE: 0");

    SpawnAsteroids();
}

// --------------------------------------------------
// CREAR ASTEROIDES
// --------------------------------------------------

void Asteroids::SpawnAsteroids()
{
    for (int i = 0; i < 5; i++)
    {
        Vector2 pos(
            static_cast<float>(rand() % SCREEN_WIDTH),
            static_cast<float>(rand() % SCREEN_HEIGHT)
        );

        // Evitar que aparezcan encima de la nave
        if (Distance(pos, shipPosition) < 120)
        {
            pos.x = Wrap(pos.x + 180, SCREEN_WIDTH);
            pos.y = Wrap(pos.y + 180, SCREEN_HEIGHT);
        }

        float angle = (rand() % 360) * PI / 180.0f;

        Vector2 velocity(
            std::cos(angle) * 70,
            std::sin(angle) * 70
        );

        asteroids.emplace_back(pos, velocity, 35.0f);
    }
}

// --------------------------------------------------
// DISPARAR
// --------------------------------------------------

void Asteroids::Shoot()
{
    Vector2 direction(
        std::cos(shipAngle),
        std::sin(shipAngle)
    );

    Vector2 bulletPosition = shipPosition + direction * 20.0f;

    Vector2 bulletVelocity =
        shipVelocity + direction * 400.0f;

    bullets.emplace_back(
        Renderer(),
        bulletPosition,
        bulletVelocity
    );
}

// --------------------------------------------------
// ACTUALIZAR BALAS
// --------------------------------------------------

void Asteroids::UpdateBullets(float dt)
{
    for (auto& bullet : bullets)
    {
        bullet.position += bullet.velocity * dt;

        bullet.life -= dt;

        bullet.shape.SetPosition(bullet.position);
    }

    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](const Bullet& b)
            {
                return b.life <= 0 ||
                       b.position.x >= 640 ||
                       b.position.x <= 0 ||
                       b.position.y >= 480 ||
                       b.position.y <= 0;
            }),
        bullets.end());
}

// --------------------------------------------------
// ACTUALIZAR ASTEROIDES
// --------------------------------------------------

void Asteroids::UpdateAsteroids(float dt)
{
    for (auto& asteroid : asteroids)
    {
        asteroid.position += asteroid.velocity * dt;

        asteroid.position.x = Wrap(
            asteroid.position.x,
            SCREEN_WIDTH
        );

        asteroid.position.y = Wrap(
            asteroid.position.y,
            SCREEN_HEIGHT
        );

        asteroid.angle += asteroid.rotationSpeed * dt;
    }
}

// --------------------------------------------------
// DIVIDIR ASTEROIDE
// --------------------------------------------------

void Asteroids::SplitAsteroid(int index)
{
    Asteroid& a = asteroids[index];

    if (a.radius > 18)
    {
        for (int i = 0; i < 2; i++)
        {
            float angle = (rand() % 360) * PI / 180.0f;

            Vector2 velocity(
                std::cos(angle) * 100,
                std::sin(angle) * 100
            );

            Asteroid fragment(
                a.position,
                velocity,
                a.radius / 2.0f
            );

            asteroids.push_back(fragment);
        }
    }

    asteroids.erase(asteroids.begin() + index);
}

// --------------------------------------------------
// DIBUJAR NAVE
// --------------------------------------------------

void Asteroids::DrawShip()
{
    Vector2 nose = Vector2(20, 0);
    Vector2 left = Vector2(-15, -13);
    Vector2 right = Vector2(-15, 13);

    nose = RotatePoint(nose, shipAngle);
    left = RotatePoint(left, shipAngle);
    right = RotatePoint(right, shipAngle);

    nose += shipPosition;
    left += shipPosition;
    right += shipPosition;

    Line l1(Renderer(), Color::White, nose, left);
    Line l2(Renderer(), Color::White, left, right);
    Line l3(Renderer(), Color::White, right, nose);

    l1.Draw();
    l2.Draw();
    l3.Draw();

    // Llama del motor
    Vector2 flame = RotatePoint(
        Vector2(-28, 0),
        shipAngle
    );

    flame += shipPosition;

    if (shipVelocity.x != 0 || shipVelocity.y != 0)
    {
        Line engine(
            Renderer(),
            Color::Red,
            left,
            flame
        );

        engine.Draw();
    }
}

// --------------------------------------------------
// DIBUJAR ASTEROIDE
// --------------------------------------------------

void Asteroids::DrawAsteroid(const Asteroid& asteroid)
{
    const int POINTS = 10;

    Vector2 vertices[POINTS];

    for (int i = 0; i < POINTS; i++)
    {
        float angle =
            asteroid.angle +
            i * 2.0f * PI / POINTS;

        // Forma irregular
        float variation = 0.8f + (i % 3) * 0.1f;

        float radius = asteroid.radius * variation;

        vertices[i] = Vector2(
            asteroid.position.x + std::cos(angle) * radius,
            asteroid.position.y + std::sin(angle) * radius
        );
    }

    for (int i = 0; i < POINTS; i++)
    {
        int next = (i + 1) % POINTS;

        Line line(
            Renderer(),
            Color::White,
            vertices[i],
            vertices[next]
        );

        line.Draw();
    }
}

// --------------------------------------------------
// DIBUJAR TODO
// --------------------------------------------------

void Asteroids::Draw()
{
    DrawShip();

    for (const auto& asteroid : asteroids)
        DrawAsteroid(asteroid);

    for (const auto& bullet : bullets)
        bullet.shape.Draw();

    scoreLabel.Draw();

    if (gameOver)
    {
        // Mensaje de fin
        // Se puede ampliar con otra Label si se desea.
    }
}

// --------------------------------------------------
// UPDATE PRINCIPAL
// --------------------------------------------------

void Asteroids::Update(const Input& input, float dt)
{
    if (input.WasPressed(SDL_SCANCODE_ESCAPE))
    {
        ChangeTo<Title>();
        return;
    }

    if (gameOver)
    {
        if (input.WasPressed(SDL_SCANCODE_SPACE))
            ResetGame();

        return;
    }

    // ROTACIÓN
    if (input.IsDown(SDL_SCANCODE_A))
        shipAngle -= rotationSpeed * dt;

    if (input.IsDown(SDL_SCANCODE_D))
        shipAngle += rotationSpeed * dt;

    // ACELERACIÓN
    if (input.IsDown(SDL_SCANCODE_W))
    {
        Vector2 direction(
            std::cos(shipAngle),
            std::sin(shipAngle)
        );

        shipVelocity += direction * acceleration * dt;
    }

    // FRICCIÓN
    shipVelocity = shipVelocity * 0.995f;

    // MOVIMIENTO
    shipPosition += shipVelocity * dt;

    shipPosition.x = Wrap(shipPosition.x, SCREEN_WIDTH);
    shipPosition.y = Wrap(shipPosition.y, SCREEN_HEIGHT);

    // DISPAROS
    if (input.WasPressed(SDL_SCANCODE_SPACE))
        Shoot();

    // ACTUALIZAR OBJETOS
    UpdateBullets(dt);
    UpdateAsteroids(dt);

    // COLISIONES BALAS - ASTEROIDES
    for (int i = 0; i < (int)bullets.size(); i++)
    {
        SDL_FRect bulletRect =
        {
            bullets[i].position.x,
            bullets[i].position.y,
            4,
            4
        };

        bool bulletHit = false;

        for (int j = 0; j < (int)asteroids.size(); j++)
        {
            SDL_FRect asteroidRect =
            {
                asteroids[j].position.x - asteroids[j].radius,
                asteroids[j].position.y - asteroids[j].radius,
                asteroids[j].radius * 2,
                asteroids[j].radius * 2
            };

            if (Collision::RectRectHit(
                    bulletRect,
                    asteroidRect
                ).collided)
            {
                SplitAsteroid(j);

                score += 10;
                scoreLabel.SetText(
                    "SCORE: " + std::to_string(score)
                );

                bullets.erase(bullets.begin() + i);

                bulletHit = true;
                break;
            }
        }

        if (bulletHit)
            i--;
    }

    // COLISIÓN NAVE - ASTEROIDES
    SDL_FRect shipRect =
    {
        shipPosition.x - 15,
        shipPosition.y - 15,
        30,
        30
    };

    for (const auto& asteroid : asteroids)
    {
        SDL_FRect asteroidRect =
        {
            asteroid.position.x - asteroid.radius,
            asteroid.position.y - asteroid.radius,
            asteroid.radius * 2,
            asteroid.radius * 2
        };

        if (Collision::RectRectHit(
                shipRect,
                asteroidRect
            ).collided)
        {
            gameOver = true;
            break;
        }
    }

    // SI NO QUEDAN ASTEROIDES, NUEVA OLEADA
    if (asteroids.empty())
        SpawnAsteroids();
}

// --------------------------------------------------
// UPDATE MENU
// --------------------------------------------------

void Title::Update(const Input& input, float dt)
{
    if (input.WasPressed(SDL_SCANCODE_SPACE))
        ChangeTo<Asteroids>();

    if (input.WasPressed(SDL_SCANCODE_ESCAPE))
        Quit();
}

// --------------------------------------------------
// MAIN
// --------------------------------------------------

int main()
{
    Game game(
        "Asteroids",
        640,
        480,
        "assets/fonts/OpenSans-Regular.ttf",
        24
    );

    if (!game.IsValid())
        return 1;

    game.GetScenes().Change(
        std::make_unique<Title>(game)
    );

    game.Run();

    return 0;
}
