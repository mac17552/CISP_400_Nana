// Include important C++ libraries here

#include <SFML/Graphics.hpp>

#include <SFML/Audio.hpp>

#include <iostream>

#include <sstream>

#include <vector>
#include <filesystem>

using namespace sf;
using namespace std;


int main() {
	RenderWindow window(VideoMode(200, 200), "SFML works!");
	CircleShape shape(100.f);
	shape.setFillColor(Color::Green);

		Font font;
		if (!font.loadFromFile("arial.ttf"))
		{
			// error...
			return 1;
		}
		Text text;

		// select the font
		text.setFont(font); // font is a sf::Font

		// set the string to display
		text.setString("Hello world");

		// set the character size
		text.setCharacterSize(24); // in pixels, not points!

		// set the color
		text.setFillColor(Color::Red);

		// set the text style
		text.setStyle(Text::Bold | Text::Underlined);
	
		
		while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}








		// inside the main loop, between window.clear() and window.display()

		window.clear();
		
		window.draw(shape);
		window.draw(text);
		window.display();
		
	}
	return 0;
}