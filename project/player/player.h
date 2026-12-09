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

class Player
{
public:
    Player();
    void reset();

    void turnLeft();
    void turnRight();
    void jump();
    void sit();

    void setForm(FormColor form); // постоянное переключение цвета формы

    void update(double dt);       // таймер только для прыжка и приседа

    double posX() const { return posX_; }
    double posY() const { return posY_; }
    double width()  const { return width_; }
    double height() const { return height_; }

    Posture posture() const { return posture_; }
    FormColor form() const { return form_; }
    Direction direction() const { return direction_; }
    bool isJumping() const { return posture_ == Posture::Jump; }
    bool isSitting() const { return posture_ == Posture::Sit; }

private:
    double posX_, posY_, width_, height_;
    Posture posture_;
    Direction direction_;
    double postureTimer_;
    FormColor form_;

    void recomputeY();
};