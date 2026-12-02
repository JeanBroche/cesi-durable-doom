#pragma once
#include "utils/vec2.hpp"

#define PLAYER_DEFAULT_SPEED 10.0f
#define PLAYER_TURN_SPEED 0.2f

class Player {
public:
  Player();

  void update();

  Vec2 position() const;
  float angle() const;
  float speed() const;

  void moveForward();
  void moveBackward();
  void moveLeft();
  void moveRight();
  void turnLeft();
  void turnRight();

  void setPosition(const Vec2 &position);
  void setAngle(float angle);
  void setSpeed(float speed);

private:
  Vec2 position_;
  float angle_;
  float speed_;
};