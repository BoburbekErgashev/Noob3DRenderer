#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include "color.hpp"
#include <random>
#include "pngwriter.hpp"
#include "mesh.hpp"
#include "Raytracer.hpp"
#include "Lightsource.hpp"


int main()
{

    int framerate = 60;
    sf::Vector2u resolution = sf::VideoMode::getDesktopMode().size;
    unsigned int width = resolution.x, height = resolution.y;


    Camera cam(Vector3D(0, 0, 0), 600, width, height);
    Mesh mesh(Vector3D(0, 0, 80), "lamb.obj");

    World_Light ligtsource(Vector3D(120, 120, 160));


    sf::RenderWindow window(sf::VideoMode({ width, height }), "Noob Renderer", sf::Style::Default, sf::State::Fullscreen);
    window.setFramerateLimit(framerate);

    float move_speed = 100.0f;
    float fast_move = 1;
    sf::Clock clock;
    sf::Clock render_time;
    float delta_time = 1 / framerate;

    float mouse_delta_x, mouse_delta_y, pitch = 0, yaw = 0;
    int local_center_x = width / 2;
    int local_center_y = height / 2;
    float camera_sensitivity = 0.15;
    
    window.setMouseCursorVisible(false);
    window.setMouseCursorGrabbed(true);


    sf::Mouse::setPosition({ local_center_x, local_center_y }, window);


    sf::Font font("font.ttf");
    sf::Text text(font);
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Green);


    mesh.rotate_local(Vector3D(0, 180, 0));

    while (window.isOpen())
    {
        delta_time = clock.restart().asSeconds();


        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }


        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad9)) {
            fast_move = 3;
        }
        else {
            fast_move = 1;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad8)) {
            cam.move_forward(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad5)) {
            cam.move_backward(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad6)) {
            cam.move_right(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad4)) {
            cam.move_left(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            cam.move_up(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad0)) {
            cam.move_down(move_speed * delta_time * fast_move);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::T)) {
            mesh.triangulate();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
            render_time.start();
            raytrace(cam, mesh, ligtsource);
            std::cout << render_time.reset().asSeconds();
            window.close();
        }



        mouse_delta_x = sf::Mouse::getPosition(window).x - local_center_x;
        mouse_delta_y = sf::Mouse::getPosition(window).y - local_center_y;

        sf::Mouse::setPosition({ local_center_x, local_center_y }, window);

        yaw += mouse_delta_x * camera_sensitivity;
        pitch += mouse_delta_y * camera_sensitivity;

        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        cam.set_yaw(yaw);
        cam.set_pitch(pitch);
        mesh.rotate_local(Vector3D(0, 0, 0));
        mesh.project(cam);

        window.clear();


        text.setString(std::to_string(1.f / delta_time));
        window.draw(text);

        for (const auto& edge : mesh.projection) {
            std::array line =
            {
                sf::Vertex{sf::Vector2f(edge.start.x, edge.start.y)},
                sf::Vertex{sf::Vector2f(edge.end.x, edge.end.y)}
            };

            window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
        }

        window.display();
    }
}