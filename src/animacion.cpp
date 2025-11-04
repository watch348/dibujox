#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include <thread>
#include <chrono>
#include <iostream>
#include "Dibujo.hpp"
#include "GestorDibujos.hpp"

using namespace ftxui;

int main() {
    auto screen = Screen::Create(
        Dimension::Fixed(80),
        Dimension::Fixed(24)
    );

    const std::vector<std::u32string> run_R1 = {
        U" o>  ",
        U"/|   ",
        U"/ \\  "
    };
    const std::vector<std::u32string> run_R2 = {
        U" _o> ",
        U"  /| ",
        U" / \\ "
    };
    const std::vector<std::u32string> run_L1 = {
        U"  <o ",
        U"   |\\",
        U"  / \\"
    };
    const std::vector<std::u32string> run_L2 = {
        U" <o_ ",
        U" |\\  ",
        U" / \\ "
    };
    const std::vector<std::u32string> run_F = {
        U" \\o/ ",
        U"  |  ",
        U" / \\ "
    };

    GestorDibujos gestor;
    gestor.Agregar(Dibujo(5, 6, run_R1, Color::Green));
    gestor.Agregar(Dibujo(20, 10, run_R2, Color::BlueLight));
    gestor.Agregar(Dibujo(40, 8, run_L1, Color::Yellow));
    gestor.Agregar(Dibujo(55, 12, run_L2, Color::Magenta));
    gestor.Agregar(Dibujo(70, 14, run_F, Color::White));

    if (!gestor.dibujos.empty()) {
        gestor.dibujos[0].flotar = true;
        gestor.dibujos[4].flotar = true;
    }

    const int frames = 600;
    int dx1 = +1;
    int dx2 = +1;
    int dx3 = -1;
    int dx4 = -1;
    int dx5 = 0;

    for (int frame = 0; frame < frames; ++frame) {
        screen.Clear();

        auto mover_wrap = [&](Dibujo& d, int dx) {
            int w = d.figura.empty() ? 0 : (int)d.figura[0].size();
            int h = (int)d.figura.size();
            d.x += dx;
            if (d.x + w < 0) d.x = screen.dimx() - 1;
            if (d.x > screen.dimx() - 1) d.x = -w;
            if (d.y < 0) d.y = 0;
            if (d.y > screen.dimy() - h) d.y = screen.dimy() - h;
        };

        mover_wrap(gestor.dibujos[0], dx1);
        if (frame % 2 == 0) mover_wrap(gestor.dibujos[1], dx2);
        mover_wrap(gestor.dibujos[2], dx3);
        if (frame % 3 == 0) mover_wrap(gestor.dibujos[3], dx4);
        mover_wrap(gestor.dibujos[4], dx5);

        for (auto& d : gestor.dibujos) d.FlotarPaso(frame);

        gestor.DibujarTodos(screen);

        std::cout << screen.ToString();
        std::cout << screen.ResetPosition() << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(90));
    }

    return 0;
}
