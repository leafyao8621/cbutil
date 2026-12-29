#include <cbutil/extractor/extractor.h>

const char *CBExtractorErrorLookup[] =
    {
        "No error",
        "Null pointer error",
        "Memory allocation error",
        "I/O error",
        "Invalid Image"
    };

CBExtractorError CBExtractor_initialize(
    CBExtractor *extractor, bool verbose, int fd) {
    if (!extractor) {
        return CB_EXTRACTOR_ERROR_NULLPTR;
    }
    if (fd < 0) {
        return CB_EXTRACTOR_ERROR_IO;
    }
    extractor->verbose = verbose;
    extractor->fd = fd;
    extractor->album_start = -1;
    extractor->album_end = -1;
    extractor->track_start = -1;
    extractor->track_end = -1;
    return CB_EXTRACTOR_ERROR_NONE;
}
