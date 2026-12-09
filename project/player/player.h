#pragma once

enum class Direction { Left, Right };

enum class Posture {
    Stand,
    Jump,
    Sit
};

enum class FormColor {
    Red,
    Green,
    Blue
};

class Player {
public:
    Player();
    void reset();

    void turnLeft();
    void turnRight();
    void jump();
    void sit();
    void setForm(FormColor form); // постоянное переключение цвета формы

    void update(double dt);       // таймер только для прыжка и приседа

    double pos_x() const { return pos_x_; }
    double pos_y() const { return pos_y_; }
    double width() const { return width_; }
    double height() const { return height_; }
    Direction direction() const { return direction_; }
    Posture posture() const { return posture_; }
    FormColor form() const { return form_; }

    bool isJumping() const { return posture_ == Posture::Jump; }
    bool isSitting() const { return posture_ == Posture::Sit; }

private:
    double pos_x_, pos_y_, width_, height_;
    Direction direction_;
    Posture posture_;
    FormColor form_;
    double postureTimer_;

    void recomputeY();
};
