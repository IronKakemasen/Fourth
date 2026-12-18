#pragma once

struct Vector2
{
	float x{};
	float y{};

	Vector2(std::array<float, 2> entries_) : x(entries_[0]), y(entries_[1]) {}
	Vector2(float x_, float y_) : x(x_), y(y_) {}
	Vector2() {};
	float GetMagnitude()const;
	Vector2 GetNormalized()const;
	float LengthSq()const;
	float GetCos(Vector2 other_)const;
	float GetDot(Vector2 other_)const;

	Vector2 operator*(float scalar_)const;
};


Vector2 operator+(Vector2 const& lVec_, Vector2 const& rVec_);
Vector2 operator-(Vector2  const& lVec_, Vector2  const& rVec_);
