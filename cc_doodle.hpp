#pragma once
// Trazos chuecos "a mano" para Cotton Candy.
#include <imgui.h>
#include <cmath>

namespace cottoncandy {
    inline constexpr ImU32 LINE = IM_COL32(94, 63, 140, 255);
    inline constexpr ImU32 LILAC = IM_COL32(196, 169, 243, 255);
    inline constexpr ImU32 PINK = IM_COL32(255, 158, 207, 255);

    // Temblor repetible: cambia unas 5 veces por segundo, como animación dibujada.
    inline float jitter(float seed, float amount) {
        float frame = std::floor(static_cast<float>(ImGui::GetTime()) * 5.f);
        float n = std::sin(seed * 12.9898f + frame * 78.233f) * 43758.5453f;
        return ((n - std::floor(n)) * 2.f - 1.f) * amount;
    }

    inline void line(ImDrawList* dl, ImVec2 a, ImVec2 b, float width, ImU32 color = LINE) {
        float length = std::hypot(b.x - a.x, b.y - a.y);
        int steps = static_cast<int>(length / 22.f) + 1;
        float seed = a.x + a.y * 3.f + b.x * 7.f + b.y * 11.f;
        float wobble = width * .8f;
        ImVec2 previous(a.x + jitter(seed, wobble), a.y + jitter(seed + 1, wobble));
        for (int i = 1; i <= steps; i++) {
            float t = static_cast<float>(i) / steps;
            ImVec2 p(a.x + (b.x - a.x) * t + jitter(seed + i * 2, wobble),
                     a.y + (b.y - a.y) * t + jitter(seed + i * 2 + 1, wobble));
            dl->AddLine(previous, p, color, width);
            previous = p;
        }
    }

    inline void box(ImDrawList* dl, ImVec2 min, ImVec2 max, float width, ImU32 color = LINE) {
        // Cada lado se pasa y se tuerce distinto, como hecho con prisa.
        float w = width;
        line(dl, ImVec2(min.x - 2 * w, min.y + .6f * w), ImVec2(max.x + w, min.y - .6f * w), w, color);
        line(dl, ImVec2(max.x - .5f * w, min.y - 2 * w), ImVec2(max.x + .7f * w, max.y + w), w, color);
        line(dl, ImVec2(max.x + 1.8f * w, max.y - .4f * w), ImVec2(min.x - w, max.y + .7f * w), w, color);
        line(dl, ImVec2(min.x + .6f * w, max.y + 1.8f * w), ImVec2(min.x - .5f * w, min.y - w), w, color);
    }

    // Casilla a la derecha de la fila: se rellena suave y se marca con palomita.
    inline void check(ImDrawList* dl, ImVec2 rowMin, ImVec2 rowMax, bool value, float scale, float right) {
        float side = (rowMax.y - rowMin.y) * .62f;
        float y = (rowMin.y + rowMax.y - side) / 2.f;
        ImVec2 min(right - side - 6.f * scale, y), max(right - 6.f * scale, y + side);

        // Animación 0..1 guardada por módulo (clave aparte para no pisar otros datos).
        ImGuiID key = ImGui::GetItemID() ^ 0x43430001u;
        float* anim = ImGui::GetStateStorage()->GetFloatRef(key, value ? 1.f : 0.f);
        float step = ImGui::GetIO().DeltaTime * 7.f;
        float target = value ? 1.f : 0.f;
        if (*anim < target) *anim = *anim + step > target ? target : *anim + step;
        else *anim = *anim - step < target ? target : *anim - step;
        float t = *anim;

        // Contorno rosa al pasar el ratón.
        if (ImGui::IsItemHovered())
            box(dl, ImVec2(rowMin.x + 2 * scale, rowMin.y + scale), ImVec2(rowMax.x - 2 * scale, rowMax.y - scale), 1.2f * scale, PINK);

        dl->AddRectFilled(min, max, LILAC & IM_COL32(255, 255, 255, 90));
        if (t > 0.f) {
            float half = side * .5f * t;
            ImVec2 c((min.x + max.x) / 2.f, (min.y + max.y) / 2.f);
            dl->AddRectFilled(ImVec2(c.x - half, c.y - half), ImVec2(c.x + half, c.y + half), PINK);
        }
        box(dl, min, max, 1.4f * scale);

        if (t > 0.f) {
            ImVec2 a(min.x + side * .18f, min.y + side * .52f);
            ImVec2 b(min.x + side * .42f, min.y + side * .80f);
            ImVec2 end(min.x + side * 1.08f, min.y - side * .05f);
            float first = t < .4f ? t / .4f : 1.f;
            line(dl, a, ImVec2(a.x + (b.x - a.x) * first, a.y + (b.y - a.y) * first), 2.6f * scale);
            if (t > .4f) {
                float second = (t - .4f) / .6f;
                line(dl, b, ImVec2(b.x + (end.x - b.x) * second, b.y + (end.y - b.y) * second), 2.6f * scale);
            }
        }
    }

    // Contorno repasado alrededor de toda la ventana.
    inline void frame(float scale) {
        auto dl = ImGui::GetWindowDrawList();
        ImVec2 pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
        ImVec2 min(pos.x + 2 * scale, pos.y + 2 * scale), max(pos.x + size.x - 2 * scale, pos.y + size.y - 2 * scale);
        dl->PushClipRectFullScreen();
        box(dl, min, max, 2.4f * scale);
        // Segunda pasada, como si el marco se hubiera repasado con lila.
        box(dl, ImVec2(min.x + 3 * scale, min.y + 3 * scale), ImVec2(max.x - 3 * scale, max.y - 3 * scale), 1.f * scale, LILAC);
        dl->PopClipRect();
    }
}
