#pragma once

class Projectile
{
public:
    Projectile(int line, double pos_x, double speed, int dirSign);

    void update(double dt);
    bool offScreen() const;

    int line() const { return line_; }
    double pos_x() const { return pos_x_; }
    double pos_y() const { return pos_y_; }
    double width() const { return width_; }
    double height() const { return height_; }
    bool counted() const { return counted_; }
    void markCounted() { counted_ = true; }

private:
    int line_;
    double pos_x_, pos_y_, width_, height_;
    double speed_;
    int dirSign_;   // +1 → движется вправо, -1 → влево
    bool counted_;   // уже обработан в коллизии
};
