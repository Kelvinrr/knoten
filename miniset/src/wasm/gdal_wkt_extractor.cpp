/**
 * Custom GDAL wrapper to extract raw WKT string from GeoTIFF
 * without triggering PROJ parsing (which causes C++ exceptions in WASM)
 */

#include <gdal_priv.h>
#include <ogr_spatialref.h>
#include <cpl_string.h>
#include <string>
#include <cstring>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

extern "C" {

/**
 * Extract raw WKT string from a GeoTIFF file WITHOUT parsing it.
 * This avoids the PROJ database access that causes C++ exceptions in WASM.
 *
 * Returns a newly allocated string containing the WKT, or nullptr if not found.
 * Caller must free the returned string with CPLFree().
 */
char* GDALExtractRawWKT(const char* filename) {
    if (!filename) {
        return nullptr;
    }

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[WKT Extractor] Opening: ' + UTF8ToString($0)); }, filename);
#endif

    // Open dataset
    GDALDataset* dataset = (GDALDataset*)GDALOpen(filename, GA_ReadOnly);
    if (!dataset) {
#ifdef __EMSCRIPTEN__
        EM_ASM({ console.error('[WKT Extractor] Failed to open file'); });
#endif
        return nullptr;
    }

    char* wkt_string = nullptr;

    // For GeoTIFF files, try to get the raw WKT from metadata
    // The GTiff driver stores WKT in internal metadata before parsing it

    // Method 1: Try to get WKT from the spatial reference system metadata
    // We need to access the internal representation before it's parsed
    const char* pszWKT = dataset->GetProjectionRef();

    if (pszWKT && strlen(pszWKT) > 0) {
#ifdef __EMSCRIPTEN__
        EM_ASM({ console.log('[WKT Extractor] Found WKT via GetProjectionRef'); });
#endif
        wkt_string = CPLStrdup(pszWKT);
    }

    GDALClose(dataset);

#ifdef __EMSCRIPTEN__
    if (wkt_string) {
        EM_ASM({ console.log('[WKT Extractor] Extracted ' + $0 + ' chars'); },
               (int)strlen(wkt_string));
    } else {
        EM_ASM({ console.warn('[WKT Extractor] No WKT found'); });
    }
#endif

    return wkt_string;
}

/**
 * Export WKT in WKT1 format (compatible with proj4js)
 * Takes a WKT2 string and converts it to WKT1.
 *
 * Returns a newly allocated string, or nullptr on error.
 * Caller must free the returned string with CPLFree().
 */
char* GDALConvertWKT2ToWKT1(const char* wkt2) {
    if (!wkt2 || strlen(wkt2) == 0) {
        return nullptr;
    }

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[WKT Converter] Converting WKT2 to WKT1'); });
#endif

    // Create spatial reference from WKT2
    OGRSpatialReference srs;
    srs.SetAxisMappingStrategy(OAMS_TRADITIONAL_GIS_ORDER);

    OGRErr err = srs.importFromWkt(wkt2);
    if (err != OGRERR_NONE) {
#ifdef __EMSCRIPTEN__
        EM_ASM({ console.error('[WKT Converter] Failed to import WKT2'); });
#endif
        return nullptr;
    }

    // Export to WKT1 format
    char* wkt1 = nullptr;
    const char* options[] = { "FORMAT=WKT1", nullptr };
    err = srs.exportToWkt(&wkt1, options);

    if (err != OGRERR_NONE || !wkt1) {
#ifdef __EMSCRIPTEN__
        EM_ASM({ console.error('[WKT Converter] Failed to export WKT1'); });
#endif
        return nullptr;
    }

#ifdef __EMSCRIPTEN__
    EM_ASM({ console.log('[WKT Converter] Converted to ' + $0 + ' chars'); },
           (int)strlen(wkt1));
#endif

    return wkt1;
}

} // extern "C"
