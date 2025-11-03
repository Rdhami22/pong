#include <SFML/Graphics.hpp>

// Controls: Player1 (A/Z), Player2 (Up/Down)
const sf::Keyboard::Key controls[4] = {
    sf::Keyboard::A,   // Player1 UP
    sf::Keyboard::Z,   // Player1 Down
    sf::Keyboard::Up,  // Player2 UP
    sf::Keyboard::Down // Player2 Down
};

// Game parameters
const sf::Vector2f paddleSize(25.f, 100.f);
const float ballRadius = 10.f;
const int gameWidth = 800;
const int gameHeight = 600;
const float paddleSpeed = 400.f;
const float paddleOffsetWall = 10.f;
const float ballSpeed = 300.f;

sf::CircleShape ball;
sf::RectangleShape paddles[2];
sf::Vector2f ballVelocity; // Ball movement direction

// Initialize objects
void init() {
    // Paddles
    for (sf::RectangleShape& p : paddles) {
        p.setSize(paddleSize);
        p.setOrigin(paddleSize / 2.f);
    }
    paddles[0].setPosition(paddleOffsetWall + paddleSize.x / 2.f, gameHeight / 2.f);
    paddles[1].setPosition(gameWidth - paddleOffsetWall - paddleSize.x / 2.f, gameHeight / 2.f);

    // Ball
    ball.setRadius(ballRadius);
    ball.setOrigin(ballRadius, ballRadius);
    ball.setPosition(gameWidth / 2.f, gameHeight / 2.f);

    // Ball initial velocity
    ballVelocity = sf::Vector2f(ballSpeed, ballSpeed);
}

// Update game state
void update(float dt) {
    // Player 1
    if (sf::Keyboard::isKeyPressed(controls[0])) { // Up
        paddles[0].move(0.f, -paddleSpeed * dt);
    }
    if (sf::Keyboard::isKeyPressed(controls[1])) { // Down
        paddles[0].move(0.f, paddleSpeed * dt);
    }

    // Player 2
    if (sf::Keyboard::isKeyPressed(controls[2])) { // Up
        paddles[1].move(0.f, -paddleSpeed * dt);
    }
    if (sf::Keyboard::isKeyPressed(controls[3])) { // Down
        paddles[1].move(0.f, paddleSpeed * dt);
    }

    // Keep paddles inside screen
    for (sf::RectangleShape& p : paddles) {
        if (p.getPosition().y - paddleSize.y / 2.f < 0) {
            p.setPosition(p.getPosition().x, paddleSize.y / 2.f);
        }
        if (p.getPosition().y + paddleSize.y / 2.f > gameHeight) {
            p.setPosition(p.getPosition().x, gameHeight - paddleSize.y / 2.f);
        }
    }

    // Move ball
    ball.move(ballVelocity * dt);

    // Ball collision with top/bottom
    if (ball.getPosition().y - ballRadius < 0 || ball.getPosition().y + ballRadius > gameHeight) {
        ballVelocity.y = -ballVelocity.y;
    }

    // Ball collision with paddles
    for (sf::RectangleShape& p : paddles) {
        if (ball.getGlobalBounds().intersects(p.getGlobalBounds())) {
            ballVelocity.x = -ballVelocity.x;
        }
    }

    // Reset ball if it goes past left or right
    if (ball.getPosition().x - ballRadius < 0 || ball.getPosition().x + ballRadius > gameWidth) {
        ball.setPosition(gameWidth / 2.f, gameHeight / 2.f);
    }
}

// Draw everything
void render(sf::RenderWindow& window) {
    window.draw(ball);
    window.draw(paddles[0]);
    window.draw(paddles[1]);
}

// Clean up (currently nothing to free)
void clean() {}

// Main function
int main() {
    sf::RenderWindow window(sf::VideoMode({ gameWidth, gameHeight }), "PONG");
    window.setVerticalSyncEnabled(true);

    init();

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        float dt = clock.restart().asSeconds();

        window.clear();
        update(dt);
        render(window);
        window.display();
    }

    clean();

    return 0;
}
