#include <cbutil/extractor/extractor.h>

#include <string.h>

#include <unistd.h>

CBExtractorError CBExtractor_extract(CBExtractor *extractor, char *path) {
    if (!extractor || !path) {
        return CB_EXTRACTOR_ERROR_NULLPTR;
    }
    if (extractor->fd < 0) {
        return CB_EXTRACTOR_ERROR_IO;
    }
    lseek(extractor->fd, 0, SEEK_SET);
    uint8_t buf[512];
    ssize_t bytes_read = read(extractor->fd, buf, 512);
    if (bytes_read != 512) {
        return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
    }
    if (memcmp(buf, "CYANBOOK", 8)) {
        return CB_EXTRACTOR_ERROR_INVALID_IMAGE;
    }
    return CB_EXTRACTOR_ERROR_NONE;
}
