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
            std::lock_guard<std::mutex> lock(inputMutex);
            inputQueue.push(input);
        } else {
            running = false; // EOF or error, signal to stop
        }
    }
}
int main() {
    std::atomic<bool> running{true};
    std::shared_ptr<sf::RenderWindow> window = std::make_shared<sf::RenderWindow>(sf::VideoMode{{800, 600}}, "Quidditch Command Parser");
    std::unique_ptr<quidditch::Scene> scene = std::make_unique<quidditch::Scene>(window);
    quidditch::CommandParser parser;

    std::thread t(inputThread);

//    auto cmd = "add circle (100, 100) 50.0\nadd line (100, 50) (-10, -50)\n"; // Example commands
//    parser.ParseAndUpdate(cmd, *scene); // Draw calls inside ParseAndUpdate
    while (window->isOpen() && running) {
        window->handleEvents([&](const sf::Event::Closed&) { running = false; window->close(); });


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

    running = false;
    t.join();
    std::cout << "Exiting application.\n";

    // Cleanup if needed, smart pointers handle most cases.
    return 0;
}
