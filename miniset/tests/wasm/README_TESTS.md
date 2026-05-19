# Miniset WASM Tests

This directory contains tests for the Miniset WebAssembly build.

## Quick Start

The simplest way to use Miniset:

```javascript
import MinisetFactory from './miniset.js';

// Initialize module - environment auto-configured!
const Module = await MinisetFactory();

// Load a GeoTIFF
const data = fs.readFileSync('dem.tif');
Module.FS.writeFile('/tmp/dem.tif', data);

// Create DEM - automatically extracts projection info!
const dem = new Module.GdalDEM('/tmp/dem.tif', Module.DEMType.HEIGHT);

// Get projection info (ellipsoid parameters)
const semiMajor = dem.getSemiMajorA();  // e.g., 3396190 for Mars
const semiMinor = dem.getSemiMinorC();

// Query elevation at lat/lon (radians)
const lat = -4.0 * Math.PI / 180;
const lon = 222.5 * Math.PI / 180;
const height = dem.getHeight(lat, lon);

// Cleanup
dem.delete();
```

## Running Tests

### Run All Test Suites

Validate the entire WASM build:

```bash
./run_all_tests.js
```

This runs all three core test suites and provides an aggregated summary.

### Run Individual Test Suites

**API Structure Tests** - Validates module loading, API surface, and filesystem operations:
```bash
node test_api.js
```

**DEM Functionality Tests** - Tests GeoTIFF loading, spatial reference extraction, and elevation queries:
```bash
node test_dem.js
```

**CSM Camera Model Tests** - Tests camera model creation, projection operations, and round-trip accuracy:
```bash
node test_csm.js
```

## Example Files (Documentation)

### `test_miniset_simple.js` ⭐ (Recommended)
Minimal example (~80 lines) - perfect for "Quick Start" documentation. No manual environment configuration needed!

```bash
node test_miniset_simple.js
```

### `test_miniset_dem_api.js`
Comprehensive example (~135 lines) with Mars and Earth DEMs. Demonstrates detailed API usage patterns.

```bash
node test_miniset_dem_api.js
```

## Test Organization

**Test Suites** (for validation):
- `test_api.js` - API structure and basic functionality
- `test_dem.js` - DEM operations and spatial reference extraction
- `test_csm.js` - CSM camera model operations

**Examples** (for documentation):
- `test_miniset_simple.js` - Minimal usage example
- `test_miniset_dem_api.js` - Comprehensive usage example

**Test Framework**:
- `test_runner.js` - Lightweight test framework with assertion helpers
- `run_all_tests.js` - Unified runner for all test suites

## Key Features

✅ **Automatic environment configuration** - PROJ_LIB, GDAL_DATA set automatically  
✅ **Automatic projection extraction** - Ellipsoid parameters extracted from GeoTIFF  
✅ **Works with planetary data** - Mars, Moon, other IAU bodies  
✅ **GDAL/PROJ fully functional in WASM** - GetProjectionRef() works!

## API Reference

```javascript
// Create DEM
const dem = new Module.GdalDEM(filepath, Module.DEMType.HEIGHT);

// Get projection info
dem.getSemiMajorA()   // Semi-major axis (m)
dem.getSemiMinorC()   // Semi-minor axis (m)

// Query elevation (radians)
dem.getHeight(lat, lon)  // Height above ellipsoid
dem.getRadius(lat, lon)  // Radius from center

// Cleanup
dem.delete();
```

See example files for detailed usage patterns.
