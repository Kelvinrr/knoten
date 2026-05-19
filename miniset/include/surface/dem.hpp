#ifndef MINISET_SURFACE_DEM_HPP
#define MINISET_SURFACE_DEM_HPP

#include "surface/ellipsoid.hpp"
#include <string>

// Forward declarations to avoid including GDAL headers
// (which trigger PROJ initialization that crashes in WASM during Embind processing)
#ifdef MINISET_HAS_GDAL
class GDALDataset;  // Forward declaration
#endif

namespace surface {

// DEM type
enum class DEMType {
    HEIGHT,  // Values are heights above ellipsoid
    RADIUS   // Values are radii from center
};

// Base ellipsoid DEM (no raster data)
class EllipsoidDEM {
public:
    EllipsoidDEM(double semi_major, double semi_minor = 0.0);
    virtual ~EllipsoidDEM() = default;

    // Get height above ellipsoid (always 0 for pure ellipsoid)
    virtual double getHeight(double lat_rad, double lon_rad) const;

    // Get radius from center
    virtual double getRadius(double lat_rad, double lon_rad) const;

    double getSemiMajorA() const { return a_; }
    double getSemiMajorB() const { return b_; }
    double getSemiMinorC() const { return c_; }

protected:
    double a_, b_, c_;  // Ellipsoid radii
};

#ifdef MINISET_HAS_GDAL
// GDAL-backed DEM
class GdalDEM : public EllipsoidDEM {
public:
    GdalDEM(const std::string& dem_file, DEMType dem_type = DEMType::HEIGHT);

    // Constructor that accepts explicit ellipsoid parameters (for WASM + proj4js workflow)
    GdalDEM(const std::string& dem_file, DEMType dem_type, double semi_major, double semi_minor);

    ~GdalDEM();

    // Set spatial reference from PROJ string (for WASM C API workaround)
    // Extracts ellipsoid parameters from the spatial reference
    void setProj(const std::string& proj_string);

    // Set ellipsoid parameters directly (for WASM + proj4js workflow)
    void setEllipsoid(double semi_major, double semi_minor);

    // Disable copy (GDAL dataset is not copyable)
    GdalDEM(const GdalDEM&) = delete;
    GdalDEM& operator=(const GdalDEM&) = delete;

    // Get height above ellipsoid
    double getHeight(double lat_rad, double lon_rad) const override;

    // Get radius from center
    double getRadius(double lat_rad, double lon_rad) const override;

    // Get raw raster value
    double getRasterValue(double lat_rad, double lon_rad) const;

private:
    GDALDataset* dataset_;
    DEMType dem_type_;
    double no_data_value_;
    double geotransform_[6];

    void latLonToPixel(double lat_rad, double lon_rad, int& pixel_x, int& pixel_y) const;

    // Helper methods to extract ellipsoid parameters from GeoTIFF metadata
    static double extractSemiMajor(const std::string& dem_file);
    static double extractSemiMinor(const std::string& dem_file);
};
#endif

} // namespace surface

#endif // MINISET_SURFACE_DEM_HPP
