#include <SFML/Graphics.hpp>

void init(){
	// initialise all the objects needed for the game. 
}

void update(float dt) {
	// Update Everything
}

void render(sf::RenderWindow &window) {
	// Draw Everything
}

void clean(){
	//free up the memory if necessary.
}

int main () {
	//create the window
	sf::RenderWindow window(sf::VideoMode({game_width, game_height}), "PONG");
    //initialise and load
	init();
	while(!window.isOpen()){
		//Calculate dt
		...
		window.clear();
		update(dt);
		render(window);
		//wait for the time_step to finish before displaying the next frame.
		sf::sleep(time_step);
		//Wait for Vsync
		window.display()
	}
	//Unload and shutdown
	clean();
	}
}

{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Delta Time Example");

    // ✅ Enable or disable VSync (do this once)
    window.setVerticalSyncEnabled(true); // or false

    sf::Clock clock; // ✅ Clock to track time
    float playerSpeed = 200.0f;

    // Create a player shape
    sf::RectangleShape player(sf::Vector2f(50.f, 50.f));
    player.setFillColor(sf::Color::Green);
    player.setPosition(100.f, 100.f);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // ✅ Calculate delta time every frame (NOT global)
        float dt = clock.restart().asSeconds();

        // Example movement using dt
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            player.move(playerSpeed * dt, 0);
        }

        window.clear();
        window.draw(player);

        // ✅ Correctly call at the end of frame
        window.display();
    }

    return 0;
}