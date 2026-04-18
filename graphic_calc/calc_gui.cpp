#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "calc.hpp"
#include <optional>
#include <vector>
#include <string>

struct Button {
    sf::RectangleShape rect;
    sf::Text label;
    std::string value;

    Button(const sf::Font& font, const std::string& text)
        : label(font, text, 22), value(text)
    {}
};

int main() {
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u{420, 520}),
        "BasiCalc"
    );

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        return 1;

    std::string expression;

    //--- Input box ----------------
    sf::RectangleShape inputBox({380.f, 60.f});
    inputBox.setPosition({20.f, 20.f});
    inputBox.setFillColor(sf::Color(240, 240, 240));
    inputBox.setOutlineThickness(2.f);
    inputBox.setOutlineColor(sf::Color::Black);

    sf::Text inputText(font, "", 24);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition({30.f, 35.f});

    //---- Buttons ----------------
    std::vector<Button> buttons;

    const std::vector<std::string> labels = {
        "7","8","9","/",
        "4","5","6","*",
        "1","2","3","-",
        "0",".","^","+",
        "C","<-","=",
    };

    const float bw = 90.f;
    const float bh = 60.f;
    const float startX = 20.f;
    const float startY = 100.f;

    for (size_t i = 0; i < labels.size(); ++i) {
        Button b(font, labels[i]);

        b.rect.setSize({bw, bh});
        b.rect.setFillColor(sf::Color(200, 200, 200));
        b.rect.setOutlineThickness(1.f);
        b.rect.setOutlineColor(sf::Color::Black);

        int col = i % 4;
        int row = i / 4;

        if (labels[i] == "=") {
            b.rect.setSize({bw * 2 + 10.f, bh});
        }

        b.rect.setPosition({
            startX + col * (bw + 10.f),
            startY + row * (bh + 10.f)
        });

        b.label.setFillColor(sf::Color::Black);

        sf::FloatRect bounds = b.label.getLocalBounds();
        b.label.setOrigin(bounds.getCenter());
        b.label.setPosition(b.rect.getPosition() + b.rect.getSize() / 2.f);

        buttons.push_back(std::move(b));
    }

    //Main loop
    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto* text = event->getIf<sf::Event::TextEntered>()) {
                if (text->unicode >= 32 && text->unicode < 127) {
                    expression += static_cast<char>(text->unicode);
                }
            }

            //keyboard controls
            if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Backspace && !expression.empty())
                    expression.pop_back();
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
            }

            //mouse clicks 
            if (auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f pos = window.mapPixelToCoords(mouse->position);

                    for (auto& b : buttons) {
                        if (b.rect.getGlobalBounds().contains(pos)) {

                            if (b.value == "C") {
                                expression.clear();
                            }
                            else if (b.value == "<-") {
                                if (!expression.empty())
                                    expression.pop_back();
                            }
                            else if (b.value == "=") {
                                expression = evaluate_expression(expression);
                            }
                            else {
                                expression += b.value;
                            }
                        }
                    }
                }
            }
        }

        inputText.setString(expression);

        window.clear(sf::Color::White);
        window.draw(inputBox);
        window.draw(inputText);

        for (auto& b : buttons) {
            window.draw(b.rect);
            window.draw(b.label);
        }

        window.display();
    }
}
