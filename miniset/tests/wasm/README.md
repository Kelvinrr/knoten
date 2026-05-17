# Miniset WASM Test Suite

Automated test suite for WebAssembly builds.

## Running Tests

### Prerequisites

```bash
# Build WASM module first
cd ../../
mkdir build-wasm && cd build-wasm
emcmake cmake .. -DCMAKE_BUILD_TYPE=Release
emmake make miniset_wasm -j$(nproc)
cd ../tests/wasm
```

### Run All Tests

```bash
node run_all_tests.js
```

### Run Individual Test Suites

```bash
# API structure tests
node test_api.js

# DEM functionality tests
node test_dem.js

# CSM camera model tests
node test_csm.js
```

## Test Suites

### test_api.js
Tests basic WASM module structure:
- Module loads successfully
- All expected functions are available
- Virtual filesystem works
- Memory allocation works

### test_dem.js
Tests DEM (Digital Elevation Model) functionality:
- GdalDEM class exists and is callable
- DEMType enum is correct
- Can create DEM instances
- Methods return correct types
- Error handling works
- Memory cleanup works

**Note:** Some tests require GDAL command-line tools (`gdal_create`) to generate test data.

### test_csm.js
Tests CSM camera model functionality:
- Can create models from ISD JSON
- Can query model properties
- Image-to-ground and ground-to-image projections work
- Round-trip projections have sub-pixel accuracy
- Error handling works
- Memory cleanup works

**Note:** Some tests may be skipped if USGSCSM plugin is not properly loaded in WASM.

## Test Framework

Simple custom test framework:
- `TestRunner` - Test suite runner
- `assert(condition, message)` - Basic assertion
- `assertEqual(actual, expected, message)` - Equality check
- `assertClose(actual, expected, tolerance, message)` - Floating-point comparison
- `assertThrows(fn, message)` - Exception check

## Expected Output

```
╔════════════════════════════════════════════════════════════╗
║         Miniset WebAssembly Test Suite                    ║
╚════════════════════════════════════════════════════════════╝

============================================================
  API Structure Tests
============================================================

  ✓ Module loads successfully
  ✓ CSM functions are available
  ✓ DEM classes are available
  ✓ Virtual filesystem is available
  ✓ Can write and read from virtual filesystem
  ✓ Memory allocation works

────────────────────────────────────────────────────────────
  Results: 6 passed, 0 failed, 0 skipped
============================================================

[... more test suites ...]

╔════════════════════════════════════════════════════════════╗
║                   Final Results                            ║
╚════════════════════════════════════════════════════════════╝

  ✓ test_api.js                    PASSED
  ✓ test_dem.js                    PASSED
  ✓ test_csm.js                    PASSED

──────────────────────────────────────────────────────────────
  Total: 3 passed, 0 failed
══════════════════════════════════════════════════════════════
```

## Troubleshooting

**"Cannot find module miniset.js":**
- Make sure you've built the WASM module first
- Check that `../../build-wasm/miniset.js` exists

**"GDAL command-line tools not available":**
- Some DEM tests will be skipped
- Install GDAL tools: `conda install gdal`
- Or tests will use pre-existing test files if available

**"USGSCSM plugin not found":**
- Some CSM tests may be skipped
- This is expected in WASM builds where plugin loading differs from native

**Tests timeout:**
- Increase Node.js timeout or run tests individually
- Some operations (especially first-time DEM operations) can be slow in WASM
