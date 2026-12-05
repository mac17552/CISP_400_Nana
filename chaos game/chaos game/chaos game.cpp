#include "SFML/Graphics.hpp"
#include <iostream>
#include <cmath>
using namespace sf;
class Quadrilateral
{
private:
    CircleShape quad;
    CircleShape circle;

    int count;
    float Variable;

    Vector2f CircleXY;

public:
    Quadrilateral(int VertexNumber, float DistanceFactor);

    void Movement();
    CircleShape& DrawCircle();
    CircleShape& DrawQuad();
    void CircleSetPosition(Vector2f, Vector2f);
};
Quadrilateral::Quadrilateral(int VertexNumber, float DistanceFactor) : CircleXY(300.0f, 500.0f), count(VertexNumber), Variable(DistanceFactor)
{
    srand(time(0));
    quad.setRadius(300);
    quad.setPointCount(count);

    quad.setOutlineThickness(0.8);
    quad.setFillColor(Color::Transparent);

    circle.setRadius(1);
    circle.setPosition(CircleXY);
    circle.setFillColor(Color::Magenta);
}

void Quadrilateral::CircleSetPosition(Vector2f TRI, Vector2f CIR)
{
    float PositionX = (TRI.x * (1 - Variable) + CIR.x * Variable);
    float PositionY = (TRI.y * (1 - Variable) + CIR.y * Variable);

    circle.setPosition(PositionX, PositionY);
}

void Quadrilateral::Movement()
{
    int random = rand() % (count * 2) + 1;

    if (count == 4)
    {
        if (random < 5)
        {
            CircleSetPosition(quad.getPoint((random - 1)), CircleXY);
        }
        else if (random == 5)
        {
            Vector2f temp((quad.getPoint(0).x + quad.getPoint(1).x) / 2, (quad.getPoint(0).y + quad.getPoint(1).y) / 2);
            CircleSetPosition(temp, CircleXY);
        }
        else if (random == 6)
        {
            Vector2f temp((quad.getPoint(1).x + quad.getPoint(2).x) / 2, (quad.getPoint(1).y + quad.getPoint(2).y) / 2);
            CircleSetPosition(temp, CircleXY);
        }
        else if (random == 7)
        {
            Vector2f temp((quad.getPoint(0).x + quad.getPoint(3).x) / 2, (quad.getPoint(0).y + quad.getPoint(3).y) / 2);
            CircleSetPosition(temp, CircleXY);
        }
        else if (random == 8)
        {
            Vector2f temp((quad.getPoint(2).x + quad.getPoint(3).x) / 2, (quad.getPoint(2).y + quad.getPoint(3).y) / 2);
            CircleSetPosition(temp, CircleXY);
        }
    }
    else
    {
        if (random % 2 == 0)
            CircleSetPosition(quad.getPoint((random - 2) / 2), CircleXY);
        else
            CircleSetPosition(quad.getPoint((random - 1) / 2), CircleXY);
    }
    CircleXY = circle.getPosition();
}

CircleShape& Quadrilateral::DrawCircle()
{
    return circle;
}

CircleShape& Quadrilateral::DrawQuad()
{
    return quad;
}

int main()
{
    std::cout << "Enter Vertex Number and Distance factor" << std::endl;
    int VertexNumber;
    float DistanceFactor;
    std::cin >> VertexNumber >> DistanceFactor;

    Quadrilateral Shape(VertexNumber, DistanceFactor);

    RenderWindow window(VideoMode(800, 600), "ChaosGame");

    // comment below line if want to increase the FPS and uncomment below "window.setFramerateLimit(120);" and give necessary FPS.
    window.setVerticalSyncEnabled(true);
    //window.setFramerateLimit(120);

    RenderTexture canvas;
    canvas.create(800, 600);
    Sprite sprite;
    sprite.setTexture(canvas.getTexture(), true);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
        Shape.Movement();

        canvas.draw(Shape.DrawCircle());
        canvas.display();

        window.clear();

        window.draw(sprite);
        window.draw(Shape.DrawQuad());

        window.display();
    }
}