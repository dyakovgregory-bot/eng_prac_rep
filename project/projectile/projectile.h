#pragma once

enum class ProjColor { Red, Green, Blue };

class Projectile
{
public:
    Projectile(int line, double posX, double speed, int directionSign, ProjColor color, int skinIndex = 0);

    void update(double dt);
    bool offScreen() const;

    int line() const { return line_; }
    double posX() const { return posX_; }
    double posY() const { return posY_; }
    double width() const { return width_; }
    double height() const { return height_; }
    bool counted() const { return counted_; }
    int dirSign() const { return directionSign_; }
    ProjColor color() const { return color_; }
    void markCounted() { counted_ = true; }
    bool blocked() const { return blocked_; }
    void markBlocked() { blocked_ = true; counted_ = true; }
    int skinIndex() const { return skinIndex_; }

private:
    int line_;
    double posX_, posY_, width_, height_;
    double speed_;
    int directionSign_;   // +1 → движется вправо, -1 → влево
    bool counted_;   // уже обработан в коллизии
    ProjColor color_;
    bool blocked_;
    int skinIndex_;
};
