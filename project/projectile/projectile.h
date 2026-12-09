#pragma once

class Projectile
{
public:
    Projectile(int line, double posX, double speed, int directionSign);

    void update(double dt);
    bool offScreen() const;

    int line() const { return line_; }
    double posX() const { return posX_; }
    double posY() const { return posY_; }
    double width() const { return width_; }
    double height() const { return height_; }
    bool counted() const { return counted_; }
    void markCounted() { counted_ = true; }

private:
    int line_;
    double posX_, posY_, width_, height_;
    double speed_;
    int directionSign_;   // +1 → движется вправо, -1 → влево
    bool counted_;   // уже обработан в коллизии
};
