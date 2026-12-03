#pragma once
#include "utils/vec2.hpp"

#define PLAYER_DEFAULT_SPEED 10.0f
#define PLAYER_TURN_SPEED 0.2f
#define PLAYER_DEFAULT_FOV 110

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