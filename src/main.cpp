#include <iostream>

#include "quidditch/command_parser.h"

#include <SFML/Graphics.hpp>
#include <thread>
#include <string>
#include <queue>
#include <mutex>

std::atomic<bool> running(true);
std::queue<std::string> inputQueue;
std::mutex inputMutex;

void inputThread() {
    std::cout << "Command parser started. Type 'quit' to exit.\n";
    std::string input;
    while (running) {
        if (std::getline(std::cin, input)) {
            std::lock_guard lock(inputMutex);
            inputQueue.push(input);
        } else {
            running = false; // EOF or error, signal to stop
        }
    }
}
int main() {
    std::cout << "SFML Version: " << SFML_VERSION_MAJOR << "."
             << SFML_VERSION_MINOR << "."
             << SFML_VERSION_PATCH << std::endl;
    std::atomic running{true};
    std::shared_ptr<sf::RenderWindow> window = std::make_shared<sf::RenderWindow>(sf::VideoMode{{800, 600}}, "Quidditch Command Parser");
    std::unique_ptr<quidditch::Scene> scene = std::make_unique<quidditch::Scene>(window);
    quidditch::CommandParser parser;

    sf::View view(window->getDefaultView());
    window->setView(view);

    std::thread t(inputThread);

//    auto cmd = "add circle (100, 100) 50.0\nadd line (100, 50) (-10, -50)\n"; // Example commands
//    parser.ParseAndUpdate(cmd, *scene); // Draw calls inside ParseAndUpdate
    auto dragging = false;
    sf::Vector2f lastMousePos{} ;
    while (window->isOpen() && running) {
        while (const auto event = window->pollEvent()) {
            if (!event) {
                break;
            }
            if (const auto closedEvent = event->getIf<sf::Event::Closed>()) {
                running = false;
                window->close();
            }
            if (const auto mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseEvent->button == sf::Mouse::Button::Left) {
                    std::cout << "Left Mouse Button Pressed\n";
                    dragging = true;
                    lastMousePos = window->mapPixelToCoords(mouseEvent->position);
                }
            }
            if (const auto mouseEvent = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseEvent->button == sf::Mouse::Button::Left) {
                    std::cout << "Left Mouse Button Released\n";
                    dragging = false;
                }
            }
            if (const auto mouseEvent = event->getIf<sf::Event::MouseMoved>()) {
                if (dragging) {
                    // sf::Vector2i delta = mouseEvent->position - lastMousePos;
                    auto delta = lastMousePos - window->mapPixelToCoords(mouseEvent->position);
                    auto worldPosition = window->mapPixelToCoords(mouseEvent->position);
                    std::cout << "[DHARA_DEBUG: Handling dragging] Mouse moving to (" << worldPosition.x << ", " << worldPosition.y << ")\n";
                    view.move(delta);
                    window->setView(view);
                    lastMousePos = worldPosition;
                    scene->MouseMove(lastMousePos);
                }
            }
            // window->handleEvents([&](const sf::Event::Closed &) {
            //     running = false;
            //     window->close();
            // });
            //
            // window->handleEvents([&](const sf::Event::MouseWheelScrolled &event) {
            //     if (event.delta > 0) {
            //         std::cout << "Zooming In\n";
            //     } else {
            //         std::cout << "Zooming Out\n";
            //     }
            // });

            // window->handleEvents([&](const sf::Event::MouseButtonPressed &event) {
            //     if (event.button == sf::Mouse::Button::Left) {
            //         std::cout << "HANDLE EVENTS _---- Left Mouse Button Pressed\n";
            //         dragging = true;
            //         lastMousePos = event.position;
            //     } else if (event.button == sf::Mouse::Button::Right) {
            //         std::cout << "HANDLE EVENTS _---- Right Mouse Button Pressed. Do nothing\n";
            //     }
            // });
            // window->handleEvents([&](const sf::Event::MouseButtonReleased &event) {
            //     if (event.button == sf::Mouse::Button::Left) {
            //         std::cout << "Left Mouse Button Released\n";
            //         dragging = false;
            //     }
            // });
            // window->handleEvents([&](const sf::Event::MouseMoved &event) {
            //     if (dragging) {
            //         // sf::Vector2i delta = event.position - lastMousePos;
            //         auto delta = window->mapPixelToCoords(lastMousePos) - window->mapPixelToCoords(event.position);
            //         // view.move(delta);
            //         window->setView(view);
            //         lastMousePos = event.position;
            //         scene->MouseMove(lastMousePos);
            //         std::cout << "[DHARA_DEBUG: Handling dragging]Panning view by (" << -delta.x << ", " << -delta.y << ")\n";
            //     }
            // });

            // window->handleEvents([&]const sf::Event::KeyPressed )
            // Process queued inputs
            //        std::unique_lock<std::mutex> lock(inputMutex);
            while (!inputQueue.empty()) {
                const std::string cmd = inputQueue.front();
                std::cout << "[DHARA_DEBUG] Processing command: " << cmd << "\n";
                inputQueue.pop();
                //            lock.unlock();
                if (cmd == "quit") {
                    running = false;
                    std::cout << "Exiting command parser.\n";
                } else {
                    //                std::cout << "[DHARA_DEBUG] Parsing command: " << cmd << "\n";
                    parser.ParseAndUpdate(cmd, *scene); // Draw calls inside ParseAndUpdate
                }
            }
            scene->Draw();
            window->display();
        }
    }

    running = false;
    t.join();
    std::cout << "Exiting application.\n";

    // Cleanup if needed, smart pointers handle most cases.
    return 0;
}
