#pragma once

enum class ProjColor { Red, Green, Blue };

class Projectile {
public:
    Projectile(int line, double x, double speed, int dirSign, ProjColor color);

    void update(double dt);
    bool offScreen() const;

    int line() const { return line_; }
    double pos_x() const { return x_; }
    double pos_y() const { return y_; }
    double width() const { return w_; }
    double height() const { return h_; }
    int dirSign() const { return dirSign_; }
    ProjColor color() const { return color_; }

    bool counted() const { return counted_; }
    void markCounted()   { counted_ = true; }

    bool blocked() const { return blocked_; }
    void markBlocked()   { blocked_ = true; counted_ = true; }

private:
    int line_;
    double x_, y_, w_, h_;
    double speed_;
    int dirSign_;
    ProjColor color_;
    bool counted_;
    bool blocked_;
};
