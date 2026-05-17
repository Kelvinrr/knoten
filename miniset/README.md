# Miniset

A high-performance C++ geospatial sensor modeling framework with WebAssembly support.

## Overview

Miniset provides camera modeling and Digital Elevation Model (DEM) operations for planetary science:

- **CSM Integration**: Community Sensor Model (CSM) camera operations
- **DEM Support**: GeoTIFF elevation models with GDAL/PROJ
- **Coordinate Transformations**: Image↔ground with ellipsoid/DEM surfaces
- **Photometric Calculations**: Phase, emission, incidence angles
- **WebAssembly**: Run in browsers and Node.js

## Features

### Camera Models (CSM)
- USGS frame and line scanner sensor models
- Image-to-ground and ground-to-image projections
- Camera point (campt) computations
- Sensor state (position, look vector, time)

### Digital Elevation Models
- GeoTIFF DEM reading (including Cloud Optimized GeoTIFFs)
- Automatic ellipsoid extraction from spatial reference metadata
- HEIGHT and RADIUS DEM types
- VSI support for HTTP/S3/cloud access
- Planetary coordinate systems (Mars, Moon, Earth)

---

## Quick Start

### Native C++ Build

```bash
# Prerequisites: C++17 compiler, CMake 3.15+, conda environment
conda create -n miniset
conda activate miniset
conda install cmake cxx-compiler csmapi usgscsm gdal proj

# Build
cd miniset
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run tests
ctest --output-on-failure

# Run campt application
./campt path/to/image.cub 100 200
```

### WebAssembly Build

```bash
# Prerequisites: Emscripten in conda environment
conda activate miniset  # Includes emscripten 3.1.58

# Initialize submodules (first time only)
git submodule update --init --recursive

# Configure and build (automatically builds PROJ and GDAL)
mkdir build-wasm && cd build-wasm
emcmake cmake .. -DCMAKE_BUILD_TYPE=Release
emmake make miniset_wasm -j$(nproc)

# Output: miniset.js (162 KB) + miniset.wasm (15 MB / ~4.9 MB gzipped)
```

---

## Building

### Dependencies

**Required:**
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.15+
- CSMAPI (CSM interface)
- USGSCSM (USGS CSM implementations)

**Optional:**
- GDAL 3.8+ (for DEM support)
- PROJ 9.4+ (for coordinate transformations)
- GoogleTest (for tests)
- OpenMP (for parallelization)

**For WebAssembly:**
- Emscripten 3.1+ (in conda environment)
- Git (for submodules)
- PROJ 9.4.0 and GDAL 3.8.5 are automatically built via git submodules

### Native Build (Linux/macOS)

```bash
cd miniset
mkdir build && cd build

cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DMINISET_BUILD_TESTS=ON \
  -DMINISET_BUILD_EXAMPLES=ON \
  -DMINISET_ENABLE_OPENMP=ON

make -j$(nproc)
```

### WebAssembly Build

The WASM build uses git submodules for PROJ and GDAL dependencies. CMake generates build targets that automatically build dependencies.

```bash
cd miniset

# Initialize submodules (first time only)
git submodule update --init --recursive

# Configure (fast - just generates build files)
mkdir build-wasm && cd build-wasm
emcmake cmake .. -DCMAKE_BUILD_TYPE=Release

# Build (this compiles PROJ, GDAL, and miniset)
emmake make miniset_wasm -j$(nproc)
```

**Build workflow:**
1. **CMake configuration** (`emcmake cmake ..`):
   - Detects Emscripten build environment
   - Creates ExternalProject targets for PROJ and GDAL
   - Configures miniset target with correct dependencies
   - Does **NOT** build anything yet (fast, ~15 seconds)

2. **Build execution** (`emmake make miniset_wasm`):
   - Builds PROJ 9.4.0 as static library
   - Builds GDAL 3.8.5 with GeoTIFF + CURL support (depends on PROJ)
   - Builds miniset WASM module (depends on PROJ + GDAL)
   - All dependencies are built automatically in correct order
   - CURL support via Emscripten's Fetch API (`-lfetch`) for remote file access

**Build time:**
- First build: 10-20 minutes (compiles PROJ and GDAL)
- Subsequent builds: ~30 seconds (only rebuilds what changed)
- CMake reconfigure: ~15 seconds (no compilation)

**Output:**
- `miniset.js` - 162 KB JavaScript wrapper
- `miniset.wasm` - 15 MB WebAssembly binary (~4.9 MB gzipped)

---

## Usage

### C++ Native API

#### Camera Point (campt)

```cpp
#include "csm/campt.hpp"

// Load camera model from ISD
auto model = csm::createCsmFromISD("/path/to/image.json");

// Compute camera point
double sample = 2500.0;
double line = 1000.0;
double height = 0.0;  // meters above ellipsoid

csm::CamptResult result = csm::campt(model.get(), sample, line, height);

std::cout << "Lat: " << result.latitude << "°\n";
std::cout << "Lon: " << result.longitude << "°\n";
std::cout << "Resolution: " << result.pixelResolution << " m/pixel\n";
```

#### DEM Operations

```cpp
#include "surface/dem.hpp"

// Load DEM (ellipsoid automatically from GeoTIFF metadata)
surface::GdalDEM dem("/path/to/terrain.tif", surface::DEMType::HEIGHT);

// Get ellipsoid parameters
std::cout << "Semi-major A: " << dem.getSemiMajorA() << " m\n";
std::cout << "Semi-minor C: " << dem.getSemiMinorC() << " m\n";

// Query elevation
double lat_rad = 4.5 * M_PI / 180.0;
double lon_rad = 137.4 * M_PI / 180.0;
double height = dem.getHeight(lat_rad, lon_rad);
double radius = dem.getRadius(lat_rad, lon_rad);

std::cout << "Height: " << height << " m\n";
std::cout << "Radius: " << radius << " m\n";
```

### WebAssembly API (JavaScript/Node.js)

#### Camera Point

```javascript
import MinisetFactory from './miniset.js';
import fs from 'fs';

const Module = await MinisetFactory();

// Load ISD
const isd = fs.readFileSync('image.json', 'utf8');
const model = Module.createCsmFromISD(isd);

// Compute camera point
const result = Module.campt(model, 2500, 1000, 0);

console.log('Latitude:', result.latitude, '°');
console.log('Longitude:', result.longitude, '°');
console.log('Resolution:', result.pixelResolution, 'm/pixel');

// Cleanup
Module.deleteModel(model);
```

#### DEM Operations

```javascript
import MinisetFactory from './miniset.js';
import fs from 'fs';

const Module = await MinisetFactory();

// Load DEM into WASM filesystem
const demData = fs.readFileSync('terrain.tif');
Module.FS.writeFile('/tmp/terrain.tif', demData);

// Create DEM instance (ellipsoid automatically from GeoTIFF metadata)
const dem = new Module.GdalDEM('/tmp/terrain.tif', Module.DEMType.HEIGHT);

// Get ellipsoid parameters (from GeoTIFF)
console.log('Semi-major A:', dem.getSemiMajorA(), 'm');
console.log('Semi-minor C:', dem.getSemiMinorC(), 'm');

// Query elevation
const lat_rad = 4.5 * Math.PI / 180;
const lon_rad = 137.4 * Math.PI / 180;
const height = dem.getHeight(lat_rad, lon_rad);
const radius = dem.getRadius(lat_rad, lon_rad);

console.log('Height:', height, 'm');
console.log('Radius:', radius, 'm');

// Cleanup
dem.delete();
```

#### Remote COG Access (VSI)

```javascript
// Access DEM via HTTP (no download needed)
const cogUrl = '/vsicurl/https://example.com/data/dem.tif';
const dem = new Module.GdalDEM(cogUrl);

// Access DEM from S3
const s3Path = '/vsis3/mybucket/dems/terrain.tif';
const demS3 = new Module.GdalDEM(s3Path);

// Access from ZIP archive
Module.FS.writeFile('/tmp/archive.zip', archiveData);
const zipPath = '/vsizip//tmp/archive.zip/terrain.tif';
const demZip = new Module.GdalDEM(zipPath);
```

---

## Testing

### Native Tests

```bash
cd build
ctest --output-on-failure

# Run specific test
./tests/test_csm_interface
./tests/test_dem
```

### WebAssembly Tests

```bash
# Build WASM module first
cd build-wasm
emcmake cmake .. -DCMAKE_BUILD_TYPE=Release
emmake make miniset_wasm -j$(nproc)

# Run test suite
cd ../tests/wasm
node run_all_tests.js

# Or run individual tests
node test_api.js    # API structure tests
node test_dem.js    # DEM functionality tests
node test_csm.js    # CSM camera model tests
```

See [tests/wasm/README.md](tests/wasm/README.md) for detailed test documentation.

---

## API Reference

### C++ Camera API

**csm::createCsmFromISD(filename)**
- Load CSM model from ISD JSON file
- Returns: `shared_ptr<csm::RasterGM>`

**csm::campt(model, sample, line, height)**
- Compute camera point information
- Returns: `CamptResult` structure with:
  - `latitude`, `longitude` (degrees)
  - `groundPoint` (ECEF x,y,z)
  - `sensorPosition` (ECEF x,y,z)
  - `phaseAngle`, `emissionAngle`, `incidenceAngle` (degrees)
  - `pixelResolution` (m/pixel)
  - `slantDistance`, `spacecraftAltitude` (meters)

**csm::imageToGround(model, line, sample, height)**
- Convert image to ground coordinates
- Returns: ECEF coordinates (x, y, z)

**csm::groundToImage(model, x, y, z)**
- Convert ground to image coordinates
- Returns: ImageCoord (line, sample)

### C++ DEM API

**surface::GdalDEM(filename, dem_type)**
- Constructor: Load GeoTIFF DEM
- `dem_type`: `DEMType::HEIGHT` (default) or `DEMType::RADIUS`
- Ellipsoid parameters automatically extracted from GeoTIFF metadata

**dem.getHeight(lat_rad, lon_rad)**
- Query height above ellipsoid (meters)

**dem.getRadius(lat_rad, lon_rad)**
- Query radius from planet center (meters)

**dem.getRasterValue(lat_rad, lon_rad)**
- Query raw raster value (uninterpreted)

**dem.getSemiMajorA(), dem.getSemiMajorB(), dem.getSemiMinorC()**
- Get ellipsoid parameters (meters) from GeoTIFF metadata

### WebAssembly Camera API

**Module.createCsmFromISD(isdJson)**
- Load CSM model from ISD JSON string
- Returns: model pointer (number)

**Module.campt(model, sample, line, height)**
- Compute camera point
- Returns: JavaScript object with all campt fields

**Module.imageToGround(model, line, sample, height)**
- Returns: `{x, y, z}` ECEF coordinates

**Module.groundToImage(model, x, y, z)**
- Returns: `{line, sample}` image coordinates

**Module.getModelState(model)**
- Returns: CSM model state string

**Module.deleteModel(model)**
- Free model memory

### WebAssembly DEM API

**new Module.GdalDEM(filename, demType)**
- Constructor: Create DEM instance
- `demType`: `Module.DEMType.HEIGHT` (default) or `Module.DEMType.RADIUS`
- Ellipsoid automatically from GeoTIFF metadata
- Returns: GdalDEM instance object

**dem.getHeight(lat_rad, lon_rad)**
- Query height above ellipsoid (meters)

**dem.getRadius(lat_rad, lon_rad)**
- Query radius from planet center (meters)

**dem.getRasterValue(lat_rad, lon_rad)**
- Query raw raster value

**dem.getSemiMajorA(), dem.getSemiMajorB(), dem.getSemiMinorC()**
- Get ellipsoid parameters from GeoTIFF metadata (meters)

**dem.delete()**
- Free DEM memory

---

## Directory Structure

```
miniset/
├── include/surface/        # Public headers
│   ├── dem.hpp            # DEM interface
│   ├── ellipsoid.hpp      # Ellipsoid geometry
│   └── intersection.hpp   # Ray-surface intersection
├── include/csm/           # CSM integration headers
│   ├── csm_interface.hpp  # CSM model creation
│   ├── camera_ops.hpp     # Image/ground transformations
│   ├── campt.hpp          # Camera point computations
│   └── triangulation.hpp  # Multi-image triangulation
├── src/                   # Implementation files
│   ├── surface/           # Surface models
│   ├── csm/               # CSM operations
│   ├── core/              # Math utilities
│   ├── sensor/            # Sensor calculations
│   ├── utils/             # Coordinate transforms
│   └── wasm/              # WebAssembly bindings
├── apps/                  # Command-line applications
│   └── campt.cpp          # Camera point CLI tool
├── tests/                 # Unit tests
├── examples/              # Usage examples
├── external/              # Third-party dependencies (WASM builds)
│   ├── gdal-install/      # GDAL 3.8.5 for WASM
│   └── proj-install/      # PROJ 9.4.0 for WASM
├── build-wasm/            # WebAssembly build output
│   ├── miniset.js         # JavaScript wrapper
│   ├── miniset.wasm       # WebAssembly binary
│   ├── test_dem_api.js    # DEM API tests
│   └── test_dem_structure.js  # API structure verification
└── CMakeLists.txt         # Build configuration
```

---

## Performance

### Native C++ (Expected)
- Vector operations: 50-100x faster than Python
- Camera projections: 10-50x faster
- DEM queries: 20-100x faster (with GDAL)

### WebAssembly (Measured)
- Camera operations: 70-85% of native speed
- DEM operations: 70-90% of native speed
- Bundle size: 15 MB uncompressed, ~4.9 MB gzipped

---

## Planetary Ellipsoids

Common planetary body parameters (automatically extracted from GeoTIFF):

**Mars (IAU 2015):**
- Semi-major axis: 3,396,190 m
- Semi-minor axis: 3,376,200 m

**Moon (IAU 2015):**
- Semi-major axis: 1,737,400 m
- Semi-minor axis: 1,737,400 m

**Earth (WGS84):**
- Semi-major axis: 6,378,137 m
- Semi-minor axis: 6,356,752.314245 m

**Ceres:**
- Semi-major axis: 482,000 m
- Semi-minor axis: 446,000 m

---

## Troubleshooting

### Native Build Issues

**CMake can't find CSMAPI:**
```bash
cmake .. -DCSMAPI_ROOT=/path/to/csmapi
```

**CMake can't find GDAL:**
```bash
cmake .. -DGDAL_ROOT=/path/to/gdal
```

### WASM Build Issues

**Undefined symbols (zlib, iconv, etc.):**
- Expected - these are allowed with `-sERROR_ON_UNDEFINED_SYMBOLS=0`
- GDAL has these as optional dependencies

**Out of memory:**
- Increase initial memory: `-sINITIAL_MEMORY=536870912` (512 MB)
- Enable memory growth: `-sALLOW_MEMORY_GROWTH=1` (already configured)

**Large DEM files fail to load:**
- Don't copy entire file to WASM virtual filesystem
- Use VSI paths for direct access: `/vsicurl/https://...`
- Or mount Node.js filesystem: `Module.FS.mount(NODEFS, ...)`

### Runtime Issues

**DEM creation fails:**
- Verify GeoTIFF file exists and is readable
- Check that GDAL recognizes the format
- Ensure file has valid spatial reference metadata

**No ellipsoid in GeoTIFF:**
- Falls back to WGS84 (Earth) defaults
- Create GeoTIFF with proper spatial reference
- Or use legacy constructor with manual ellipsoid (C++ only)

---

## References

- [CSM API Specification](https://github.com/sminster/csm)
- [USGSCSM Implementation](https://github.com/DOI-USGS/usgscsm)
- [ALE (Abstraction Library for Ephemerides)](https://github.com/DOI-USGS/ale)
- [GDAL Documentation](https://gdal.org/)
- [PROJ Documentation](https://proj.org/)
- [Emscripten Documentation](https://emscripten.org/)

---

## License

See main Knoten repository for license information.

---

*Last Updated: 2026-05-16*
