#ifndef G_COMPONENT_CHARGED_RING_H
#define G_COMPONENT_CHARGED_RING_H

#include <TF1.h>

#include <array>
#include <cstddef>
#include <vector>

#include "Component.hh"
#include "FundamentalConstants.hh"

namespace Garfield {

class Medium;

/// Component for calculating the field of a system of charged r,z rings.
class ComponentChargedRing : public Component {
 public:
  /// Constructor
  ComponentChargedRing();
  /// Destructor
  ~ComponentChargedRing() = default;
  /// Set the medium in the active area.
  void SetMedium(Medium* medium);

  /// Set the limits of the active area explicitly
  /// (instead of using a Geometry object).
  void SetArea(const double xmin, const double ymin, const double zmin,
               const double xmax, const double ymax, const double zmax);
  /// Remove the explicit limits of the active area.
  void UnsetArea();

  Medium* GetMedium(const double x, const double y, const double z) override;
  void ElectricField(const double x, const double y, const double z, double& ex,
                     double& ey, double& ez, Medium*& m, int& status) override;
  void ElectricField(const double x, const double y, const double z, double& ex,
                     double& ey, double& ez, double& v, Medium*& m,
                     int& status) override;

  using Component::ElectricField;
  bool GetVoltageRange(double& vmin, double& vmax) override;

  bool GetBoundingBox(double& xmin, double& ymin, double& zmin, double& xmax,
                      double& ymax, double& zmax) override;

  /// Add a ring of charge N*e at x,y,z
  bool AddChargedRing(const double x, const double y, const double z,
                      const double N);

  /// function to set the tolerance below which two rings are considered the
  /// same.
  void SetSpacingTolerance(const double spacing_tolerance) {
    m_dSpacingTolerance = spacing_tolerance;
  }

  /// function to set the tolerance below which divergences are caught
  void SetSelfFieldTolerance(const double self_field_tolerance) {
    m_dSelfFieldTolerance = self_field_tolerance;
  }

  struct Ring {
    double z{0.};
    double r{0.};
    double charge{0.};
    bool mirror{false};
    Ring(double z_, double r_, double charge_, bool mirror_) {
      z = z_;
      r = r_;
      // This is charge / (2Pi * 4PiEpsilon0) which allows for more
      // efficient field calculation
      charge = charge_;
      mirror = mirror_;
    }
  };

  /// Set the axis of symmetry
  void UpdateCentre(double x, double y) {
    m_centre = {x, y};
    m_bCentreSet = true;
  }

  void EnableDebugging() { m_bDebug = true; }

  void ClearActiveRings() { m_vRings.clear(); }

  std::size_t GetNumberOfRings() const { return m_vRings.size(); }

  const std::vector<Ring>& GetRings() const { return m_vRings; }

  /**  Set parallel plate boundary conditions
   * \param ymin Set bottom plane at height ymin
   * \param ymax Set top plane at height ymax
   * \param nMirror Use n-order correction to free space solution. Number of
   * mirror charges is 4*n+1.
   * \param corrFactor Evaluate correction factor in the evaluation of the
   * electric field
   */
  void EnableParallelPlate(const double d, unsigned const int nMirror,
                           const bool corrFactor = false);

  void SetSpacingToleranceFunction(double (*f)(double y));

  void CheckForNearbyRings(const bool verbose = true) {
    m_checkedNearbyRings = verbose;
  };

 private:
  /// Active area.
  std::array<double, 3> m_xmin = {{0., 0., 0.}};
  std::array<double, 3> m_xmax = {{0., 0., 0.}};
  /// Did we specify the active area explicitly?
  bool m_hasArea{false};
  /// Medium in the active area.
  Medium* m_medium{nullptr};

  /// In case of mirror rings for parallel plate
  bool m_mirrRings{false};
  double m_d{0.};
  unsigned int m_nMirror{0};
  bool m_corrFactor{false};

  /// Error of integration bound for correction factors
  double m_kmax{50.};
  double m_error{1.e-2};
  double m_precision{1.e-12};

  /// integrands of correction factors
  TF1* m_integrandY;
  TF1* m_integrandR;

  /// Enable openMP
  bool m_useParallel = false;
  std::size_t m_nRings{0};

  /// Power-series coef.
  static constexpr size_t m_kTaylorOrder = 11;
  static constexpr double m_kEllipticKCoeffs[m_kTaylorOrder] = {
      1.0,
      0.25,
      9.0 / 64.0,
      25.0 / 256.0,
      1225.0 / 16384.0,
      3969.0 / 65536.0,
      53361.0 / 1048576.0,
      184041.0 / 4194304.0,
      41409225.0 / 1073741824.0,
      147744025.0 / 4294967296.0,
      2133423721.0 / 68719476736.0};
  static constexpr double m_kEllipticECoeffs[m_kTaylorOrder] = {
      1.0,
      -0.25,
      -3.0 / 64.0,
      -5.0 / 256.0,
      -175.0 / 16384.0,
      -441.0 / 65536.0,
      -4851.0 / 1048576.0,
      -14157.0 / 4194304.0,
      -2760615.0 / 1073741824.0,
      -8690825.0 / 4294967296.0,
      -112285459.0 / 68719476736.0};

  /// Normalaized elementary charge
  double m_q0 = ElementaryCharge / (TwoPi * FourPiEpsilon0);

  bool m_checkedNearbyRings{true};

  void Reset() override;
  void UpdatePeriodicity() override;

  /// Gets elliptic integrals via list
  void GetEllipticIntegrals(double x, double& K, double& E) const;
  void GetEllipticIntegralsTaylor(double x, double& K, double& E) const;
  void evalPoly2(double x, double& r1, double& r2) const;

  bool InArea(const double x, const double y, const double z) {
    if (x < m_xmin[0] || x > m_xmax[0] || y < m_xmin[1] || y > m_xmax[1] ||
        z < m_xmin[2] || z > m_xmax[2]) {
      return false;
    }
    return true;
  }

  enum class Elliptic : std::size_t { X, K, E };
  static const constexpr std::size_t elliptic_size{29981};
  static const std::array<std::array<double, 3>, elliptic_size> m_elliptic;

  bool m_bDebug{false};

  /// centre of cylindrical symmetry (x,y)
  std::array<double, 2> m_centre = {0., 0.};

  std::vector<Ring> m_vRings;

  double m_dSelfFieldTolerance{0.00001};  // this is a decent value with
                                          // minimal 'strangeness' in the field
  double m_dSpacingTolerance{2.1 * m_dSelfFieldTolerance};
  /// User function returning spacing tolarance
  double (*m_fdSpacingTolerance)(double y) = nullptr;

  bool m_bCentreSet{false};

  static void GetCoulombBallField(const Ring& ring, const double r,
                                  const double z, double& eFieldZ,
                                  double& eFieldR);
  void GetChargedRingField(const Ring& ring, double r, double z,
                           double& eFieldZ, double& eFieldR) const;
  // Merges, inserts and deletes rings
  void CheckNearbyRings(const Ring& ring);

  void EvaluateCorrFactor(const ComponentChargedRing::Ring& ring, double r,
                          double z, double& eFieldZ, double& eFieldR) const;
  // Get integration bounds
  void GetkBound(const ComponentChargedRing::Ring& ring, double r, double z,
                 double& kYMax, double& kRMax) const;

  void SetRIntegrand(const double kMax = 50.);
  void SetYIntegrand(const double kMax = 50.);
  void RenormalizeCharge(const double epsr) { m_q0 /= epsr; };
};
}  // namespace Garfield
#endif
