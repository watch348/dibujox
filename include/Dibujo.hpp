#pragma once
#include <vector>
#include <string>
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>

class Dibujo {
public:
    int x, y;
    std::vector<std::u32string> figura;
    ftxui::Color color;
    bool visible = true;
    bool flotar = false;

    Dibujo(int x, int y, const std::vector<std::u32string>& figura,
           ftxui::Color color = ftxui::Color::White)
        : x(x), y(y), figura(figura), color(color) {}

    void Dibujar(ftxui::Screen& screen) const {
        if (!visible) return;
        for (size_t row = 0; row < figura.size(); ++row) {
            for (size_t col = 0; col < figura[row].size(); ++col) {
                int px = x + static_cast<int>(col);
                int py = y + static_cast<int>(row);
                if (px < 0 || py < 0 || px >= screen.dimx() || py >= screen.dimy()) continue;
                if (figura[row][col] == U' ') continue;
                auto& pixel = screen.PixelAt(px, py);
                pixel.character = figura[row][col];
                pixel.bold = true;
                pixel.foreground_color = color;
            }
        }
    }

    void FlotarPaso(int frame, int rango = 1) {
        if (!flotar) return;
        y += (frame % (rango * 4) < rango * 2) ? 0 : -1;
    }

    void SetFigura(const std::vector<std::u32string>& f) { figura = f; }
    int Ancho() const { return figura.empty() ? 0 : (int)figura[0].size(); }
    int Alto() const { return (int)figura.size(); }
};
