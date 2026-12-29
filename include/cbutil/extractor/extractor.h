#ifndef EXTRACTOR_EXTRACTOR_H
#define EXTRACTOR_EXTRACTOR_H

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

typedef enum CBExtractorListMode {
    CB_EXTRACTOR_LIST_MODE_ALL = 0,
    CB_EXTRACTOR_LIST_MODE_ALBUM,
    CB_EXTRACTOR_LIST_MODE_TRACK
} CBExtractorListMode;

typedef struct CBExtractor {
    int fd;
    bool verbose;

    uint64_t album_start, album_end, track_start, track_end;
} CBExtractor;

typedef enum CBExtractorError {
    CB_EXTRACTOR_ERROR_NONE = 0,
    CB_EXTRACTOR_ERROR_NULLPTR,
    CB_EXTRACTOR_ERROR_ALLOC,
    CB_EXTRACTOR_ERROR_IO,
    CB_EXTRACTOR_ERROR_INVALID_IMAGE
} CBExtractorError;

extern const char *CBExtractorErrorLookup[];

CBExtractorError CBExtractor_initialize(
    CBExtractor *extractor, bool verbose, int fd);
CBExtractorError CBExtractor_extract(CBExtractor *extractor, char *path);
CBExtractorError CBExtractor_list(
    CBExtractor *extractor, CBExtractorListMode list_mode, FILE *stream);


#endif // EXTRACTOR_EXTRACTOR_H
