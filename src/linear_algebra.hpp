struct Vec2 {
  // initialized later
  static Vec2 const ZERO;

  double x = 0;
  double y = 0;

  // get the norm / magnitude of a vector
  constexpr double norm() const;
  // copy a vector to a new, normalized vector
  constexpr Vec2 normalized() const;

  // ops on one vector
  friend constexpr Vec2 operator-(Vec2 const& a);

  // ops between two vectors
  friend constexpr Vec2& operator+=(Vec2& a, Vec2 const& b);
  friend constexpr Vec2 operator+(Vec2 const& a, Vec2 const& b);
  friend constexpr Vec2& operator-=(Vec2& a, Vec2 const& b);
  friend constexpr Vec2 operator-(Vec2 const& a, Vec2 const& b);
  // dot product
  friend constexpr double operator*(Vec2 const& a, Vec2 const& b);

  // ops on a vector and a number
  friend constexpr Vec2& operator*=(Vec2& a, double const& n);
  friend constexpr Vec2 operator*(Vec2 const& a, double const& n);
  friend constexpr Vec2& operator/=(Vec2& a, double const& n);
  friend constexpr Vec2 operator/(Vec2 const& a, double const& n);
};

struct Vec3 {
  // initialized later
  static Vec3 const ZERO;

  double x = 0;
  double y = 0;
  double z = 0;

  // get the norm / magnitude of a vector
  constexpr double norm() const;
  // copy a vector to a new, normalized vector
  constexpr Vec3 normalized() const;

  // ops on one vector
  friend constexpr Vec3 operator-(Vec3 const& a);

  // ops between two vectors
  friend constexpr Vec3& operator+=(Vec3& a, Vec3 const& b);
  friend constexpr Vec3 operator+(Vec3 const& a, Vec3 const& b);
  friend constexpr Vec3& operator-=(Vec3& a, Vec3 const& b);
  friend constexpr Vec3 operator-(Vec3 const& a, Vec3 const& b);
  // dot product
  friend constexpr double operator*(Vec3 const& a, Vec3 const& b);

  // ops on a vector and a number
  friend constexpr Vec3& operator*=(Vec3& a, double const& n);
  friend constexpr Vec3 operator*(Vec3 const& a, double const& n);
  friend constexpr Vec3& operator/=(Vec3& a, double const& n);
  friend constexpr Vec3 operator/(Vec3 const& a, double const& n);

  // cross product!
  friend constexpr Vec3 cross(Vec3 const& a, Vec3 const& b);
};