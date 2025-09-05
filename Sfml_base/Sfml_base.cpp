// Sfml_base.cpp : Este arquivo contém a função 'main'. A execução do programa começa e termina ali.
//

#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

const int WIDTH = 1080; //x
const int HEIGHT = 720; //y

int main() {

	// Create the main window
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Simulation Monte Carlo");

	// Variáveis para calcular FPS
    sf::Clock clock;
    float fps = 0.f;

    // motor de números aleatórios
    std::random_device rd;
    std::mt19937 gen(rd()); // Mersenne Twister
    std::uniform_real_distribution<float> dist(-200.f, 200.f); // entre 1 e 100

    // Carregar a fonte
    sf::Font font;
    if (!font.loadFromFile("fonts/Roboto-Thin.ttf")) {
        return -1; // erro se não encontrar o arquivo
    }
    
    // Criar o texto
    sf::Text text;
    text.setFont(font);                     // aplicar a fonte
    text.setString("FPS: ");                // conteúdo
    text.setCharacterSize(16);              // tamanho em pixels
    text.setFillColor(sf::Color::White);    // cor
    text.setPosition(1.f, 1.f);             // posição na janela

	// Create a vector to hold points
	std::vector<sf::CircleShape> points(100000);
    int index = 0;
    int n = 0;

	// Create a circle shape
    sf::CircleShape shape(200.f);

    // Defines how many points (vertices) will be used to draw the circle.
	shape.setPointCount(100); // Set the number of points to make it look smoother
    
	// Create a rectangle shape
    sf::RectangleShape square(sf::Vector2f(400.f, 400.f));

	// Set the origin to the center of the circle
    sf::Vertex axis_y[] = { sf::Vertex(sf::Vector2f(WIDTH/2, HEIGHT/1)), sf::Vertex(sf::Vector2f(WIDTH / 2, 0.f)) };
    sf::Vertex axis_x[] = { sf::Vertex(sf::Vector2f(WIDTH / 1, HEIGHT / 2)), sf::Vertex(sf::Vector2f(0.f, HEIGHT / 2)) };

	// set the color
	axis_x[0].color = sf::Color(64, 64, 64);    // Gray color
	axis_x[1].color = sf::Color(64, 64, 64);    // Gray color
	axis_y[0].color = sf::Color(64, 64, 64);    // Gray color
	axis_y[1].color = sf::Color(64, 64, 64);    // Gray color
	shape.setFillColor(sf::Color(0, 0, 0));   // Black color in RGB
    square.setFillColor(sf::Color(0, 0, 0));   // Black color in RGB

    // set a 1-pixel wide gray outline
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color(64, 64, 64));
    square.setOutlineThickness(1.f);
    square.setOutlineColor(sf::Color(64, 64, 64));

	// Move the shape to the center of the window
	shape.setPosition(WIDTH / 2 - shape.getRadius(), HEIGHT / 2 - shape.getRadius());
	square.setPosition(WIDTH / 2 - square.getSize().x / 2, HEIGHT / 2 - square.getSize().y / 2);

    //
    points[0].setRadius(1);

	// Start the game loop
    while (window.isOpen())
    {
        sf::Time dt = clock.restart(); // tempo desde o último frame
        fps = 1.f / dt.asSeconds();    // calcula FPS

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

		// Clear screen
        window.clear();

        //pi = (index * 400 * 400) / (n * 200 * 200)

        if (index < points.size()) {
            float x = dist(gen);
            float y = dist(gen);
            if (x * x + y * y <= 40000) {
                points[index].setRadius(1.f);
                points[index].setPosition(WIDTH / 2 + x, HEIGHT / 2 + y);
                index++;
            }
            n++;
        }

        // atualizar string
        text.setString("FPS: " + std::to_string(static_cast<int>(fps)) + "\nAcertos: " + std::to_string(static_cast<int>(index)) + "\nPI: " + std::to_string(static_cast<double>((index * 4.0) / n)));
        //std::cout << (double)((index * 4.0) / (n)) << "\n";

		// Draw the shape's
		window.draw(square);
        window.draw(shape);
        window.draw(axis_y, 2, sf::Lines);
        window.draw(axis_x, 2, sf::Lines);
        for (int i = 0; i < index; i++)
            window.draw(points[i]);
		window.draw(text);
        window.display();
    }

    return 0;
}