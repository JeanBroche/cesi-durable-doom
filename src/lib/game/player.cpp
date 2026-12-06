#include "game/player.hpp"
#include "constants.hpp"
#include <algorithm>
#include <math.h>

Player::Player() : position_(0.0f, 0.0f), angle_(0.0f), speed_(PLAYER_DEFAULT_SPEED), fov_(PLAYER_DEFAULT_FOV) {}

void Player::update() {
  // Update player state
}

Vec2 Player::position() const { return this->position_; }
float Player::angle() const { return this->angle_; }
float Player::speed() const { return this->speed_; }
int Player::fov() const { return this->fov_; }

void Player::moveForward() { this->position_ += Vec2::fromAngle(this->angle_) * this->speed_; }
void Player::moveBackward() { this->position_ -= Vec2::fromAngle(this->angle_) * this->speed_; }
void Player::moveLeft() {
  this->position_ += Vec2::fromAngle(this->angle_).rotated(-static_cast<float>(M_PI) / 2) * this->speed_;
}
void Player::moveRight() {
  this->position_ += Vec2::fromAngle(this->angle_).rotated(static_cast<float>(M_PI) / 2) * this->speed_;
}
void Player::turnLeft() { this->angle_ -= PLAYER_TURN_SPEED; }
void Player::turnRight() { this->angle_ += PLAYER_TURN_SPEED; }

void Player::setPosition(const Vec2 &position) { this->position_ = position; }
void Player::setAngle(float angle) { this->angle_ = angle; }
void Player::setSpeed(float speed) { this->speed_ = speed; }
void Player::setFov(int fov) { this->fov_ = std::clamp<int>(fov, 30, 150); }