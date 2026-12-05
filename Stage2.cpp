#include "raylib.h"
#include <vector>
#include <cmath>
using namespace std;

struct GameConfig {
    float gravity = 450;
    float launchStrength = 7;
    float maxPull = 100;
    float birdRadius = 16;
    float shotTimeout = 5;
    int attempts = 3;
};

class GameObject {
private:
    bool active = true;

public:
    virtual ~GameObject() = default;
    virtual void Draw() = 0;

    virtual bool Collision(Vector2 p, float r) {
        return false;
    }

    virtual int Points() const {
        return 0;
    }

    virtual bool IsTarget() const {
        return false;
    }

    bool IsActive() const {
        return active;
    }

    void Hit() {
        active = false;
    }

    virtual void Reset() {
        active = true;
    }
};

class Bird : public GameObject {
private:
    Vector2 position;
    Vector2 velocity = {0, 0};
    float radius;

public:
    Bird(Vector2 p, float r) {
        position = p;
        radius = r;
    }

    void SetPosition(Vector2 p) {
        position = p;
    }

    Vector2 GetPosition() const {
        return position;
    }

    float GetRadius() const {
        return radius;
    }

  bool boostUsed = false;

void Launch(Vector2 v) {
    velocity = v;
    boostUsed = false;
}

void Boost() {
    if (!boostUsed) {
        velocity.x *= 1.5f;
        velocity.y *= 1.5f;
        boostUsed = true;
    }
}

    void Update(float dt, float gravity) {
        velocity.y += gravity * dt;
        position.x += velocity.x * dt;
        position.y += velocity.y * dt;
    }

    void Reset(Vector2 p) {
        GameObject::Reset();
        position = p;
        velocity = {0, 0};
    }

    void Draw() override {
        DrawCircleV(position, radius, RED);

        DrawCircle(
            position.x + 6,
            position.y - 5, 6, WHITE
        );

        DrawCircle(
            position.x + 8,
            position.y - 5, 3, BLACK
        );

        DrawTriangle(
            {position.x + 12, position.y - 3},
            {position.x + 12, position.y + 7},
            {position.x + 25, position.y + 2},
            ORANGE
        );
    }
};

class Block : public GameObject {
private:
    Rectangle rect;

public:
    Block(Rectangle r) {
        rect = r;
    }

    bool Collision(Vector2 p, float r) override {
        return CheckCollisionCircleRec(p, r, rect);
    }

    int Points() const override {
        return 10;
    }

    void Draw() override {
        if (IsActive()) {
            DrawRectangleRec(rect, BROWN);
            DrawRectangleLinesEx(rect, 2, DARKBROWN);
        }
    }
};

class Target : public GameObject {
private:
    Vector2 position;
    float radius;

public:
    Target(Vector2 p, float r) {
        position = p;
        radius = r;
    }

    bool Collision(Vector2 p, float r) override {
        return CheckCollisionCircles(
            p, r, position, radius
        );
    }

    int Points() const override {
        return 100;
    }

    bool IsTarget() const override {
        return true;
    }

    void Draw() override {
        if (IsActive()) {
            DrawCircleV(position, radius, GREEN);
            DrawCircleLines(
                position.x, position.y,
                radius, DARKGREEN
            );

            DrawCircle(position.x - 7,
                       position.y - 5, 4, BLACK);

            DrawCircle(position.x + 7,
                       position.y - 5, 4, BLACK);
        }
    }
};

class Slingshot {
private:
    Vector2 anchor = {150, 400};
    bool dragging = false;

public:
    Vector2 GetAnchor() const {
        return anchor;
    }

    void Reset() {
        dragging = false;
    }

    bool Update(Bird& bird,
                const GameConfig& config,
                Vector2& velocity) {

        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
            && CheckCollisionPointCircle(
                mouse, bird.GetPosition(),
                bird.GetRadius())) {
            dragging = true;
        }

        if (dragging) {
            Vector2 pull = {
                mouse.x - anchor.x,
                mouse.y - anchor.y
            };

            float distance = sqrt(
                pull.x * pull.x +
                pull.y * pull.y
            );

            if (distance > config.maxPull) {
                pull.x *= config.maxPull / distance;
                pull.y *= config.maxPull / distance;
            }

            bird.SetPosition({
                anchor.x + pull.x,
                anchor.y + pull.y
            });

            if (IsMouseButtonReleased(
                    MOUSE_BUTTON_LEFT)) {

                dragging = false;

                if (distance < 1) {
                    bird.Reset(anchor);
                    return false;
                }

                velocity = {
                    -pull.x * config.launchStrength,
                    -pull.y * config.launchStrength
                };

                return true;
            }
        }

        return false;
    }

    void Draw(Bird& bird, bool loaded) {
        DrawLineEx({150, 520}, {150, 440},
                   15, BROWN);

        DrawLineEx({150, 440}, {125, 395},
                   12, BROWN);

        DrawLineEx({150, 440}, {175, 395},
                   12, BROWN);

        if (loaded) {
            DrawLineEx({125, 395},
                       bird.GetPosition(), 5, BLACK);

            DrawLineEx({175, 395},
                       bird.GetPosition(), 5, BLACK);
        }
    }
};

class Level {
private:
    vector<GameObject*> objects;

public:
    Level() {
        objects.push_back(
            new Block({580, 475, 40, 45}));

        objects.push_back(
            new Block({680, 475, 40, 45}));

        objects.push_back(
            new Block({780, 475, 40, 45}));

        objects.push_back(
            new Block({880, 475, 40, 45}));

        objects.push_back(
            new Block({940, 475, 40, 45}));

        objects.push_back(
            new Target({600, 350}, 22));

        objects.push_back(
            new Target({750, 290}, 22));

        objects.push_back(
            new Target({900, 390}, 22));
    }

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level() {
        for (GameObject* obj : objects) {
            delete obj;
        }
    }

    int CheckHit(Bird& bird) {
        for (GameObject* obj : objects) {
            if (obj->IsActive() &&
                obj->Collision(
                    bird.GetPosition(),
                    bird.GetRadius())) {

                obj->Hit();
                return obj->Points();
            }
        }

        return 0;
    }

    int TargetsLeft() const {
        int count = 0;

        for (GameObject* obj : objects) {
            if (obj->IsActive() &&
                obj->IsTarget()) {
                count++;
            }
        }

        return count;
    }

    void Reset() {
        for (GameObject* obj : objects) {
            obj->Reset();
        }
    }

    void Draw() {
        for (GameObject* obj : objects) {
            obj->Draw();
        }
    }
};

enum State {
    TITLE, AIMING, FLYING,
    PAUSED, WIN, LOSE
};

class Game {
private:
    GameConfig config;
    Slingshot slingshot;
    Bird bird;
    Level level;

    State state = TITLE;
    State previousState = AIMING;

    int score = 0;
    int attempts;
    float shotTime = 0;

    void Reset() {
        score = 0;
        attempts = config.attempts;
        shotTime = 0;

        level.Reset();
        slingshot.Reset();
        bird.Reset(slingshot.GetAnchor());

        state = TITLE;
    }

    void EndShot() {
        if (level.TargetsLeft() == 0) {
            state = WIN;
        }
        else if (attempts == 0) {
            state = LOSE;
        }
        else {
            bird.Reset(slingshot.GetAnchor());
            state = AIMING;
        }
    }

public:
    Game() :
        bird(slingshot.GetAnchor(),
             config.birdRadius),
        attempts(config.attempts) {}

    void Update(float dt) {
        if (IsKeyPressed(KEY_R)) {
            Reset();
            return;
        }

        if (state == TITLE &&
            IsKeyPressed(KEY_ENTER)) {
            state = AIMING;
        }

        if (IsKeyPressed(KEY_P)) {
            if (state == PAUSED) {
                state = previousState;
            }
            else if (state == AIMING ||
                     state == FLYING) {
                previousState = state;
                state = PAUSED;
                return;
            }
        }

        if (state == AIMING) {
            Vector2 velocity;

            if (slingshot.Update(
                    bird, config, velocity)) {

                bird.Launch(velocity);
                attempts--;
                shotTime = 0;
                state = FLYING;
            }
        }

        if (state == FLYING) {

    if (IsKeyPressed(KEY_SPACE)) {
        bird.Boost();
    }
            int steps = (int)ceil(dt / 0.005f);
            if (steps < 1) steps = 1;

            float step = dt / steps;

            for (int i = 0; i < steps; i++) {
                bird.Update(step, config.gravity);
                shotTime += step;

                int points = level.CheckHit(bird);
                score += points;

                Vector2 p = bird.GetPosition();

                if (points > 0 ||
                    p.y + bird.GetRadius() >= 520 ||
                    p.x < -30 || p.x > 1030 ||
                    p.y < -30 ||
                    shotTime >= config.shotTimeout) {

                    EndShot();
                    break;
                }
            }
        }
    }

    void Draw() {
        BeginDrawing();
        ClearBackground(SKYBLUE);

        DrawRectangle(0, 520, 1000, 80, BROWN);
        DrawRectangle(0, 520, 1000, 12, GREEN);

        DrawText("CRAZY BIRD CHALLENGE",
                 270, 20, 30, DARKBLUE);

        DrawText(TextFormat("Score: %i", score),
                 25, 70, 22, BLACK);

        DrawText(TextFormat("Attempts: %i", attempts),
                 380, 70, 22, BLACK);

        DrawText(TextFormat("Targets: %i",
                 level.TargetsLeft()),
                 770, 70, 22, BLACK);
DrawText("SPACE: Speed Boost (Once per bird)",
         280, 110, 20, DARKBLUE);
        level.Draw();

        slingshot.Draw(bird,
            state == AIMING ||
            state == TITLE ||
            (state == PAUSED &&
             previousState == AIMING));

        bird.Draw();

        DrawText(
            "Drag & Release | P: Pause | R: Restart | ESC: Quit",
            180, 565, 20, WHITE
        );

        if (state == TITLE) {
            DrawRectangle(230, 200, 540, 130,
                          Fade(BLACK, 0.8f));

            DrawText("CRAZY BIRD", 345, 220,
                     40, YELLOW);

            DrawText("Press ENTER to start",
                     350, 280, 25, WHITE);
        }

        if (state == PAUSED) {
            DrawText("PAUSED", 390, 200,
                     50, DARKBLUE);
        }

        if (state == WIN) {
            DrawText("YOU WIN!", 360, 180,
                     50, DARKGREEN);

            DrawText("Press R to restart",
                     390, 240, 25, BLACK);
        }

        if (state == LOSE) {
            DrawText("GAME OVER", 330, 180,
                     50, RED);

            DrawText("Press R to restart",
                     390, 240, 25, BLACK);
        }

        EndDrawing();
    }
};

int main() {
    InitWindow(1000, 600, "Crazy Bird Challenge");
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose()) {
        game.Update(GetFrameTime());
        game.Draw();
    }

    CloseWindow();
    return 0;
}