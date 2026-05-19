/**
 * WebAssembly bindings for Miniset using Emscripten Embind
 *
 * This file provides JavaScript API matching the C++ API structure.
 */

#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <emscripten/emscripten.h>

// Include miniset headers from include directory
#include "csm/csm_interface.hpp"
#include "csm/campt.hpp"
#include "core/types.hpp"
#include "core/math.hpp"

// Include CSM API headers
#include <csm/RasterGM.h>
#include <csm/Isd.h>
#include <csm/Plugin.h>

#ifdef MINISET_HAS_GDAL
// Include DEM support
#include "surface/dem.hpp"
#include <gdal_priv.h>
#include <ogr_srs_api.h>
#include <cpl_conv.h>
// Include custom PROJ wrapper (works without database)
#include "wasm/proj_wrapper.hpp"
#endif

#ifdef MINISET_HAS_PROJ
// Include PROJ for spatial reference support
#include <proj.h>
#endif

#include <iostream>
#include <memory>
#include <string>
#include <stdexcept>
#include <cmath>
#include <fstream>

using namespace emscripten;

// Helper function to check if plugin is registered
namespace {
    void ensurePluginRegistered() {
        const ::csm::Plugin* plugin = ::csm::Plugin::findPlugin("UsgsAstroPluginCSM");
        if (!plugin) {
            std::cerr << "WARNING: UsgsAstroPluginCSM not found in plugin registry" << std::endl;
        } else {
            std::cerr << "✓ UsgsAstroPluginCSM found and registered" << std::endl;
        }
    }
}

// Convert CamptInfo struct to JavaScript object
val camptInfoToJS(const csm::CamptInfo& info) {
    val result = val::object();

    // Input
    result.set("sample", info.sample);
    result.set("line", info.line);
    result.set("height", info.height);

    // Ground point (ECEF, meters)
    val ground = val::object();
    ground.set("x", info.ground_point.x);
    ground.set("y", info.ground_point.y);
    ground.set("z", info.ground_point.z);
    result.set("groundPoint", ground);

    // Lat/Lon (convert radians to degrees)
    result.set("planetocentricLat", info.planetocentric_lat * 180.0 / M_PI);
    result.set("planetographicLat", info.planetographic_lat * 180.0 / M_PI);
    result.set("positiveEastLon", info.positive_east_lon * 180.0 / M_PI);
    result.set("localRadius", info.local_radius);

    // Sensor geometry
    val sensor = val::object();
    sensor.set("x", info.sensor_position.x);
    sensor.set("y", info.sensor_position.y);
    sensor.set("z", info.sensor_position.z);
    result.set("sensorPosition", sensor);

    val look = val::object();
    look.set("x", info.look_direction.x);
    look.set("y", info.look_direction.y);
    look.set("z", info.look_direction.z);
    result.set("lookDirection", look);

    result.set("sensorTime", info.sensor_time);

    // Photometric angles (already in degrees)
    result.set("phaseAngle", info.phase_angle);
    result.set("emissionAngle", info.emission_angle);
    result.set("incidenceAngle", info.incidence_angle);
    result.set("northAzimuth", info.north_azimuth);

    // Resolution (meters/pixel)
    result.set("sampleResolution", info.sample_resolution);
    result.set("lineResolution", info.line_resolution);
    result.set("pixelResolution", info.pixel_resolution);
    result.set("obliqueResolution", info.oblique_resolution);

    // Distances (meters)
    result.set("slantDistance", info.slant_distance);
    result.set("targetCenterDistance", info.target_center_distance);
    result.set("spacecraftAltitude", info.spacecraft_altitude);

    // Sub-spacecraft point
    result.set("subSpacecraftLat", info.sub_spacecraft_lat * 180.0 / M_PI);
    result.set("subSpacecraftLon", info.sub_spacecraft_lon * 180.0 / M_PI);
    result.set("offNadirAngle", info.off_nadir_angle);
    result.set("spacecraftAzimuth", info.spacecraft_azimuth);
    result.set("subSpacecraftGroundAzimuth", info.sub_spacecraft_ground_azimuth);

    // Sun information (if available)
    if (info.solar_distance > 0) {
        val sun = val::object();
        sun.set("x", info.sun_position.x);
        sun.set("y", info.sun_position.y);
        sun.set("z", info.sun_position.z);
        result.set("sunPosition", sun);

        result.set("subSolarLat", info.sub_solar_lat * 180.0 / M_PI);
        result.set("subSolarLon", info.sub_solar_lon * 180.0 / M_PI);
        result.set("solarDistance", info.solar_distance);
        result.set("subSolarAzimuth", info.sub_solar_azimuth);
        result.set("subSolarGroundAzimuth", info.sub_solar_ground_azimuth);
        result.set("solarLongitude", info.solar_longitude * 180.0 / M_PI);
        result.set("localSolarTime", info.local_solar_time);
    }

    // Celestial coordinates (convert radians to degrees)
    result.set("rightAscension", info.right_ascension * 180.0 / M_PI);
    result.set("declination", info.declination * 180.0 / M_PI);

    // Look direction in different frames
    if (info.look_j2000.x != 0 || info.look_j2000.y != 0 || info.look_j2000.z != 0) {
        val lookJ2000 = val::object();
        lookJ2000.set("x", info.look_j2000.x);
        lookJ2000.set("y", info.look_j2000.y);
        lookJ2000.set("z", info.look_j2000.z);
        result.set("lookDirectionJ2000", lookJ2000);

        val lookCamera = val::object();
        lookCamera.set("x", info.look_camera.x);
        lookCamera.set("y", info.look_camera.y);
        lookCamera.set("z", info.look_camera.z);
        result.set("lookDirectionCamera", lookCamera);
    }

    return result;
}

// JavaScript wrapper for createCsmFromISD
uintptr_t createCsmFromISD_JS(const std::string& isd_json) {
    ensurePluginRegistered();
    ::csm::RasterGM* model = csm::createCsmFromISD(isd_json);
    if (!model) {
        throw std::runtime_error("Failed to create CSM model from ISD");
    }
    return reinterpret_cast<uintptr_t>(model);
}

// JavaScript wrapper for createCsmFromStateString
uintptr_t createCsmFromStateString_JS(const std::string& state_string) {
    ensurePluginRegistered();
    ::csm::RasterGM* model = csm::createCsmFromStateString(state_string);
    if (!model) {
        throw std::runtime_error("Failed to create CSM model from state string");
    }
    return reinterpret_cast<uintptr_t>(model);
}

// JavaScript wrapper for campt
val campt_JS(uintptr_t model_ptr, double sample, double line, double a, double b, double c, double height) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    Ellipsoid3 ellipsoid(a, b, c);
    csm::CamptInfo info = csm::campt(model, sample, line, ellipsoid, height);
    return camptInfoToJS(info);
}

// JavaScript wrapper for getRadii
val getRadii_JS(uintptr_t model_ptr) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    auto radii = csm::getRadii(model);
    val result = val::object();
    result.set("a", radii.first);
    result.set("c", radii.second);
    return result;
}

// JavaScript wrapper for imageToGround
val imageToGround_JS(uintptr_t model_ptr, double line, double sample, double height) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    ::csm::ImageCoord imagePt(line, sample);
    ::csm::EcefCoord groundPt = model->imageToGround(imagePt, height);

    val result = val::object();
    result.set("x", groundPt.x);
    result.set("y", groundPt.y);
    result.set("z", groundPt.z);
    return result;
}

// JavaScript wrapper for groundToImage
val groundToImage_JS(uintptr_t model_ptr, double x, double y, double z) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    ::csm::EcefCoord groundPt(x, y, z);
    ::csm::ImageCoord imagePt = model->groundToImage(groundPt);

    val result = val::object();
    result.set("line", imagePt.line);
    result.set("sample", imagePt.samp);
    return result;
}

// JavaScript wrapper for getImageSize
val getImageSize_JS(uintptr_t model_ptr) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    ::csm::ImageVector size = model->getImageSize();

    val result = val::object();
    result.set("lines", size.line);
    result.set("samples", size.samp);
    return result;
}

// JavaScript wrapper for getModelName
std::string getModelName_JS(uintptr_t model_ptr) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    return model->getModelName();
}

// JavaScript wrapper for getImageIdentifier
std::string getImageIdentifier_JS(uintptr_t model_ptr) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    return model->getImageIdentifier();
}

// JavaScript wrapper for getSensorState
val getSensorState_JS(uintptr_t model_ptr, double line, double sample) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    csm::SensorState state = csm::getSensorState(model, line, sample);

    val result = val::object();

    val pos = val::object();
    pos.set("x", state.sensor_pos.x);
    pos.set("y", state.sensor_pos.y);
    pos.set("z", state.sensor_pos.z);
    result.set("position", pos);

    val look = val::object();
    look.set("x", state.look_vec.x);
    look.set("y", state.look_vec.y);
    look.set("z", state.look_vec.z);
    result.set("lookVector", look);

    result.set("time", state.sensor_time);

    return result;
}

// JavaScript wrapper for getModelState
std::string getModelState_JS(uintptr_t model_ptr) {
    if (!model_ptr) {
        throw std::runtime_error("Invalid model pointer");
    }
    ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
    return model->getModelState();
}

// JavaScript wrapper for deleteModel
void deleteModel_JS(uintptr_t model_ptr) {
    if (model_ptr) {
        ::csm::RasterGM* model = reinterpret_cast<::csm::RasterGM*>(model_ptr);
        delete model;
    }
}

// Module initialization function (called early, before embedded files are extracted)
EMSCRIPTEN_KEEPALIVE
extern "C" void miniset_module_init() {
    std::cerr << "=== Miniset WASM module initializing ===" << std::endl;

    // Create /tmp directory in virtual filesystem for ISD files
    EM_ASM({
        try {
            FS.mkdir('/tmp');
            console.log('Created /tmp directory in virtual filesystem');
        } catch (e) {
            console.log('/tmp directory already exists or error:', e.message);
        }
    });

    // Ensure plugin is registered
    ensurePluginRegistered();

    std::cerr << "=== Miniset WASM module initialization complete ===" << std::endl;
    std::cerr << "NOTE: GDAL/PROJ configuration will happen on first use (after embedded files load)" << std::endl;
}

// Configure GDAL/PROJ after embedded files are loaded (called lazily on first DEM creation)
static bool gdal_proj_configured = false;

EMSCRIPTEN_KEEPALIVE
extern "C" void configure_gdal_proj() {
    std::cerr << "[DEBUG 1] Entered configure_gdal_proj" << std::endl;

    if (gdal_proj_configured) {
        std::cerr << "[DEBUG 2] Already configured, returning" << std::endl;
        return;  // Already configured
    }

    std::cerr << "[DEBUG 3] Starting configuration" << std::endl;
    std::cerr << "=== Configuring GDAL/PROJ after file extraction ===" << std::endl;

#ifdef MINISET_HAS_PROJ
    std::cerr << "[DEBUG 4] Setting PROJ environment variables" << std::endl;
    // Set PROJ paths to /usr/share/proj (matching gdal3.js convention)
    EM_ASM(
        ENV['PROJ_DATA'] = '/usr/share/proj';
        ENV['PROJ_LIB'] = '/usr/share/proj';
        console.log('PROJ environment set to /usr/share/proj');
    );

    std::cerr << "[DEBUG 5] Calling CPLSetConfigOption for PROJ" << std::endl;
    // Set via CPL config options (used by GDAL's PROJ integration)
    CPLSetConfigOption("PROJ_DATA", "/usr/share/proj");
    std::cerr << "[DEBUG 6] Set PROJ_DATA" << std::endl;
    CPLSetConfigOption("PROJ_LIB", "/usr/share/proj");
    std::cerr << "[DEBUG 7] Set PROJ_LIB" << std::endl;

    // Initialize PROJ to verify database is accessible
    std::cerr << "[DEBUG 8] About to call proj_context_create() - THIS MAY CRASH" << std::endl;
    PJ_CONTEXT* ctx = proj_context_create();
    std::cerr << "[DEBUG 9] proj_context_create() returned: " << ctx << std::endl;
    if (ctx) {
        const char* search_paths[] = {"/usr/share/proj", nullptr};
        proj_context_set_search_paths(ctx, 1, search_paths);

        const char* db_path = proj_context_get_database_path(ctx);
        if (db_path) {
            std::cerr << "PROJ database found at: " << db_path << std::endl;
            EM_ASM({ console.log('PROJ database found at: ' + UTF8ToString($0)); }, db_path);
        } else {
            std::cerr << "WARNING: PROJ database not found" << std::endl;
            EM_ASM({ console.warn('PROJ database not found'); });
        }
    }
#endif

#ifdef MINISET_HAS_GDAL
    // GDAL_DATA set to /usr/share/gdal (matching gdal3.js convention)
    EM_ASM(
        ENV['GDAL_DATA'] = '/usr/share/gdal';
        ENV['GDAL_NUM_THREADS'] = '0';  // Critical: Disable threading (like gdal3.js)
        console.log('GDAL_DATA set to /usr/share/gdal');
        console.log('GDAL_NUM_THREADS set to 0 (threading disabled)');
    );

    CPLSetConfigOption("GDAL_DATA", "/usr/share/gdal");

    // Add /usr/share/gdal to GDAL's file finder search path - this is critical!
    CPLPushFinderLocation("/usr/share/gdal");

    // Set PROJ search paths for GDAL's OGRSpatialReference (spatial reference system)
    std::cerr << "[DEBUG] About to call OSRSetPROJSearchPaths" << std::endl;
    const char* proj_paths[] = {"/usr/share/proj", nullptr};
    OSRSetPROJSearchPaths(proj_paths);
    std::cerr << "[DEBUG] OSRSetPROJSearchPaths completed" << std::endl;

    std::cerr << "CPL config set: GDAL_DATA at /usr/share/gdal" << std::endl;
    std::cerr << "Added /usr/share/gdal to CPL file finder search path" << std::endl;
    std::cerr << "Set OSR PROJ search paths to /usr/share/proj" << std::endl;

    // Now register GDAL drivers with correct paths already configured
    GDALAllRegister();

    std::cerr << "GDAL drivers registered" << std::endl;

    // Verify files are in VFS
    EM_ASM({
        try {
            var stat = FS.stat('/gdal/epsg.wkt');
            console.log('epsg.wkt found in VFS: ' + stat.size + ' bytes');
        } catch (e) {
            console.error('epsg.wkt NOT found in VFS:', e.message);
        }
        try {
            var stat2 = FS.stat('/proj/proj.db');
            console.log('proj.db found in VFS: ' + stat2.size + ' bytes');
        } catch (e) {
            console.error('proj.db NOT found in VFS:', e.message);
        }
    });

    // Check what GDAL thinks GDAL_DATA is set to
    const char* gdal_data_option = CPLGetConfigOption("GDAL_DATA", "NOT_SET");
    std::cerr << "CPLGetConfigOption('GDAL_DATA') = " << gdal_data_option << std::endl;
    EM_ASM({ console.log('GDAL_DATA config option is: ' + UTF8ToString($0)); }, gdal_data_option);

    // Try CPLFindFile
    const char* gdal_data = CPLFindFile("gdal", "epsg.wkt");
    if (gdal_data) {
        std::cerr << "CPLFindFile found epsg.wkt at: " << gdal_data << std::endl;
        EM_ASM({ console.log('CPLFindFile found epsg.wkt at: ' + UTF8ToString($0)); }, gdal_data);
    } else {
        std::cerr << "CPLFindFile could not find epsg.wkt" << std::endl;
        EM_ASM({ console.warn('CPLFindFile could not find epsg.wkt'); });

        // Try direct file access to verify path is correct
        EM_ASM({
            console.log('Listing /gdal directory contents:');
            var files = FS.readdir('/gdal');
            for (var i = 0; i < files.length; i++) {
                console.log('  /gdal/' + files[i]);
            }
        });
    }
#endif

    gdal_proj_configured = true;
    std::cerr << "=== GDAL/PROJ configuration complete ===" << std::endl;
}

#ifdef MINISET_HAS_GDAL
// No C function for extraction - GDALGetProjectionRef crashes in WASM
// Spatial reference must be extracted outside WASM or set manually via setProj()
#endif // MINISET_HAS_GDAL

EMSCRIPTEN_BINDINGS(miniset) {
    // Call initialization on module load
    miniset_module_init();
#if 0
    function("createCsmFromISD", &createCsmFromISD_JS);
    function("createCsmFromStateString", &createCsmFromStateString_JS);
    function("getModelState", &getModelState_JS);
    function("campt", &campt_JS);
    function("getRadii", &getRadii_JS);
    function("imageToGround", &imageToGround_JS);
    function("groundToImage", &groundToImage_JS);
    function("getImageSize", &getImageSize_JS);
    function("getModelName", &getModelName_JS);
    function("getImageIdentifier", &getImageIdentifier_JS);
    function("getSensorState", &getSensorState_JS);
    function("deleteModel", &deleteModel_JS);
#endif

#ifdef MINISET_HAS_GDAL

    // DEM type enum
    enum_<surface::DEMType>("DEMType")
        .value("HEIGHT", surface::DEMType::HEIGHT)
        .value("RADIUS", surface::DEMType::RADIUS);

    // EllipsoidDEM base class
    class_<surface::EllipsoidDEM>("EllipsoidDEM")
        .constructor<double, double>()
        .function("getHeight", &surface::EllipsoidDEM::getHeight)
        .function("getRadius", &surface::EllipsoidDEM::getRadius)
        .function("getSemiMajorA", &surface::EllipsoidDEM::getSemiMajorA)
        .function("getSemiMajorB", &surface::EllipsoidDEM::getSemiMajorB)
        .function("getSemiMinorC", &surface::EllipsoidDEM::getSemiMinorC);

    // GdalDEM class (inherits from EllipsoidDEM)
    class_<surface::GdalDEM, base<surface::EllipsoidDEM>>("GdalDEM")
        .constructor<const std::string&, surface::DEMType>()
        .constructor<const std::string&, surface::DEMType, double, double>()
        .function("setEllipsoid", &surface::GdalDEM::setEllipsoid)
        .function("getHeight", &surface::GdalDEM::getHeight)
        .function("getRadius", &surface::GdalDEM::getRadius)
        .function("getRasterValue", &surface::GdalDEM::getRasterValue)
        .function("getSemiMajorA", &surface::GdalDEM::getSemiMajorA)
        .function("getSemiMajorB", &surface::GdalDEM::getSemiMajorB)
        .function("getSemiMinorC", &surface::GdalDEM::getSemiMinorC);

#endif
}

