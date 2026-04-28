#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

int main()
{
    srand(time(0));

    // Create window
    VideoMode vm(1000, 800);
    RenderWindow window(vm, "Chaos Game - Sierpinski Triangle", Style::Default);

    vector<Vector2f> vertices;
    vector<Vector2f> points;

    // Load font
    Font font;

    if (!font.loadFromFile("assets/arial.ttf"))
    {
        cout << "FAILED to load font" << endl;
    }

    Text instruction;
    instruction.setFont(font);
    instruction.setCharacterSize(20);
    instruction.setFillColor(Color::White);
    instruction.setPosition(10, 10);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == Mouse::Left)
                {
                    Vector2f clickPos(event.mouseButton.x, event.mouseButton.y);

                    if (vertices.size() < 3)
                    {
                        vertices.push_back(clickPos);
                    }
                    else if (points.size() == 0)
                    {
                        // Fourth click starts the chaos game
                        points.push_back(clickPos);
                    }
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        // Update instructions
        if (vertices.size() < 3)
        {
            instruction.setString("Click 3 points to form a triangle");
        }
        else if (points.size() == 0)
        {
            instruction.setString("Click anywhere to start the Chaos Game");
        }
        else
        {
            instruction.setString("Generating Sierpinski Triangle...");
        }

        // Chaos Game logic
        if (points.size() > 0 && vertices.size() == 3)
        {
            for (int i = 0; i < 100; i++)
            {
                int randIndex = rand() % 3;
                Vector2f vertex = vertices[randIndex];

                Vector2f lastPoint = points.back();

                Vector2f mid;
                mid.x = (lastPoint.x + vertex.x) / 2;
                mid.y = (lastPoint.y + vertex.y) / 2;

                points.push_back(mid);
            }
        }

        // Draw
        window.clear();

        // Draw vertices (blue squares)
        for (int i = 0; i < vertices.size(); i++)
        {
            RectangleShape rect(Vector2f(8, 8));
            rect.setFillColor(Color::Blue);
            rect.setPosition(vertices[i]);
            window.draw(rect);
        }

        // Draw generated points (white pixels)
        for (int i = 0; i < points.size(); i++)
        {
            RectangleShape pixel(Vector2f(2, 2));
            pixel.setFillColor(Color::White);
            pixel.setPosition(points[i]);
            window.draw(pixel);
        }

        // Draw instructions
        window.draw(instruction);

        window.display();
    }

    return 0;
}