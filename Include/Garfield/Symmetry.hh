#ifndef G_SYMMETRIES_H
#define G_SYMMETRIES_H
#include <cstddef>
#include <cstdint>
#if !defined(__NVCC__)
#if !defined(__device__)
#define __GARFIELD_DEFINED_DEVICE__
#define __device__
#define __host__
#endif
#endif

namespace Garfield {

class Symmetry {
 public:
  enum class Type : std::uint16_t {
    None = 0,
    /// Simple periodicity in x, y, z.
    X = 1 << 0,
    Y = 1 << 1,
    Z = 1 << 2,
    Periodic = (1 << 0) + (1 << 1) + (1 << 2),
    /// Mirror periodicity in x, y, z.
    MirrorX = 1 << 3,
    MirrorY = 1 << 4,
    MirrorZ = 1 << 5,
    Mirror = (1 << 3) + (1 << 4) + (1 << 5),
    /// Axial periodicity in x, y, z.
    AxialX = 1 << 6,
    AxialY = 1 << 7,
    AxialZ = 1 << 8,
    Axial = (1 << 6) + (1 << 7) + (1 << 8),
    /// Rotation symmetry around x-axis, y-axis, z-axis.
    RotationX = 1 << 9,
    RotationY = 1 << 10,
    RotationZ = 1 << 11,
    Rotation = (1 << 9) + (1 << 10) + (1 << 11),
    /// Triangle symmetric in the xy, xz, and yz plane.
    TriangleXY = 1 << 12,
    TriangleXZ = 1 << 13,
    TriangleYZ = 1 << 14,
    Triangle = (1 << 12) + (1 << 13) + (1 << 14),
  };
  __device__ __host__ void Activate(Type sym) {
    m_symmetries = static_cast<Type>(static_cast<std::uint64_t>(m_symmetries) |
                                     static_cast<std::uint64_t>(sym));
  }
  __device__ __host__ void Deactivate(Type sym) {
    m_symmetries = static_cast<Type>(static_cast<std::uint64_t>(m_symmetries) &
                                     ~static_cast<std::uint64_t>(sym));
  }
  __device__ __host__ void Set(Type sym, bool on = true) {
    if (on)
      Activate(sym);
    else
      Deactivate(sym);
  }
  __device__ __host__ void Reset() { m_symmetries = Type::None; }
  __device__ __host__ bool Has(Type sym) const {
    return static_cast<bool>(static_cast<std::uint64_t>(m_symmetries) &
                             static_cast<std::uint64_t>(sym));
  }
  __device__ __host__ std::size_t NumberOf(Type sym) const {
    return static_cast<std::size_t>(static_cast<std::uint64_t>(m_symmetries) &
                                    static_cast<std::uint64_t>(sym));
  }

 private:
  Type m_symmetries{Type::None};
};

}  // namespace Garfield

#if defined(__GARFIELD_DEFINED_DEVICE__)
#undef __device__
#undef __host__
#undef __GARFIELD_DEFINED_DEVICE__
#endif

#endif