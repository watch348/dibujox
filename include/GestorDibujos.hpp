#pragma once
#include <vector>
#include "Dibujo.hpp"
#include <ftxui/screen/screen.hpp>

class GestorDibujos {
public:
    std::vector<Dibujo> dibujos;

    void Agregar(const Dibujo& d) { dibujos.push_back(d); }
    void Mover(size_t idx, int dx, int dy) { if (idx < dibujos.size()) { dibujos[idx].x += dx; dibujos[idx].y += dy; } }
    void SetVisible(size_t idx, bool v) { if (idx < dibujos.size()) dibujos[idx].visible = v; }
    void AplicarFlotacion(int frame) { for (auto& d : dibujos) d.FlotarPaso(frame); }
    void DibujarTodos(ftxui::Screen& s) const { for (const auto& d : dibujos) if (d.visible) d.Dibujar(s); }
    void Limpiar() { dibujos.clear(); }
    void MoverTodosWrap(int dx, int dy, int ancho, int alto) {
        for (auto& d : dibujos) {
            d.x += dx; d.y += dy;
            int w = d.Ancho(), h = d.Alto();
            if (d.x + w < 0) d.x = ancho - 1;
            if (d.x > ancho - 1) d.x = -w;
            if (d.y < 0) d.y = alto - h;
            if (d.y > alto - h) d.y = 0;
        }
    }
    void SetFigura(size_t idx, const std::vector<std::u32string>& f) { if (idx < dibujos.size()) dibujos[idx].SetFigura(f); }
};
