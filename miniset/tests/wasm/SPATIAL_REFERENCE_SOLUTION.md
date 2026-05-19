# Spatial Reference Solution for WASM

## Problem

GDAL's spatial reference functions (`GDALGetProjectionRef()`, `GetSpatialRef()`, `GDALInfo()`) all crash in WASM with C++ exception corruption when accessing datasets with spatial reference metadata. This happens because:

1. These functions internally call PROJ to parse WKT strings
2. PROJ accesses SQLite database for coordinate system definitions
3. C++ exceptions from deep in PROJ/SQLite corrupt WASM exception context
4. The corruption happens before exceptions can be caught in JavaScript

Even calling via JavaScript `cwrap` doesn't help because the corruption occurs in C++ before the exception reaches JavaScript.

## Solution: proj4js Integration

Use **proj4js** (pure JavaScript projection library) to parse WKT strings instead of PROJ in C++.

### Workflow

```
┌─────────────────────────────────────────────────────────────┐
│  Step 1: Extract WKT                                        │
│  ────────────────────                                       │
│  • Use native GDAL (server-side): gdalsrsinfo -o wkt1      │
│  • Or pre-extract and store with DEM metadata              │
│  • Returns WKT1 format string (PROJCS[...])                │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 2: Parse WKT with proj4js (JavaScript)                │
│  ────────────────────────────────────────                   │
│  const crs = proj4(wkt);                                    │
│  const semiMajor = crs.oProj.a;  // Extract ellipsoid      │
│  const semiMinor = crs.oProj.b;                             │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 3: Create DEM with explicit ellipsoid (WASM)          │
│  ───────────────────────────────────────────                │
│  const dem = new Module.GdalDEM(path, type,                │
│                                 semiMajor, semiMinor);      │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│  Step 4: Query elevations with correct ellipsoid            │
│  ─────────────────────────────────────────────              │
│  const height = dem.getHeight(lat, lon);                    │
│  const radius = dem.getRadius(lat, lon);                    │
└─────────────────────────────────────────────────────────────┘
```

## Code Example

### Node.js (with native GDAL for WKT extraction)

```javascript
import MinisetFactory from './miniset.js';
import proj4 from 'proj4';
import fs from 'fs';
import { execSync } from 'child_process';

async function loadMarsElevation(demPath) {
    const Module = await MinisetFactory();

    // Step 1: Extract WKT using native GDAL (outside WASM)
    const wktOutput = execSync(`gdalsrsinfo -o wkt1 "${demPath}"`, { encoding: 'utf8' });
    const wkt = wktOutput.match(/(PROJCS|GEOGCS)\[[\s\S]*\]/)[0];

    // Step 2: Parse WKT with proj4js
    const crs = proj4(wkt);
    const semiMajor = crs.oProj.a;  // Mars: 3,396,190 m
    const semiMinor = crs.oProj.b;

    // Step 3: Load DEM into WASM
    const fileData = fs.readFileSync(demPath);
    Module.FS.writeFile('/tmp/dem.tif', fileData);

    // Step 4: Create DEM with correct ellipsoid
    const dem = new Module.GdalDEM('/tmp/dem.tif', Module.DEMType.HEIGHT, 
                                    semiMajor, semiMinor);

    // Step 5: Query elevation
    const height = dem.getHeight(lat_radians, lon_radians);

    return { dem, height };
}
```

### Browser (with server-provided WKT)

```javascript
import MinisetFactory from './miniset.js';
import proj4 from 'proj4';

async function loadDEMWithMetadata(demUrl, wkt) {
    const Module = await MinisetFactory();

    // Step 1: Parse WKT with proj4js (pure JavaScript)
    const crs = proj4(wkt);
    const semiMajor = crs.oProj.a;
    const semiMinor = crs.oProj.b;

    // Step 2: Fetch DEM from server
    const response = await fetch(demUrl);
    const buffer = await response.arrayBuffer();
    Module.FS.writeFile('/tmp/dem.tif', new Uint8Array(buffer));

    // Step 3: Create DEM with explicit ellipsoid
    const dem = new Module.GdalDEM('/tmp/dem.tif', Module.DEMType.HEIGHT,
                                    semiMajor, semiMinor);

    return dem;
}
```

## API Changes

### New Constructor

```cpp
GdalDEM(const std::string& dem_file, 
        DEMType dem_type, 
        double semi_major, 
        double semi_minor)
```

Creates a DEM with explicit ellipsoid parameters, bypassing spatial reference extraction.

### New Method: setEllipsoid()

```cpp
void setEllipsoid(double semi_major, double semi_minor)
```

Updates ellipsoid parameters after construction.

**Usage:**
```javascript
// Create with default WGS84
const dem = new Module.GdalDEM('/tmp/dem.tif', Module.DEMType.HEIGHT);

// Later, set correct ellipsoid
dem.setEllipsoid(3396190, 3396190);  // Mars
```

### Existing Method: setProj() (Fallback)

```cpp
void setProj(const std::string& wkt_string)
```

Parses WKT using regex (less elegant but works without proj4js).

## Why This Solution?

### ✅ Advantages

1. **Browser Compatible**: proj4js is pure JavaScript, no C++ exceptions
2. **Planetary Support**: Works with Mars, Moon, and custom coordinate systems
3. **Clean Architecture**: Spatial reference parsing in JavaScript, raster operations in WASM
4. **No Database**: Avoids PROJ database access that causes C++ exceptions
5. **Flexible**: Supports both pre-extracted WKT and runtime extraction

### ⚠️ Trade-offs

1. **Two-step Process**: WKT must be extracted before WASM (server-side or pre-cached)
2. **External Dependency**: Requires proj4js library (~300 KB)
3. **No Automatic Extraction**: Cannot automatically read spatial reference from file in WASM

### 🚫 What Doesn't Work

- ❌ GDALGetProjectionRef() in WASM - crashes
- ❌ GDALGetSpatialRef() in WASM - crashes
- ❌ GDALInfo() in WASM - crashes
- ❌ Calling GDAL functions via JavaScript cwrap - still crashes (problem is in C++ layer)
- ❌ Using PROJ in C++ within WASM - database access causes exceptions

## Comparison to gdal3.js

**gdal3.js**: Uses `GDALInfo()` which we found also crashes with spatial references

**Our solution**: Completely avoids GDAL's spatial reference functions by using proj4js

## Testing

All 9 tests passing in `test_dem.js`:

```bash
cd tests/wasm
conda run -n miniset node test_dem.js
# Results: 9 passed, 0 failed
```

Specific tests:
- ✅ Constructor with explicit ellipsoid parameters
- ✅ setEllipsoid() method
- ✅ proj4js workflow (recommended)
- ✅ setProj() regex fallback
- ✅ Mars ellipsoid extraction (3,396,190 m)
- ✅ Elevation queries with correct ellipsoid

## Server-Side Setup (Optional)

To extract WKT server-side:

```bash
# Install GDAL
conda install -c conda-forge gdal

# Extract WKT1 format (compatible with proj4js)
gdalsrsinfo -o wkt1 input.tif
```

Node.js API endpoint:

```javascript
import { execSync } from 'child_process';

app.get('/api/dem/metadata', (req, res) => {
    const demPath = req.query.file;
    const wkt = execSync(`gdalsrsinfo -o wkt1 "${demPath}"`, 
                         { encoding: 'utf8' });
    res.json({ wkt });
});
```

## Future Enhancements

1. Cache WKT strings in DEM metadata files
2. Support PROJ strings directly (proj4js already supports this)
3. Add coordinate transformation functions using proj4js
4. Pre-compile common planetary coordinate systems

## References

- proj4js: https://github.com/proj4js/proj4js
- GDAL WKT: https://gdal.org/en/latest/tutorials/osr_api_tut.html
- IAU Planetary Coordinate Systems: https://github.com/USGS-Astrogeology/GDAL_scripts
