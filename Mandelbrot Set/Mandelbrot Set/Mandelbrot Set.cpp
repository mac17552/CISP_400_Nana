#include <SFML/Graphics.hpp>
#include "Complexplane.h"

using namespace sf;

int main()
{
    int width =
        VideoMode::getDesktopMode().width / 2;

    int height =
        VideoMode::getDesktopMode().height / 2;

    RenderWindow window(
        VideoMode(width, height),
        "Mandelbrot Set");

    ComplexPlane plane(width, height);

    Font font;
    font.loadFromFile("arial.ttf");

    Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(Color::White);

    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type ==
                Event::MouseMoved)
            {
                plane.setMouseLocation(
                    Mouse::getPosition(window));
            }

            if (event.type ==
                Event::MouseButtonPressed)
            {
                if (event.mouseButton.button
                    == Mouse::Left)
                {
                    plane.setCenter(
                        Mouse::getPosition(window));

                    plane.zoomIn();
                }

                if (event.mouseButton.button
                    == Mouse::Right)
                {
                    plane.setCenter(
                        Mouse::getPosition(window));

                    plane.zoomOut();
                }
            }
        }

        if (Keyboard::isKeyPressed(
            Keyboard::Escape))
        {
            window.close();
        }

        plane.updateRender();

        plane.loadText(text);

        window.clear();

        window.draw(plane);
        window.draw(text);

        window.display();
    }

    return 0;
}
