#ifndef EFFECTS_H
#define EFFECTS_H

// SFML drawing helpers shared by the screens: floating sparkles, buttons with
// a hover state, and the health bar. The maths lives in Anim.h.

#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>
#include "Anim.h"
#include <algorithm>

// Colour used for a type's attack effect and its highlight on the selection screen.
inline sf::Color typeColor(const std::string& type) {
    static const std::map<std::string, sf::Color> colors = {
        {"Fire", sf::Color(255, 120, 40)},      {"Water", sf::Color(70, 160, 255)},
        {"Earth", sf::Color(170, 125, 70)},     {"Electric", sf::Color(255, 225, 70)},
        {"Air", sf::Color(190, 235, 245)},      {"Cyberpunk", sf::Color(255, 70, 210)},
        {"Shadow", sf::Color(160, 90, 230)},    {"Magic", sf::Color(235, 205, 100)},
        {"Ice", sf::Color(150, 225, 255)},      {"Scorpion", sf::Color(210, 90, 70)},
        {"Tsunami", sf::Color(50, 120, 210)},   {"Lava", sf::Color(255, 80, 35)}};
    auto it = colors.find(type);
    return it == colors.end() ? sf::Color::White : it->second;
}

// Slow drifting glow dots that sit over a background.
class Sparkles {
public:
    explicit Sparkles(sf::Vector2f area, int count = 36, sf::Color tint = sf::Color(255, 240, 200))
        : area_(area), tint_(tint) {
        for (int i = 0; i < count; ++i) {
            Dot d;
            d.pos = {rnd(0, area.x), rnd(0, area.y)};
            d.speed = rnd(8, 30);
            d.radius = rnd(1.5f, 4.5f);
            d.phase = rnd(0, 6.28f);
            d.sway = rnd(6, 22);
            dots_.push_back(d);
        }
    }

    void update(float dt) {
        time_ += dt;
        for (auto& d : dots_) {
            d.pos.y -= d.speed * dt;
            if (d.pos.y < -10) {
                d.pos.y = area_.y + 10;
                d.pos.x = rnd(0, area_.x);
            }
        }
    }

    void draw(sf::RenderTarget& target) const {
        sf::CircleShape dot;
        for (const auto& d : dots_) {
            float twinkle = 0.5f + 0.5f * std::sin(time_ * 2.f + d.phase);
            float x = d.pos.x + std::sin(time_ * 0.8f + d.phase) * d.sway;
            sf::Color halo = tint_;
            halo.a = (sf::Uint8)(30 + 40 * twinkle);
            dot.setRadius(d.radius * 2.6f);
            dot.setOrigin(d.radius * 2.6f, d.radius * 2.6f);
            dot.setPosition(x, d.pos.y);
            dot.setFillColor(halo);
            target.draw(dot);
            sf::Color core = tint_;
            core.a = (sf::Uint8)(110 + 120 * twinkle);
            dot.setRadius(d.radius);
            dot.setOrigin(d.radius, d.radius);
            dot.setFillColor(core);
            target.draw(dot);
        }
    }

private:
    struct Dot { sf::Vector2f pos; float speed, radius, phase, sway; };
    static float rnd(float lo, float hi) { return lo + (hi - lo) * (std::rand() / (float)RAND_MAX); }
    sf::Vector2f area_;
    sf::Color tint_;
    std::vector<Dot> dots_;
    float time_ = 0.f;
};

// A button with a drop shadow, a lighter fill under the mouse, and a centred label.
inline void drawButton(sf::RenderTarget& target, const sf::FloatRect& rect, const std::string& label,
                       sf::Font& font, sf::Color fill, bool hovered, unsigned textSize = 22) {
    sf::RectangleShape shadow(sf::Vector2f(rect.width, rect.height));
    shadow.setPosition(rect.left + 3, rect.top + 5);
    shadow.setFillColor(sf::Color(0, 0, 0, 90));
    target.draw(shadow);

    sf::Color c = fill;
    if (hovered) {
        c.r = (sf::Uint8)std::min(255, c.r + 35);
        c.g = (sf::Uint8)std::min(255, c.g + 35);
        c.b = (sf::Uint8)std::min(255, c.b + 35);
    }
    sf::RectangleShape box(sf::Vector2f(rect.width, rect.height));
    box.setPosition(rect.left, rect.top - (hovered ? 2.f : 0.f));
    box.setFillColor(c);
    box.setOutlineThickness(2);
    box.setOutlineColor(sf::Color(255, 255, 255, 190));
    target.draw(box);

    sf::Text text(label, font, textSize);
    text.setFillColor(sf::Color(20, 20, 30));
    text.setStyle(sf::Text::Bold);
    sf::FloatRect b = text.getLocalBounds();
    text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    text.setPosition(rect.left + rect.width / 2.f, rect.top + rect.height / 2.f - (hovered ? 2.f : 0.f));
    target.draw(text);
}

// Health bar. `shown` can be fractional so the bar can drain smoothly.
inline void drawHpBar(sf::RenderTarget& target, float x, float y, float w, float h, float shown, int maxHp) {
    float frac = maxHp > 0 ? anim::clamp01(shown / maxHp) : 0.f;

    sf::RectangleShape back(sf::Vector2f(w, h));
    back.setPosition(x, y);
    back.setFillColor(sf::Color(20, 20, 30, 200));
    back.setOutlineThickness(2);
    back.setOutlineColor(sf::Color(255, 255, 255, 220));
    target.draw(back);

    anim::Rgb c = anim::hpColor(frac);
    sf::RectangleShape fill(sf::Vector2f(w * frac, h));
    fill.setPosition(x, y);
    fill.setFillColor(sf::Color(c.r, c.g, c.b));
    target.draw(fill);

    sf::RectangleShape shine(sf::Vector2f(w * frac, h * 0.35f));
    shine.setPosition(x, y);
    shine.setFillColor(sf::Color(255, 255, 255, 70));
    target.draw(shine);
}

#endif
