#pragma once

enum class Stance    { Stand, Jump, Duck };
enum class Direction { Left, Right };

class Player {
public:
    Player();
    void reset();

    void turnLeft();
    void turnRight();
    void moveUp();     // на линию выше
    void moveDown();   // на линию ниже
    void jump();       // только с нижней линии
    void duck();       // только с верхней линии
    void update(double dt); // авто-возврат в Stand

    double x() const { return x_; }
    double y() const { return y_; }
    double width()  const { return w_; }
    double height() const { return h_; }

    int       line()      const { return line_; }   // 0=низ, 1=середина, 2=верх
    Stance    stance()    const { return stance_; }
    Direction direction() const { return dir_; }
    bool      isJumping() const { return stance_ == Stance::Jump; }
    bool      isDucking() const { return stance_ == Stance::Duck; }

private:
    double x_, y_, w_, h_;
    int line_;
    Stance stance_;
    Direction dir_;
    double stanceTimer_;

    void recomputeY();
};