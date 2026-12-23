"""Aplica el estilo Cotton Candy al código base. Uso: python apply.py <carpeta del código base>"""
import json, re, shutil, sys
from pathlib import Path

root = Path(sys.argv[1])
extra = Path(__file__).parent / "extra"
gui = root / "src/modules/gui"


def edit(path, old, new, regex=False):
    text = path.read_text(encoding="utf-8")
    pattern = old if regex else re.escape(old)
    result, count = re.subn(pattern, lambda _: new, text)
    if not count:
        sys.exit(f"ERROR: el código base cambió y no encontré esto en {path}:\n{old}")
    path.write_text(result, encoding="utf-8")


shutil.copy(extra / "PatrickHand.ttf", root / "resources/Fonts/PatrickHand.ttf")
shutil.copy(extra / "cottoncandy.json", root / "resources/Themes/cottoncandy.json")
shutil.copy(extra / "cc_doodle.hpp", gui / "imgui/components/cc_doodle.hpp")

mod = json.loads((root / "mod.json").read_text(encoding="utf-8"))
mod["id"] = "cocco.cotton-candy"
mod["name"] = "Cotton Candy"
mod["description"] = "Menú con estilo dibujado a mano."
(root / "mod.json").write_text(json.dumps(mod, indent=4), encoding="utf-8")

manager = gui / "theming/manager.cpp"
edit(manager, '"megaoverlay.json"', '"cottoncandy.json"')
edit(manager, '"catppuccinmacchiato.json"', '"cottoncandy.json"')

hover = r"ImVec4\(0\.0[74]f, 0\.0[74]f, 0\.0[74]f, 0\.5f\)"
lilac = "ImVec4(0.77f, 0.66f, 0.95f, 0.45f)"

megahack = gui / "imgui/components/megahack/megahack.cpp"
edit(megahack, "#include <imgui.h>", '#include <imgui.h>\n#include "../cc_doodle.hpp"')
edit(megahack, hover, lilac, regex=True)
# barrita lateral -> casilla dibujada
edit(megahack, r"ImGui::GetWindowDrawList\(\)->AddRectFilled\([^;]*;",
     "cottoncandy::check(ImGui::GetWindowDrawList(), ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), "
     "value, scale, ImGui::GetItemRectMax().x);", regex=True)
# triángulo de opciones -> flechita chueca
edit(megahack, r"ImGui::GetWindowDrawList\(\)->AddTriangleFilled\([^;]*;",
     """auto dl = ImGui::GetWindowDrawList();
        dl->AddTriangleFilled(ImVec2(left, top), ImVec2(right, (top + bottom) / 2), ImVec2(left, bottom), cottoncandy::LILAC);
        cottoncandy::line(dl, ImVec2(left, top), ImVec2(right, (top + bottom) / 2), 2.f * scale);
        cottoncandy::line(dl, ImVec2(right, (top + bottom) / 2), ImVec2(left, bottom), 2.f * scale);
        cottoncandy::line(dl, ImVec2(left, bottom), ImVec2(left, top), 2.f * scale);
        cottoncandy::check(dl, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), value, scale, left - 4.f * scale);""",
     regex=True)
# dos rayitas de los botones -> caja chueca
edit(megahack, r"ImGui::GetWindowDrawList\(\)->AddLine\([^;]*;\s*ImGui::GetWindowDrawList\(\)->AddLine\([^;]*;",
     """cottoncandy::box(ImGui::GetWindowDrawList(),
            ImVec2(ImGui::GetItemRectMin().x + 3, ImGui::GetItemRectMin().y + 2),
            ImVec2(ImGui::GetItemRectMax().x - 3, ImGui::GetItemRectMax().y - 2), 1.6f * scale);""",
     regex=True)

theme = gui / "imgui/components/theme.cpp"
edit(theme, "#include <imgui", '#include "cc_doodle.hpp"\n#include <imgui')
edit(theme, "ImVec4(1, 1, 1, 1)", "static_cast<ImVec4>(ThemeManager::get()->getForegroundColor())")
edit(theme, r"void Theme::endWindow\(\) const \{", "void Theme::endWindow() const {\n        cottoncandy::frame(ThemeManager::get()->getGlobalScale());", regex=True)

# ---- Noclip mejorado ----
noclip = root / "src/hacks/Player/Noclip.cpp"
# tint encendido, rosa, suave
edit(noclip, 'config::setIfEmpty("player.noclip.opacity", 90.f);',
     'config::setIfEmpty("player.noclip.opacity", 35.f);\n            config::setIfEmpty("player.noclip.tint", true);\n            config::setIfEmpty("Ver hitbox al morir", true);')
edit(noclip, 'config::setIfEmpty("player.noclip.time", 0.f);', 'config::setIfEmpty("player.noclip.time", 0.35f);')
edit(noclip, 'config::setIfEmpty("player.noclip.color", gui::Colors::RED);',
     'config::setIfEmpty("player.noclip.color", gui::Color(1.f, 0.43f, 0.71f));')
edit(noclip, 'options->addToggle("player.noclip.tint");',
     'options->addToggle("player.noclip.tint");\n                   options->addToggle("Ver hitbox al morir");')
# hitboxes por un momento cuando noclip te salva (solo al empezar a tocar)
edit(noclip, "fields->m_wouldDieFrame = true;\n", """if (object && m_objectLayer && !fields->m_wouldDieFrame && !fields->m_deadLastFrame
                    && config::get<bool>("Ver hitbox al morir", true)) {
                    constexpr int tag = 434301;
                    m_objectLayer->removeChildByTag(tag);
                    auto draw = cocos2d::CCDrawNode::create();
                    auto rect = [draw](cocos2d::CCRect const& r, cocos2d::ccColor4F color) {
                        cocos2d::CCPoint a = { r.getMinX(), r.getMinY() }, b = { r.getMaxX(), r.getMinY() };
                        cocos2d::CCPoint c = { r.getMaxX(), r.getMaxY() }, d = { r.getMinX(), r.getMaxY() };
                        draw->drawSegment(a, b, .7f, color);
                        draw->drawSegment(b, c, .7f, color);
                        draw->drawSegment(c, d, .7f, color);
                        draw->drawSegment(d, a, .7f, color);
                    };
                    // todas las hitboxes cercanas: rojo = peligro, azul = bloques, amarillo = orbes, portales, etc.
                    for (auto obj : geode::cocos::CCArrayExt<GameObject*>(m_objects)) {
                        if (!obj || !m_player1) continue;
                        auto type = obj->m_objectType;
                        if (type == GameObjectType::Decoration || type == GameObjectType::Modifier) continue;
                        auto center = obj->getPosition();
                        if (std::abs(center.x - m_player1->getPositionX()) > 700.f) continue;
                        if (std::abs(center.y - m_player1->getPositionY()) > 450.f) continue;

                        cocos2d::ccColor4F color = { 1.f, 0.85f, 0.2f, 1.f };
                        if (type == GameObjectType::Hazard || type == GameObjectType::AnimatedHazard) color = { 1.f, 0.15f, 0.2f, 1.f };
                        else if (type == GameObjectType::Solid || type == GameObjectType::Slope) color = { 0.2f, 0.65f, 1.f, 1.f };

                        float radius = obj->m_objectRadius * std::max(obj->getScaleX(), obj->getScaleY());
                        if (radius <= 0.f) {
                            rect(obj->getObjectRect(), color);
                            continue;
                        }
                        cocos2d::CCPoint previous = { center.x + radius, center.y };
                        for (int i = 1; i <= 24; i++) {
                            float angle = i * 0.26179939f;
                            cocos2d::CCPoint q = { center.x + std::cos(angle) * radius, center.y + std::sin(angle) * radius };
                            draw->drawSegment(previous, q, .7f, color);
                            previous = q;
                        }
                    }
                    // tu icono: verde
                    cocos2d::ccColor4F green = { 0.2f, 1.f, 0.6f, 1.f };
                    if (m_player1) rect(m_player1->getObjectRect(), green);
                    if (m_player2 && m_player2->isVisible()) rect(m_player2->getObjectRect(), green);
                    draw->setTag(tag);
                    m_objectLayer->addChild(draw, 10000);
                    draw->runAction(cocos2d::CCSequence::create(
                        cocos2d::CCDelayTime::create(0.5f), cocos2d::CCRemoveSelf::create(), nullptr));
                }
                fields->m_wouldDieFrame = true;
""")
# tint nuevo: misma fuerza siempre, se apaga suave y el color cambia al instante
edit(noclip, r'if \(config::get<bool>\("player\.noclip\.tint", false\) && fields->m_noclipTint && !m_hasCompletedLevel[\s\S]*?(?=PlayLayer::postUpdate\(dt\);)',
     """if (auto tint = fields->m_noclipTint) {
                if (fields->m_wouldDie) fields->m_tintOpacity = std::min(1.f, fields->m_tintOpacity + std::max(static_cast<float>(dt) / 0.12f, 0.3f));
                else {
                    float time = config::get<double>("player.noclip.time", 0.35);
                    fields->m_tintOpacity = std::max(0.f, fields->m_tintOpacity - dt / std::max(time, 0.05f));
                }
                fields->m_wouldDie = false;

                bool visible = config::get<bool>("player.noclip.tint", false) && !m_hasCompletedLevel && !m_player1->m_isDead;
                double strength = std::clamp(config::get<double>("player.noclip.opacity", 35.0) / 100.0, 0.0, 1.0);
                tint->setColor(config::get<gui::Color>("player.noclip.color", gui::Colors::RED).toCCColor3B());
                tint->setOpacity(static_cast<GLubyte>(visible ? fields->m_tintOpacity * strength * 255.0 : 0.0));
            }

            """, regex=True)

print("Cotton Candy aplicado.")
