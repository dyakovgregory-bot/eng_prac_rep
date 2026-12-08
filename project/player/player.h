#pragma once

enum class Posture { Stand, Jump, Sit };
enum class Direction { Left, Right };

class Player
{
public:
    Player();
    void reset();

    void turnLeft();
    void turnRight();
    void moveUp();
    void moveDown();
    void jump();
    void sit();
    void returnToStand(double dt); // update

    double pos_x() const { return pos_x_; }
    double pos_y() const { return pos_y_; }
    double width()  const { return width_; }
    double height() const { return height_; }

    int line() const { return line_; }   // 0 = bottom, 1 = middle, 2 = top
    Posture stance() const { return posture_; }
    Direction direction() const { return direction_; }
    bool isJumping() const { return posture_ == Posture::Jump; }
    bool isSitting() const { return posture_ == Posture::Sit; }

private:
    double pos_x_, pos_y_, width_, height_;
    int line_;
    Posture posture_;
    Direction direction_;
    double postureTimer_;

    void recomputeY();
};