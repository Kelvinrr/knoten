/**
 * PROJ wrapper for WASM that works without database lookups
 * Uses PROJ C API directly to parse strings and perform transformations
 */

#ifndef MINISET_WASM_PROJ_WRAPPER_HPP
#define MINISET_WASM_PROJ_WRAPPER_HPP

#include <string>
#include <memory>
#include <proj.h>

namespace miniset {
namespace wasm {

/**
 * Ellipsoid parameters extracted from projection
 */
struct EllipsoidInfo {
    double semi_major_axis;
    double semi_minor_axis;
    double inverse_flattening;
    bool is_sphere;
};

/**
 * Coordinate reference system wrapper using PROJ C API
 * Parses projection definitions from strings without database
 */
class ProjectionCRS {
public:
    /**
     * Create CRS from WKT, PROJ, or other string format
     * @param definition Projection definition string
     */
    explicit ProjectionCRS(const std::string& definition);
    ~ProjectionCRS();

    // Disable copy, enable move
    ProjectionCRS(const ProjectionCRS&) = delete;
    ProjectionCRS& operator=(const ProjectionCRS&) = delete;
    ProjectionCRS(ProjectionCRS&& other) noexcept;
    ProjectionCRS& operator=(ProjectionCRS&& other) noexcept;

    /**
     * Check if CRS was created successfully
     */
    bool isValid() const { return pj_ != nullptr; }

    /**
     * Get ellipsoid parameters
     */
    EllipsoidInfo getEllipsoid() const;

    /**
     * Export to WKT string
     */
    std::string toWKT() const;

    /**
     * Export to PROJ string
     */
    std::string toPROJ() const;

    /**
     * Get the underlying PJ object (for transformations)
     */
    PJ* getPJ() const { return pj_; }

private:
    PJ_CONTEXT* ctx_;
    PJ* pj_;
};

/**
 * Coordinate transformation between two CRS
 */
class CoordinateTransform {
public:
    /**
     * Create transformation from source to target CRS
     */
    CoordinateTransform(const ProjectionCRS& source, const ProjectionCRS& target);
    ~CoordinateTransform();

    // Disable copy, enable move
    CoordinateTransform(const CoordinateTransform&) = delete;
    CoordinateTransform& operator=(const CoordinateTransform&) = delete;
    CoordinateTransform(CoordinateTransform&& other) noexcept;
    CoordinateTransform& operator=(CoordinateTransform&& other) noexcept;

    /**
     * Check if transformation was created successfully
     */
    bool isValid() const { return transform_ != nullptr; }

    /**
     * Transform a single coordinate
     * @param x Longitude or easting (modified in place)
     * @param y Latitude or northing (modified in place)
     * @param z Height (optional, modified in place)
     * @return true on success
     */
    bool transform(double& x, double& y, double z = 0.0) const;

    /**
     * Transform multiple coordinates
     * @param x Array of longitudes or eastings (modified in place)
     * @param y Array of latitudes or northings (modified in place)
     * @param z Array of heights (optional, modified in place)
     * @param n Number of coordinates
     * @return Number of successfully transformed points
     */
    int transformArray(double* x, double* y, double* z, size_t n) const;

private:
    PJ_CONTEXT* ctx_;
    PJ* transform_;
};

/**
 * Helper function to extract ellipsoid from WKT or PROJ string
 * without creating full CRS object
 */
EllipsoidInfo extractEllipsoidFromString(const std::string& proj_string);

} // namespace wasm
} // namespace miniset

#endif // MINISET_WASM_PROJ_WRAPPER_HPP
