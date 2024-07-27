#ifndef _group_h
#define _group_h
#include <vector>
#include "rays.h"
#include "shape.h"

namespace ray_lib
{
class Group : public Shape
{
public:
  Group() : Group(Matrix::Identity) {}
  explicit Group(const Matrix &m) : Shape(m) {}
  std::vector<Intersection> intersects(const Ray &r) const override;
  std::vector<Intersection> intersects(const Ray &r, const double tmin, const double tmax) const override;
  bool intersects(const Ray &r, const double tmin, const double tmax, Intersection *rec) const override;
  const Vector local_normal_at(const Point &position, const Intersection &i) const override;
  bool isEmpty() const;
  const Group &add_child(Shape *s);
  bool includes(const Shape *s) const;
  Shape const  *at(int index);
  const bool getBounds(Bounds *bounds)const override;
  bool bounding_box(aabb *output_box) const override;
  void addObjects(hittable_list *list) const override;
private:
  std::vector<Shape const *> _children;
  Bounds _bounds;
  mutable aabb _box;
  bool isDirty();
  mutable bool _dirty;
};
} // namespace ray_lib

#endif //_group_h
