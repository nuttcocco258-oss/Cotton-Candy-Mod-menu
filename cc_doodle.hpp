#pragma once
// Trazos chuecos "a mano" para Cotton Candy.
#include <imgui.h>
#include <cmath>

namespace cottoncandy {
    inline constexpr ImU32 LINE = IM_COL32(94, 63, 140, 255);
    inline constexpr ImU32 LILAC = IM_COL32(196, 169, 243, 255);
    inline constexpr ImU32 PINK = IM_COL32(255, 158, 207, 255);
    inline constexpr ImU32 MINT = IM_COL32(150, 232, 205, 255);
    inline constexpr ImU32 WHITE = IM_COL32(255, 255, 255, 255);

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
        float* burst = ImGui::GetStateStorage()->GetFloatRef(key ^ 0x22u, 0.f);
        if (value && *anim == 0.f) *burst = 1.f;
        if (*anim < target) *anim = *anim + step > target ? target : *anim + step;
        else *anim = *anim - step < target ? target : *anim - step;
        float t = *anim;

        // Contorno que se dibuja poco a poco al pasar el ratón.
        float* hover = ImGui::GetStateStorage()->GetFloatRef(key ^ 0x11u, 0.f);
        float dt = ImGui::GetIO().DeltaTime;
        *hover = ImGui::IsItemHovered() ? (*hover + dt * 4.f > 1.f ? 1.f : *hover + dt * 4.f) : 0.f;
        if (*hover > 0.f) {
            ImVec2 p[5] = {
                ImVec2(rowMin.x + 2 * scale, rowMin.y + scale), ImVec2(rowMax.x - 2 * scale, rowMin.y + scale),
                ImVec2(rowMax.x - 2 * scale, rowMax.y - scale), ImVec2(rowMin.x + 2 * scale, rowMax.y - scale),
                ImVec2(rowMin.x + 2 * scale, rowMin.y + scale) };
            float drawn = *hover * 4.f;
            for (int i = 0; i < 4 && drawn > i; i++) {
                float part = drawn - i > 1.f ? 1.f : drawn - i;
                line(dl, p[i], ImVec2(p[i].x + (p[i + 1].x - p[i].x) * part, p[i].y + (p[i + 1].y - p[i].y) * part), 1.2f * scale, PINK);
            }
        }

        // Subrayado de marcador en los módulos activados.
        if (t > 0.f) {
            float from = rowMin.x + 6 * scale, to = min.x - 8 * scale;
            if (to > from)
                line(dl, ImVec2(from, rowMax.y - 3 * scale), ImVec2(from + (to - from) * t, rowMax.y - 3 * scale), 4.f * scale, (MINT & 0x00FFFFFFu) | 0xAA000000u);
        }

        dl->AddRectFilled(min, max, LILAC & IM_COL32(255, 255, 255, 90));
        if (t > 0.f) {
            float half = side * .5f * t;
            ImVec2 c((min.x + max.x) / 2.f, (min.y + max.y) / 2.f);
            dl->AddRectFilled(ImVec2(c.x - half, c.y - half), ImVec2(c.x + half, c.y + half), PINK);
        }
        box(dl, min, max, 1.4f * scale);

        // Chispitas al activar.
        if (*burst > 0.f) {
            *burst -= ImGui::GetIO().DeltaTime * 2.2f;
            ImVec2 c((min.x + max.x) / 2.f, (min.y + max.y) / 2.f);
            float far = side * (.7f + (1.f - *burst) * .8f);
            for (int i = 0; i < 6 && *burst > 0.f; i++) {
                float angle = i * 1.0472f + .4f;
                ImVec2 dir(std::cos(angle), std::sin(angle));
                line(dl, ImVec2(c.x + dir.x * far, c.y + dir.y * far),
                     ImVec2(c.x + dir.x * (far + 5 * scale * *burst), c.y + dir.y * (far + 5 * scale * *burst)),
                     1.8f * scale, i % 2 ? PINK : MINT);
            }
        }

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

    inline void star(ImDrawList* dl, ImVec2 c, float r, ImU32 color) {
        line(dl, ImVec2(c.x - r, c.y), ImVec2(c.x + r, c.y), r * .28f, color);
        line(dl, ImVec2(c.x, c.y - r), ImVec2(c.x, c.y + r), r * .28f, color);
    }

    inline void heart(ImDrawList* dl, ImVec2 c, float r) {
        dl->AddCircleFilled(ImVec2(c.x - r * .5f, c.y - r * .25f), r * .58f, PINK);
        dl->AddCircleFilled(ImVec2(c.x + r * .5f, c.y - r * .25f), r * .58f, PINK);
        dl->AddTriangleFilled(ImVec2(c.x - r * 1.05f, c.y), ImVec2(c.x + r * 1.05f, c.y), ImVec2(c.x, c.y + r), PINK);
    }

    inline void cloud(ImDrawList* dl, ImVec2 c, float r) {
        const ImVec2 parts[3] = { ImVec2(c.x - r, c.y), ImVec2(c.x, c.y - r * .5f), ImVec2(c.x + r, c.y) };
        for (auto const& p : parts) dl->AddCircleFilled(p, r * .85f, LINE);
        for (auto const& p : parts) dl->AddCircleFilled(p, r * .65f, WHITE);
    }

    // Cursor dibujado a mano. Se pinta una sola vez por cuadro, encima de todo.
    inline void cursor(float scale) {
#if !defined(__ANDROID__)
        static int lastFrame = -1;
        if (lastFrame == ImGui::GetFrameCount() || !ImGui::IsMousePosValid()) return;
        lastFrame = ImGui::GetFrameCount();
        ImGui::SetMouseCursor(ImGuiMouseCursor_None);

        auto dl = ImGui::GetForegroundDrawList();
        ImVec2 m = ImGui::GetMousePos();
        float s = 1.15f * scale;
        auto at = [&](float x, float y) { return ImVec2(m.x + x * s, m.y + y * s); };
        const ImVec2 p[7] = { at(0, 0), at(0, 25), at(6, 20), at(11, 30), at(17, 27), at(12, 18), at(20, 18) };
        ImU32 fill = ImGui::IsMouseDown(0) ? MINT : PINK;
        dl->AddTriangleFilled(p[0], p[1], p[2], fill);
        dl->AddTriangleFilled(p[0], p[2], p[5], fill);
        dl->AddTriangleFilled(p[0], p[5], p[6], fill);
        dl->AddTriangleFilled(p[2], p[3], p[4], fill);
        dl->AddTriangleFilled(p[2], p[4], p[5], fill);
        for (int i = 0; i < 7; i++) line(dl, p[i], p[(i + 1) % 7], 2.f * s);

        // Rayones que se mueven junto al cursor.
        float time = static_cast<float>(ImGui::GetTime());
        for (int i = 0; i < 3; i++) {
            float angle = .15f + i * .55f + std::sin(time * 5.f + i * 2.f) * .18f;
            float from = 25.f + std::sin(time * 7.f + i) * 2.f;
            line(dl, at(std::cos(angle) * from, std::sin(angle) * from),
                 at(std::cos(angle) * (from + 7.f), std::sin(angle) * (from + 7.f)), 1.8f * s, i == 1 ? PINK : LINE);
        }
        star(dl, at(24, 34), (3.f + std::sin(time * 6.f)) * s, MINT);
#endif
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
        // Adornos en las esquinas, sobre el borde para no tapar el texto.
        cloud(dl, ImVec2(max.x - 18 * scale, min.y), 6.f * scale);
        heart(dl, ImVec2(min.x + 3 * scale, max.y - 3 * scale), 6.f * scale);
        star(dl, ImVec2(max.x - 2 * scale, max.y - 2 * scale), 7.f * scale, PINK);
        dl->PopClipRect();
        cursor(scale);
    }
}
