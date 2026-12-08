#pragma once

class Projectile {
public:
    Projectile(int line, double x, double speed, int dirSign);

    void update(double dt);
    bool offScreen() const;

    int line() const { return line_; }
    double x() const { return x_; }
    double y() const { return y_; }
    double width() const { return w_; }
    double height() const { return h_; }
    bool counted() const { return counted_; }
    void markCounted() { counted_ = true; }

private:
    int line_;
    double x_, y_, w_, h_;
    double speed_;
    int dirSign_;   // +1 → движется вправо, -1 → влево
    bool counted_;   // уже обработан в коллизии
};
