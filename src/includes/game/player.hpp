#pragma once
#include "utils/vec2.hpp"

class Player {
public:
  Player();

  void update();

  Vec2 position() const;
  float angle() const;
  float speed() const;
  int fov() const;

  void moveForward();
  void moveBackward();
  void moveLeft();
  void moveRight();
  void turnLeft();
  void turnRight();

  void setPosition(const Vec2 &position);
  void setAngle(float angle);
  void setSpeed(float speed);
  void setFov(int fov);

private:
  Vec2 position_;
  float angle_;
  float speed_;
  int fov_;
};