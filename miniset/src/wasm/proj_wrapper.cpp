/**
 * PROJ wrapper implementation for WASM
 */

#include "wasm/proj_wrapper.hpp"
#include <cstring>
#include <stdexcept>
#include <regex>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace miniset {
namespace wasm {

// ProjectionCRS implementation

ProjectionCRS::ProjectionCRS(const std::string& definition)
    : ctx_(nullptr), pj_(nullptr) {

    // Create PROJ context without database search paths
    // This forces PROJ to parse definitions directly from strings
    ctx_ = proj_context_create();
    if (!ctx_) {
        throw std::runtime_error("Failed to create PROJ context");
    }

    // Disable network and database lookups
    proj_context_set_enable_network(ctx_, 0);

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[PROJ] Creating CRS from: ' + UTF8ToString($0)); }, definition.c_str());
#endif

    // Create CRS from string (WKT, PROJ, or other format)
    // proj_create will parse the string directly without database
    pj_ = proj_create(ctx_, definition.c_str());

    if (!pj_) {
#ifdef __EMSCRIPTEN__
        int err = proj_context_errno(ctx_);
        EM_ASM({ console.error('[PROJ] Failed to create CRS, errno=' + $0); }, err);
#endif
        proj_context_destroy(ctx_);
        ctx_ = nullptr;
        throw std::runtime_error("Failed to parse projection definition: " + definition);
    }

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[PROJ] CRS created successfully'); });
#endif
}

ProjectionCRS::~ProjectionCRS() {
    if (pj_) {
        proj_destroy(pj_);
    }
    if (ctx_) {
        proj_context_destroy(ctx_);
    }
}

ProjectionCRS::ProjectionCRS(ProjectionCRS&& other) noexcept
    : ctx_(other.ctx_), pj_(other.pj_) {
    other.ctx_ = nullptr;
    other.pj_ = nullptr;
}

ProjectionCRS& ProjectionCRS::operator=(ProjectionCRS&& other) noexcept {
    if (this != &other) {
        if (pj_) proj_destroy(pj_);
        if (ctx_) proj_context_destroy(ctx_);

        ctx_ = other.ctx_;
        pj_ = other.pj_;
        other.ctx_ = nullptr;
        other.pj_ = nullptr;
    }
    return *this;
}

EllipsoidInfo ProjectionCRS::getEllipsoid() const {
    EllipsoidInfo info = {6378137.0, 6356752.314245, 298.257223563, false};

    if (!pj_) return info;

    // Get ellipsoid from CRS
    double semi_major, semi_minor, inv_flattening;
    int is_semi_minor_computed;

    if (proj_ellipsoid_get_parameters(ctx_, pj_,
                                      &semi_major,
                                      &semi_minor,
                                      &is_semi_minor_computed,
                                      &inv_flattening)) {
        info.semi_major_axis = semi_major;
        info.semi_minor_axis = semi_minor;
        info.inverse_flattening = inv_flattening;
        info.is_sphere = (inv_flattening == 0.0);

#ifdef __EMSCRIPTEN__
        EM_ASM({ console.log('[PROJ] Ellipsoid: a=' + $0 + ', b=' + $1 + ', rf=' + $2); },
               semi_major, semi_minor, inv_flattening);
#endif
    }

    return info;
}

std::string ProjectionCRS::toWKT() const {
    if (!pj_) return "";

    const char* wkt = proj_as_wkt(ctx_, pj_, PJ_WKT2_2019, nullptr);
    if (!wkt) return "";

    std::string result(wkt);
    return result;
}

std::string ProjectionCRS::toPROJ() const {
    if (!pj_) return "";

    const char* proj_str = proj_as_proj_string(ctx_, pj_, PJ_PROJ_5, nullptr);
    if (!proj_str) return "";

    std::string result(proj_str);
    return result;
}

// CoordinateTransform implementation

CoordinateTransform::CoordinateTransform(const ProjectionCRS& source, const ProjectionCRS& target)
    : ctx_(nullptr), transform_(nullptr) {

    if (!source.isValid() || !target.isValid()) {
        throw std::runtime_error("Invalid source or target CRS");
    }

    // Create context
    ctx_ = proj_context_create();
    if (!ctx_) {
        throw std::runtime_error("Failed to create PROJ context");
    }

    // Disable network and database lookups
    proj_context_set_enable_network(ctx_, 0);

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[PROJ] Creating coordinate transformation'); });
#endif

    // Create transformation
    transform_ = proj_create_crs_to_crs_from_pj(ctx_,
                                                 source.getPJ(),
                                                 target.getPJ(),
                                                 nullptr,  // area of use
                                                 nullptr); // options

    if (!transform_) {
#ifdef __EMSCRIPTEN__
        int err = proj_context_errno(ctx_);
        EM_ASM({ console.error('[PROJ] Failed to create transformation, errno=' + $0); }, err);
#endif
        proj_context_destroy(ctx_);
        ctx_ = nullptr;
        throw std::runtime_error("Failed to create coordinate transformation");
    }

    // Normalize for geodetic coordinates (important for lat/lon)
    PJ* normalized = proj_normalize_for_visualization(ctx_, transform_);
    if (normalized) {
        proj_destroy(transform_);
        transform_ = normalized;
    }

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[PROJ] Transformation created successfully'); });
#endif
}

CoordinateTransform::~CoordinateTransform() {
    if (transform_) {
        proj_destroy(transform_);
    }
    if (ctx_) {
        proj_context_destroy(ctx_);
    }
}

CoordinateTransform::CoordinateTransform(CoordinateTransform&& other) noexcept
    : ctx_(other.ctx_), transform_(other.transform_) {
    other.ctx_ = nullptr;
    other.transform_ = nullptr;
}

CoordinateTransform& CoordinateTransform::operator=(CoordinateTransform&& other) noexcept {
    if (this != &other) {
        if (transform_) proj_destroy(transform_);
        if (ctx_) proj_context_destroy(ctx_);

        ctx_ = other.ctx_;
        transform_ = other.transform_;
        other.ctx_ = nullptr;
        other.transform_ = nullptr;
    }
    return *this;
}

bool CoordinateTransform::transform(double& x, double& y, double z) const {
    if (!transform_) return false;

    PJ_COORD input, output;
    input = proj_coord(x, y, z, 0);

    output = proj_trans(transform_, PJ_FWD, input);

    // Check for errors
    if (output.v[0] == HUGE_VAL || output.v[1] == HUGE_VAL) {
        return false;
    }

    x = output.v[0];
    y = output.v[1];

    return true;
}

int CoordinateTransform::transformArray(double* x, double* y, double* z, size_t n) const {
    if (!transform_ || !x || !y) return 0;

    int success_count = 0;

    for (size_t i = 0; i < n; ++i) {
        double z_val = z ? z[i] : 0.0;
        if (transform(x[i], y[i], z_val)) {
            if (z) z[i] = z_val;
            ++success_count;
        }
    }

    return success_count;
}

// Helper function implementation

EllipsoidInfo extractEllipsoidFromString(const std::string& proj_string) {
    // Default WGS84
    EllipsoidInfo info = {6378137.0, 6356752.314245, 298.257223563, false};

#ifdef __EMSCRIPTEN__
    // In WASM, parse WKT using simple regex to avoid PROJ database access
    // PROJ's proj_create() triggers SQLite access which causes C++ exceptions in WASM
    EM_ASM({ console.log('[PROJ] Parsing WKT with regex (avoiding database access)'); });

    // Look for ELLIPSOID["name",semi_major,inv_flattening] pattern in WKT
    std::regex ellipsoid_pattern(R"(ELLIPSOID\["[^"]+",(\d+(?:\.\d+)?),(\d+(?:\.\d+)?))");
    std::smatch match;

    if (std::regex_search(proj_string, match, ellipsoid_pattern)) {
        double semi_major = std::stod(match[1].str());
        double inv_flattening = std::stod(match[2].str());

        double semi_minor;
        if (inv_flattening == 0.0) {
            // Sphere
            semi_minor = semi_major;
        } else {
            // Ellipsoid: b = a * (1 - 1/f)
            semi_minor = semi_major * (1.0 - 1.0/inv_flattening);
        }

        EM_ASM({
            console.log('[PROJ] Parsed ellipsoid from WKT: semi_major=' + $0 + ', semi_minor=' + $1);
        }, semi_major, semi_minor);

        info.semi_major_axis = semi_major;
        info.semi_minor_axis = semi_minor;
        info.inverse_flattening = inv_flattening;
        info.is_sphere = (inv_flattening == 0.0);

        return info;
    } else {
        EM_ASM({ console.warn('[PROJ] Could not parse ELLIPSOID from WKT, using WGS84'); });
        return info;
    }
#else
    // Native builds: use full PROJ library
    try {
        ProjectionCRS crs(proj_string);
        return crs.getEllipsoid();
    } catch (const std::exception& e) {
        return info; // Return default WGS84
    }
#endif
}

} // namespace wasm
} // namespace miniset
